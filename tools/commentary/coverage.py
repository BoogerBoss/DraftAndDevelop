"""Booth coverage and vocabulary report (booth plan, Phase 2b).

Reads decision logs (JSON lines from `tune --booth N --booth-log FILE` or `leaguesim --booth-season W --booth-log FILE`)
and the line files, and writes one row per rule:

    py tools/commentary/coverage.py LOG [LOG ...] [--csv docs/booth-coverage.csv] [--md docs/reports/booth-coverage.md]
                                    [--spacing 3] [--hot 2] [--data data/commentary]

Columns (booth plan 2b):
  evals       times its event was raised
  matched     times every condition held (before once/max/cooldown/rests)
  candidate   times it was a candidate (conditions held and nothing held it back)
  won         times it won the score (its chance roll may still have said no)
  said        times it was said
  tie_won     of those said, how many came from a tie at the top score (the tiebreak, not its score)
  per_game    said a game
  status      dead (never matched), dormant (never matched, and marked "dormant" in its file with the reason), blocked (matched, never a candidate: once/max/cooldown/rests), shadowed (a
              candidate, never said), or live
  hot         an optional line (analyst, angle, note, story, follow-up) said more than --hot times a game
  tie_heavy   most of its lines came from the tiebreak
  padded      a condition held in more than 95% of evaluations (20 or more): it adds score, not meaning
  repeat_gap  median games between hearing the same variant again (blank: never repeated)
  variants    its lines
  needed      per_game x --spacing (the target games between repeats) - variants, for an optional line (the routine
              calls, the set-up, the call, the result, the referee, repeat by nature); the writing worklist
  kind        optional or routine
Plus each optional event's silences by reason.
"""

import argparse
import csv
import glob
import json
import os
import statistics
import sys
from collections import defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OPTIONAL_SLOTS = {"analyst", "angle", "note", "story", "follow", "injury", "interview", "personnel", "clock", "tally"}


def load_rules(data):
    rules = {}
    for path in sorted(glob.glob(os.path.join(data, "*.json"))):
        name = os.path.basename(path)
        if name.startswith("00-") or name == "check_exceptions.json":
            continue
        with open(path, encoding="utf-8") as f:
            d = json.load(f)
        for r in d.get("rules", []):
            rules[r["id"]] = {
                "file": name,
                "event": r["event"],
                "speaker": r.get("speaker", ""),
                "slot": r.get("slot", ""),
                "dormant": bool(r.get("dormant")),  # marked in its file: can't fire yet, and why
                "conds": list(r.get("when", {}).keys()),
                "variants": len(r.get("lines", [])),
            }
    return rules


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("logs", nargs="+")
    ap.add_argument("--data", default=os.path.join(ROOT, "data", "commentary"))
    ap.add_argument("--csv", default=os.path.join(ROOT, "docs", "booth-coverage.csv"))
    ap.add_argument("--md", default=os.path.join(ROOT, "docs", "reports", "booth-coverage.md"))
    ap.add_argument("--spacing", type=float, default=3.0, help="target games between hearing the same variant (Rob 2026-12-11: 3)")
    ap.add_argument("--hot", type=float, default=2.0, help="an optional line said more than this a game is hot")
    a = ap.parse_args()

    rules = load_rules(a.data)
    st = defaultdict(lambda: {"evals": 0, "matched": 0, "near": 0, "held": None, "candidate": 0, "won": 0, "said": 0,
                              "tie_won": 0, "slots": defaultdict(int)})
    heard = defaultdict(list)  # (rule, variant) -> game numbers
    games, game_no = [], {}
    silences = defaultdict(lambda: defaultdict(int))
    events_raised = defaultdict(int)
    for log in a.logs:
        with open(log, encoding="utf-8") as f:
            for line in f:
                d = json.loads(line)
                g = d["g"]
                if g not in game_no:
                    game_no[g] = len(games)
                    games.append(g)
                gi = game_no[g]
                if d["type"] == "rules":
                    for rid, (ev, m, n, held) in d["r"].items():
                        s = st[rid]
                        s["evals"] += ev
                        s["matched"] += m
                        s["near"] += n
                        if s["held"] is None:
                            s["held"] = [0] * len(held)
                        for i, h in enumerate(held):
                            s["held"][i] += h
                    continue
                events_raised[d["ev"]] += 1
                for cand in d["c"]:  # [id, score] or [id, score, fit] (booth plan 6a)
                    rid = cand[0]
                    st[rid]["candidate"] += 1
                if d["w"]:
                    st[d["w"]]["won"] += 1
                if d["said"]:
                    s = st[d["said"]]
                    s["said"] += 1
                    s["slots"][d["slot"]] += 1
                    if d["tie"] > 1:
                        s["tie_won"] += 1
                    heard[(d["said"], d["v"])].append(gi)
                else:
                    silences[d["ev"]][d["silent"]] += 1
    n_games = max(1, len(games))

    rows = []
    for rid, r in rules.items():
        s = st[rid]
        per_game = s["said"] / n_games
        if s["matched"] == 0 and s["candidate"] == 0:
            status = "dormant" if r["dormant"] else "dead"
        elif s["candidate"] == 0:
            status = "blocked"
        elif s["said"] == 0:
            status = "shadowed"
        else:
            status = "live"
        optional = r["speaker"] == "analyst" or r["slot"] in OPTIONAL_SLOTS or r["event"].endswith("Follow") or \
            r["event"] in ("Angle", "Story", "Note", "Tally", "Momentum")
        padded = []
        if s["held"] and s["evals"] >= 20:
            for k, h in zip(r["conds"], s["held"]):
                if h > 0.95 * s["evals"]:
                    padded.append(k)
        gaps = []
        for v in range(r["variants"]):
            gs = sorted(heard.get((rid, v), []))
            gaps += [b - c for c, b in zip(gs, gs[1:])]
        repeat_gap = statistics.median(gaps) if gaps else ""
        needed = max(0, round(per_game * a.spacing - r["variants"])) if optional else ""
        rows.append({
            "rule": rid, "file": r["file"], "event": r["event"], "speaker": r["speaker"], "status": status,
            "evals": s["evals"], "matched": s["matched"], "near": s["near"], "candidate": s["candidate"], "won": s["won"],
            "said": s["said"], "tie_won": s["tie_won"], "per_game": round(per_game, 3),
            "hot": "yes" if optional and per_game > a.hot else "",
            "tie_heavy": "yes" if s["said"] >= 5 and s["tie_won"] > s["said"] / 2 else "",
            "padded": " ".join(padded), "repeat_gap": repeat_gap, "variants": r["variants"], "needed": needed, "kind": "optional" if optional else "routine",
        })
    rows.sort(key=lambda x: (-(x["needed"] or 0), -x["per_game"], x["rule"]))

    os.makedirs(os.path.dirname(a.csv), exist_ok=True)
    with open(a.csv, "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
        w.writeheader()
        w.writerows(rows)

    by = defaultdict(list)
    for x in rows:
        by[x["status"]].append(x)
    total_variants = sum(r["variants"] for r in rules.values())
    md = []
    md.append("# Booth coverage and vocabulary (booth plan 2b)\n")
    md.append(f"Logs: {', '.join(os.path.basename(l) for l in a.logs)}; {len(games)} games. Target spacing between hearing the "
              f"same variant: {a.spacing:g} games (Rob 2026-12-11: 3 by default; --spacing sets it); hot: an optional line more than {a.hot:g} "
              f"times a game. Every rule's row is in `{os.path.basename(a.csv)}` (sortable).\n")
    md.append(f"{len(rules)} rules, {total_variants} variants ({total_variants / max(1, len(rules)):.1f} a rule).\n")
    md.append("| Status | Rules |\n| --- | --- |")
    for k in ("live", "shadowed", "blocked", "dead", "dormant"):
        md.append(f"| {k} | {len(by[k])} |")
    md.append("")
    for name, cond in (("Hot", "hot"), ("Tie-heavy", "tie_heavy")):
        xs = [x for x in rows if x[cond]]
        md.append(f"**{name}:** {len(xs)}" + (": " + ", ".join(f"`{x['rule']}` ({x['per_game']}/game)" for x in xs[:30]) if xs else "") + "\n")
    pads = [x for x in rows if x["padded"]]
    md.append(f"**Padded:** {len(pads)} rules have a condition that held in more than 95% of evaluations.\n")
    need = [x for x in rows if x["needed"] != "" and x["needed"] > 0]
    md.append(f"**Writing worklist:** {len(need)} rules need {sum(x['needed'] for x in need)} more variants for a "
              f"{a.spacing:g}-game spacing. Top 25:\n")
    md.append("| Rule | Said a game | Variants | Needed | Median repeat gap (games) |\n| --- | --- | --- | --- | --- |")
    for x in need[:25]:
        md.append(f"| `{x['rule']}` | {x['per_game']} | {x['variants']} | {x['needed']} | {x['repeat_gap']} |")
    md.append("")
    md.append("**Optional events gone silent** (no line said, by reason):\n")
    md.append("| Event | Raised | none fit | resting | chance | worn | angle repeat |\n| --- | --- | --- | --- | --- | --- | --- |")
    for ev in sorted(silences, key=lambda e: -sum(silences[e].values())):
        sl = silences[ev]
        md.append(f"| {ev} | {events_raised[ev]} | {sl.get('none', 0)} | {sl.get('resting', 0)} | {sl.get('chance', 0)} | "
                  f"{sl.get('worn', 0)} | {sl.get('angle_repeat', 0)} |")
    md.append("")
    by_file = defaultdict(lambda: defaultdict(int))
    for x in rows:
        by_file[x["file"]][x["status"]] += 1
    md.append("**By file:**\n")
    md.append("| File | live | shadowed | blocked | dead | dormant |\n| --- | --- | --- | --- | --- | --- |")
    for fn in sorted(by_file):
        b = by_file[fn]
        md.append(f"| {fn} | {b['live']} | {b['shadowed']} | {b['blocked']} | {b['dead']} | {b['dormant']} |")
    os.makedirs(os.path.dirname(a.md), exist_ok=True)
    with open(a.md, "w", encoding="utf-8") as f:
        f.write("\n".join(md) + "\n")
    print(f"{len(games)} games, {len(rules)} rules: " + ", ".join(f"{k} {len(by[k])}" for k in ("live", "shadowed", "blocked", "dead", "dormant")))
    print(f"wrote {a.csv} and {a.md}")


if __name__ == "__main__":
    sys.exit(main())
