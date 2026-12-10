"""The broadcast checker (#110; Rob 2026-12-01: "we need to do this smarter").

Every commentary line is checked against the phrasebook in docs/research/broadcast-transcripts.md ("How they say
it", patterns P1-P22): what a real crew does, turned into rules a line can break.

    py tools/commentary/lint_lines.py                 every line file: the count per check, then the lines
    py tools/commentary/lint_lines.py --game FILE     a called game (leaguesim --booth / tune --booth output):
                                                      what was actually said, per check
    py tools/commentary/lint_lines.py --max N         list at most N lines per check (default 12; 0 = counts only)

Exit code 0 always (it's a report); tests/README say which counts must stay at zero.

Checks (each names the pattern it comes from):
  ithink         "I think" on a plain football opinion (Rob 2026-12-03: "he doesn't have to say I think"): it's kept
                 for a prediction or a guess at what isn't confirmed yet (a flag's man, a spot, what the QB saw)
  nobody    P14  an analyst line that names no one and no number (no token at all): could be said in any game
  record    P17  a record said alone: {record} / {other_record} / {home_record} / {away_record} with no other fact
                 in the line and no follow-up
  bare      P7   a spotted gain as its own sentence ("Nearly thirty.")
  filler   P2/P13 a phrase from the filler list ("should be a great one", "we're about ready to go", ...)
  flag      P9   a pre-snap penalty line that never says there's a flag before the snap
  nameless  P5   a live call that names no player
  clock          "{clock} left" / "{clock} to go" / "at {clock}": the clock words already end in "left"
  the            a team named without "the" ("Freedom need a gain"), except "Touchdown Freedom", "Freedom ball", scores
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DATA = os.path.normpath(os.path.join(HERE, "..", "..", "data", "commentary"))

# A team's plan said as fact: "{team} have to...", "they need to...", "the defense must..." ("you have to" and "the
# defender has to chase" are the analyst explaining the game, which real crews do freely, so they aren't counted).
PRESCRIBE = re.compile(r"(\{(team|other|off|def|home|away|dog|fav|cold_team|hot_team|kicking|receiving|leader|trailer|"
                       r"lead_change_other|three_out_team)\}|\bthey|\b[Tt]he (defense|offense)|\bsomebody|\bsomething)\s+"
                       r"(have to|has to|need to|needs to|must|should|just need to|can't afford)\b|\bthe key is\b|"
                       r"\bit comes down to\b|\bsomething has to give\b")
OPINION = re.compile(r"\b(I think|I'd|I would|I like|I love|I want|I'm|if I'm|if you're|for me|my |in my|you'd|I'll|"
                     r"I don't|I wouldn't|I'm curious|I expect|I'd expect|my guess|I believe|I bet)\b", re.I)
# "I think" earns its place on a prediction or a guess (Rob 2026-12-03): words that say the sentence is one.
GUESS = re.compile(r"\b(will|'ll|going to|could|might|may|would|wins?|lose|go after|saw|coming|getting to|guessing|test|"
                   r"decide|matter|wear|changes|throw it more|happy to|is a run|again|has a shot|both sides|fight|if|moves on)\b|"
                   r"\bI think,? (it's|that's) (on|against|\{)", re.I)
RECORD = re.compile(r"\{(record|other_record|home_record|away_record)\}")
TOKEN = re.compile(r"\{[A-Za-z_0-9]+(?:\.[svotapd])?\}")  # {off.s}: a team by its place (README)
BARE = re.compile(r"(^|[.!?] |\.\.\. )\{(gain|hedge)\}[.!]")
FILLER = [
    "should be a great one", "about ready to go", "let's see who blinks", "see who blinks", "that's the risk you take",
    "the defense did its job", "anything can happen", "anyone's game", "it's going to be a good one", "buckle up",
    "here we go", "they're doing the little things", "don't happen by accident", "every mistake feels bigger",
    "that's football", "you love to see it", "what a game", "both teams know", "it always comes down to",
    "whoever wants it more", "it's a game of inches",
]
PEOPLE = ("{qb}", "{carrier}", "{catcher}", "{target}", "{tackler}", "{sacker}", "{interceptor}", "{breaker}",
          "{coverer}", "{misser}", "{returner}", "{kicker}")


# A team named the way crews say it (Rob 2026-12-02): "the Freedom", except "Touchdown Freedom", "First down Freedom",
# "Timeout, Founders", "Freedom ball", a score call, or as an adjective ("a Freedom lineman").
TEAM = re.compile(r"(?<![{\w])\{(team|other|off|def|home|away|flagged|leader|trailer|caller|tl_team|tl_other|iv_team|iv_other|inj_team|"
                  r"inj_other|fav|dog|hot_team|cold_team|kicking|receiving|leader_before|trailer_before|[a-z_]+_team|[a-z_]+_other)\}")
TEAM_OK_BEFORE = re.compile(r"(?:{[a-z_]+_city}|[Tt]ouchdown|[Ff]irst down|[Tt]imeout,?|\{lead_score\},|\{score_before\},|[Tt]he|[Aa]n?|that|[Vv]ersus|vs\.?) $")
TEAM_OK_AFTER = re.compile(r"^(?: ball\b| \{lead_score\}| \{score_before\}| \d)")


def rules():
    for name in sorted(os.listdir(DATA)):
        if not name.endswith(".json") or name == "check_exceptions.json":  # (the loader's exceptions, no lines)
            continue
        with open(os.path.join(DATA, name), encoding="utf-8") as f:
            for r in json.load(f)["rules"]:
                yield name, r


def check_line(rule, line):
    """The checks a line breaks, as (check, why)."""
    out = []
    spk = rule.get("speaker", "")
    ev = rule.get("event", "")
    low = line.lower()
    for sentence in re.split(r"(?<=[.!?])\s+", line):
        if "I think" in sentence and not GUESS.search(sentence):
            out.append(("ithink", '"I think" on an opinion: say it straight; keep it for a prediction or a guess'))
            break
    if spk == "analyst" and not TOKEN.search(line) and not re.search(r"\d", line):
        out.append(("nobody", "names no one and nothing from this game (P14)"))
    toks = {re.sub(r"\{(\w)(\w*)\.[a-z]\}", lambda m: "{" + m.group(1).lower() + m.group(2) + "}", t) for t in TOKEN.findall(line)}
    rec = {t for t in toks if RECORD.fullmatch(t)}
    # (a rule whose conditions pick out the story - 4 or more - carries its meaning in the words around the record)
    if rec and not (toks - rec - {"{team}", "{other}", "{home}", "{away}", "{pbp}", "{analyst}"}) and not rule.get("then")             and len(rule.get("when", {})) < 4:
        out.append(("record", "a record with nothing behind it (P17)"))
    if BARE.search(line):
        out.append(("bare", "a gain as a bare sentence (P7)"))
    for f in FILLER:
        if f in low:
            out.append(("filler", f'filler: "{f}"'))
    if ev == "Penalty" and rule["id"].startswith("pen.") and ("false_start" in rule["id"] or "offside" in rule["id"]
                                                               or rule["id"] == "pen.presnap"):
        if "flag" not in low:
            out.append(("flag", "a pre-snap foul with no flag (P9)"))
    if re.search(r"\{clock\} (left|to go)|\bat \{clock\}", line):
        out.append(("clock", '"left" twice: {clock} already says it'))
    for m in TEAM.finditer(line):
        if not (TEAM_OK_BEFORE.search(line[:m.start()]) or TEAM_OK_AFTER.search(line[m.end():])):
            out.append(("the", 'a team without "the": "the Freedom are", not "Freedom are" (Rob 2026-12-02)'))
            break
    # "the" after a word that already picks the team out: "Every the Freedom defender" (review 2026-12-03)
    if re.search(r"\b(?:[Ee]very|[Ee]ach|[Ww]hole|[Mm]any|[Aa]nother|[Tt]wo|[Tt]hree|[Ff]our|[Ff]ive|[Aa]ny|[Hh]is|[Tt]heir) the \{", line):
        out.append(("the", 'a doubled article: "every the Freedom defender"'))
    if rule.get("slot") == "live" and ev == "PlayCall" and not (any(p in line for p in PEOPLE) or re.search(r"{[OoDd](ff|ef)[.}]", line)):
        out.append(("nameless", "a live call that names nobody (P5)"))
    return out


def lint_files(limit):
    found = {}
    total = 0
    for name, r in rules():
        # the plain lines and the line-link variants (`after`: said when the line before left that subject)
        for line in r.get("lines", []) + [l for v in r.get("after", {}).values() for l in v]:
            total += 1
            for check, why in check_line(r, line):
                found.setdefault(check, []).append(f"{name} {r['id']}: {line}  <- {why}")
    print(f"{total} lines checked")
    for check in ("ithink", "nobody", "record", "bare", "filler", "flag", "nameless", "clock", "the"):
        hits = found.get(check, [])
        print(f"  {check:9s} {len(hits)}")
    if limit:
        for check, hits in found.items():
            print(f"\n[{check}]")
            for h in hits[:limit]:
                print("  " + h)
            if len(hits) > limit:
                print(f"  ... and {len(hits) - limit} more")
    return found


def lint_game(path, limit):
    """A called game: each said line, its speaker, checked on its words (tokens are filled in by now)."""
    said = []
    with open(path, encoding="utf-8", errors="replace") as f:
        for raw in f:
            m = re.match(r"\s+(?:[+-]?\d+\.\ds\s+)?(\w+)\s*(?:\(([\w-]+)\)|([\w-]+))\s*:?\s+(.*)$", raw.rstrip())
            if not m:
                continue
            who, slot, slot2, text = m.groups()
            said.append((who, slot or slot2, text))
    analyst = [s for s in said if s[0] in ("Harmon",)]
    takes = [s for s in analyst if PRESCRIBE.search(s[2])]
    marked = [s for s in takes if OPINION.search(s[2])]
    fill = [s for s in said if any(f in s[2].lower() for f in FILLER)]
    print(f"{len(said)} lines said, {len(analyst)} by the analyst")
    print(f"  analyst takes {len(takes)}, said as opinion or plan {len(marked)} ({100 * len(marked) // max(1, len(takes))}%)")
    print(f"  filler said {len(fill)}")
    for s in fill[:limit]:
        print(f"    {s[0]} ({s[1]}): {s[2]}")
    unmarked = [s for s in takes if not OPINION.search(s[2])]
    if limit and unmarked:
        print("  takes said as fact:")
        for s in unmarked[:limit]:
            print(f"    {s[2]}")


def main():
    args = sys.argv[1:]
    limit = 12
    if "--max" in args:
        limit = int(args[args.index("--max") + 1])
    if "--game" in args:
        lint_game(args[args.index("--game") + 1], limit)
    else:
        lint_files(limit)


if __name__ == "__main__":
    main()
