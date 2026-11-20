"""Check a folder of report JSON against the viewer contract (docs/reports/json/SCHEMA.md).

Works on the sample files now and on the C++ report tool's output later.

Usage:
  py tools/league/viewer/check_contract.py build/viewer-sample/json
  py tools/league/viewer/check_contract.py build/viewer-sample/json --determinism   (sample only: regenerates twice)
Exit code 0 = all checks passed, 1 = failures (listed).
"""
import argparse
import hashlib
import json
import os
import subprocess
import sys
import tempfile

KINDS = ["league", "schedule", "season", "players", "boards", "development", "staff"]
SCHEMA_VERSION = 2  # 2: compact preferences (key -> signed importance) + players.json preferenceDefs
META_KEYS = ["schemaVersion", "kind", "sample", "seed", "config", "league", "season", "phase"]
REQUIRED = {
    "league": ["conferences", "teams", "cities", "travelTiers"],
    "schedule": ["weeks", "games", "byes"],
    "season": ["results", "standings", "teamStrength", "playoffs"],
    "players": ["ratingDefs", "hiddenDefs", "tendencyDefs", "traitDefs", "groups", "players"],
    "boards": ["consensus", "directors"],
    "development": ["seasons", "tracked", "sanity"],
    "staff": ["ratingDefs", "roles", "staff", "assignments"],
    "knowledge": ["teamId", "detail", "players"],
}
PLAYER_KEYS = ["id", "name", "teamId", "status", "group", "position", "age", "body", "ratings", "derived", "hidden",
               "tendencies", "proficiency", "roleOverall", "bestRole", "overall", "archetype", "personality",
               "personalityArchetype", "preferences", "ages", "development", "background"]
# Fields that would mean truth has leaked into a fog file.
TRUTH_KEYS = {"ratings", "hidden", "tendencies", "personality", "overall", "potential", "development",
              "background", "ages", "bias"}


class Checker:
    def __init__(self):
        self.failures = []
        self.passed = 0

    def check(self, ok, msg):
        if ok:
            self.passed += 1
        else:
            self.failures.append(msg)
        return ok


def load(folder):
    docs = {}
    for root, _, files in os.walk(folder):
        for f in sorted(files):
            if f.endswith(".json"):
                path = os.path.join(root, f)
                rel = os.path.relpath(path, folder).replace("\\", "/")
                with open(path, encoding="utf-8") as fh:
                    docs[rel] = json.load(fh)
    return docs


def in_range(v, lo, hi):
    return isinstance(v, (int, float)) and lo <= v <= hi


def run_checks(folder):
    c = Checker()
    docs = load(folder)
    for k in KINDS:
        c.check(f"{k}.json" in docs, f"missing {k}.json")
    knowledge = {n: d for n, d in docs.items() if n.startswith("knowledge/")}
    c.check(len(knowledge) > 0, "no knowledge/<team>.json files")
    if c.failures:
        return c

    # meta + required keys
    for name, d in docs.items():
        m = d.get("meta", {})
        for k in META_KEYS:
            c.check(k in m, f"{name}: meta.{k} missing")
        c.check(m.get("schemaVersion") == SCHEMA_VERSION, f"{name}: schemaVersion is {m.get('schemaVersion')}, expected {SCHEMA_VERSION}")
        kind = m.get("kind")
        for k in REQUIRED.get(kind, []):
            c.check(k in d, f"{name}: required key '{k}' missing")
    seeds = {d["meta"]["seed"] for d in docs.values()}
    c.check(len(seeds) == 1, f"files disagree on seed: {sorted(seeds)}")

    league, schedule, season = docs["league.json"], docs["schedule.json"], docs["season.json"]
    players, boards, dev, staff = docs["players.json"], docs["boards.json"], docs["development.json"], docs["staff.json"]
    team_ids = {t["id"] for t in league["teams"]}
    city_ids = {x["id"] for x in league["cities"]}
    player_ids = {p["id"] for p in players["players"]}
    staff_ids = {s["id"] for s in staff["staff"]}
    tiers = {t["id"] for t in league["travelTiers"]}

    # league
    aligned = [t for cf in league["conferences"] for dv in cf["divisions"] for t in dv["teams"]]
    c.check(sorted(aligned) == sorted(team_ids), "alignment does not list every team exactly once")
    for t in league["teams"]:
        c.check(t["cityId"] in city_ids, f"team {t['id']}: unknown city {t['cityId']}")
        c.check(t["rivalId"] in team_ids, f"team {t['id']}: unknown rival {t['rivalId']}")
        for col in t["colours"].values():
            c.check(isinstance(col, str) and col.startswith("#") and len(col) == 7, f"team {t['id']}: bad colour {col}")
    for x in league["cities"]:
        c.check(in_range(x["lat"], -90, 90) and in_range(x["lon"], -180, 180), f"city {x['id']}: bad lat/lon")

    # schedule
    games_by_team = {t: 0 for t in team_ids}
    for g in schedule["games"]:
        c.check(g["home"] in team_ids and g["away"] in team_ids, f"game {g['id']}: unknown team")
        c.check(g["travelTier"] in tiers, f"game {g['id']}: unknown travel tier {g['travelTier']}")
        c.check(1 <= g["week"] <= schedule["weeks"], f"game {g['id']}: week {g['week']} out of range")
        games_by_team[g["home"]] += 1
        games_by_team[g["away"]] += 1
    counts = set(games_by_team.values())
    c.check(len(counts) == 1, f"teams play different numbers of games: {sorted(counts)}")
    c.check(set(schedule["byes"]) <= team_ids, "byes name an unknown team")

    # season
    game_ids = {g["id"] for g in schedule["games"]}
    c.check({r["gameId"] for r in season["results"]} == game_ids, "results do not cover every scheduled game")
    c.check({s["teamId"] for s in season["standings"]} == team_ids, "standings do not cover every team")
    seeded = [s for s in season["standings"] if "seed" in s]
    c.check(all(s.get("seedReason") for s in seeded), "a playoff seed has no seedReason")
    c.check(season["playoffs"]["champion"] in team_ids, "champion is not a team")

    # players (truth)
    rkeys = {r["key"] for r in players["ratingDefs"] if not r.get("derived")}
    hkeys = {r["key"] for r in players["hiddenDefs"]}
    tkeys = {r["key"] for r in players["tendencyDefs"]}
    trkeys = {r["key"] for r in players["traitDefs"]}
    c.check(len(tkeys) == 15, f"expected 15 tendencies, found {len(tkeys)}")
    c.check(len(trkeys) == 9, f"expected 9 personality traits, found {len(trkeys)}")
    bad = 0
    for p in players["players"]:
        missing = [k for k in PLAYER_KEYS if k not in p]
        if missing:
            c.check(False, f"player {p.get('id')}: missing {missing}")
            continue
        ok = (set(p["ratings"]) == rkeys and set(p["hidden"]) == hkeys and set(p["tendencies"]) == tkeys
              and set(p["personality"]) == trkeys
              and all(in_range(v, 0, 99) for v in p["ratings"].values())
              and all(in_range(v, 1, 20) for v in p["hidden"].values())  # #27: hidden traits 1-20
              and all(in_range(v, 1, 20) for v in p["personality"].values())
              and isinstance(p["preferences"], dict)
              and all(isinstance(v, int) and 1 <= abs(v) <= 20 for v in p["preferences"].values())
              and all(in_range(v, 1, 100) for v in p["proficiency"].values())
              and set(p["ages"]) == {"size", "speed", "technical", "mental"}  # progression: growth columns
              and all(a["peak"] < a["end"] for a in p["ages"].values())
              and set(p["development"]["potentials"]) == rkeys
              and all(p["development"]["potentials"][k] >= p["ratings"][k] - 4 for k in rkeys)  # soft: up to +3 past (rounded)
              and p["development"]["overallPotential"] >= p["overall"]
              and (p["teamId"] is None or p["teamId"] in team_ids)
              and p["bestRole"] in p["roleOverall"])
        if not ok:
            bad += 1
            if bad <= 5:
                c.check(False, f"player {p['id']}: a rating set, range, age or reference is wrong")
    c.check(bad == 0, f"{bad} players failed field checks")

    # knowledge (fog)
    by_id = {p["id"]: p for p in players["players"]}
    # by age, loosened 3 points per accrued season (years in the league), never below 6 (MG18D); an easy-to-read
    # prospect's band may be x0.75 of it (#2 section 9)
    min_width = lambda age, yrs=0: max(6, (24 if age <= 23 else 14 if age <= 25 else 6) - 3 * yrs) * 0.75
    for name, k in knowledge.items():
        c.check(k["teamId"] in team_ids, f"{name}: unknown team")
        c.check(k["detail"] in ("full", "summary"), f"{name}: detail must be full or summary")
        leaks = narrow = 0
        for e in k["players"]:
            c.check(e["playerId"] in player_ids, f"{name}: unknown player {e['playerId']}") or None
            if TRUTH_KEYS & set(e):
                leaks += 1
            if not in_range(e["pctScouted"], 0, 100):
                c.check(False, f"{name}: pctScouted out of range for {e['playerId']}")
            lo, hi = e["potentialBand"]
            p = by_id.get(e["playerId"])
            if p and e["pctScouted"] > 0 and (hi - lo) < min_width(p["age"], p.get("yearsPro", 0)) - 1:
                narrow += 1
            if e["pctScouted"] < 25:
                c.check(e.get("verdict") is None, f"{name}: verdict shown under 25% for {e['playerId']}")
            if e.get("scoutId") is not None:
                c.check(e["scoutId"] in staff_ids, f"{name}: unknown scout {e['scoutId']}")
        c.check(leaks == 0, f"{name}: {leaks} entries contain truth fields ({sorted(TRUTH_KEYS)})")
        c.check(narrow == 0, f"{name}: {narrow} potential bands narrower than the age minimum")

    # boards
    draft_ids = {p["id"] for p in players["players"] if p["status"] == "draft_prospect"}
    c.check({b["playerId"] for b in boards["consensus"]} == draft_ids, "consensus board does not rank the whole draft class")
    for t, board in boards["directors"].items():
        c.check(t in team_ids, f"director's board for unknown team {t}")
        c.check([b["rank"] for b in board] == list(range(1, len(board) + 1)), f"director's board {t}: ranks not 1..n")

    # development
    c.check(sum(1 for t in dev["tracked"] if t["guardrail"]) == 1, "development: expected exactly one guardrail player")
    for t in dev["tracked"]:
        c.check(len(t["years"]) == len(dev["seasons"]), f"development: {t['playerId']} has wrong number of years")
    c.check(all("pass" in s for s in dev["sanity"]), "development: sanity rows need 'pass'")

    # staff
    srkeys = {r["key"] for r in staff["ratingDefs"]}
    c.check(len(srkeys) == 24, f"expected 24 staff ratings, found {len(srkeys)}")
    for s in staff["staff"]:
        c.check(set(s["ratings"]) == srkeys and all(in_range(v, 1, 20) for v in s["ratings"].values()),
                f"staff {s['id']}: rating set or range wrong")
        c.check(s["teamId"] in team_ids, f"staff {s['id']}: unknown team")
    for a in staff["assignments"]:
        c.check(a["scoutId"] in staff_ids and a["playerId"] in player_ids, f"assignment {a}: unknown id")
    return c


def digest(folder):
    h = hashlib.sha256()
    for root, _, files in sorted(os.walk(folder)):
        for f in sorted(files):
            p = os.path.join(root, f)
            h.update(os.path.relpath(p, folder).replace("\\", "/").encode())
            with open(p, "rb") as fh:
                h.update(fh.read())
    return h.hexdigest()


def determinism(seed):
    gen = os.path.join(os.path.dirname(os.path.abspath(__file__)), "sample", "make_sample.py")
    with tempfile.TemporaryDirectory() as a, tempfile.TemporaryDirectory() as b, tempfile.TemporaryDirectory() as c:
        for out, s in ((a, seed), (b, seed), (c, seed + 1)):
            subprocess.run([sys.executable, "-I", gen, "--out", out, "--seed", str(s)], check=True, capture_output=True)
        return digest(a), digest(b), digest(c)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("folder")
    ap.add_argument("--determinism", action="store_true")
    a = ap.parse_args()
    c = run_checks(a.folder)
    if a.determinism:
        seed = load(a.folder)["league.json"]["meta"]["seed"]
        d1, d2, d3 = determinism(seed)
        c.check(d1 == d2, "same seed gave different files")
        c.check(d1 != d3, "different seeds gave identical files")
    for f in c.failures[:40]:
        print("FAIL", f)
    print(f"{c.passed} checks passed, {len(c.failures)} failed")
    sys.exit(1 if c.failures else 0)


if __name__ == "__main__":
    main()
