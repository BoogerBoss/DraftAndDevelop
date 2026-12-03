# #147 play-calling rates by situation. Stdlib only. Usage: py -I calling.py <research_data folder>
# Rates of each call by situation (league), and the spread across team-seasons (how much callers differ).
import csv, gzip, glob, sys, collections as C, statistics as S
root = sys.argv[1]
T = lambda v: v.strip().upper() == "TRUE"
def f(v):
    try: return float(v)
    except: return None
def dist(tg): return "1-2" if tg <= 2 else "3-6" if tg <= 6 else "7-10" if tg <= 10 else "11+"
ch = {}
for fn in glob.glob(root + "/ftn_charting/*.csv"):
    for r in csv.DictReader(open(fn, encoding="utf-8")):
        ch[(r["nflverse_game_id"], r["nflverse_play_id"])] = r
# measures: name -> (denominator test, numerator test, side)
cnt = C.defaultdict(lambda: [0, 0])   # (situation, measure) -> [num, den]
team = C.defaultdict(lambda: [0, 0])  # (team-season, measure) -> [num, den]
def add(sits, ts, m, den, num):
    if not den: return
    for s in sits:
        a = cnt[(s, m)]; a[1] += 1; a[0] += num
    a = team[(ts, m)]; a[1] += 1; a[0] += num
for fn in sorted(glob.glob(root + "/pbp/*.csv.gz")):
    for r in csv.DictReader(gzip.open(fn, "rt", encoding="utf-8")):
        if r["play_type"] not in ("pass", "run") or r["two_point_attempt"] == "1": continue
        if r["qb_kneel"] == "1" or r["qb_spike"] == "1" or r["season_type"] != "REG": continue
        wp = f(r["wp"]); yl = f(r["yardline_100"]); tg = f(r["ydstogo"]); sd = f(r["score_differential"])
        if None in (wp, yl, tg, sd) or r["down"] not in ("1", "2", "3", "4"): continue
        c = ch.get((r["game_id"], str(int(float(r["play_id"])))))
        if not c: continue
        db = r["qb_dropback"] == "1"
        late = (f(r["half_seconds_remaining"]) or 999) <= 120
        dd = r["down"] + " & " + dist(tg)
        sits = ["all", "down " + dd,
                "zone " + ("red zone" if yl <= 20 else "goal to go" if False else "own 10" if yl >= 90 else "field"),
                "score " + ("down 9+" if sd <= -9 else "down 1-8" if sd < 0 else "tied" if sd == 0 else "up 1-8" if sd <= 8 else "up 9+"),
                "time " + ("last 2 min of half" if late else "other")]
        if r["qtr"] == "4" and sd >= 9: sits.append("score 4th qtr up 9+")
        if r["qtr"] == "4" and sd <= -9: sits.append("score 4th qtr down 9+")
        ts = (r["posteam"], r["season"]); dts = (r["defteam"], r["season"])
        add(sits, ts, "dropback rate", True, db)
        add(sits, ts, "motion", True, T(c["is_motion"]))
        add(sits, ts, "no huddle", True, T(c["is_no_huddle"]))
        add(sits, ts, "shotgun", True, r["shotgun"] == "1")
        add(sits, ts, "play-action (of dropbacks)", db, T(c["is_play_action"]))
        add(sits, ts, "screen (of dropbacks)", db, T(c["is_screen_pass"]))
        add(sits, ts, "empty (of dropbacks)", db, c["n_offense_backfield"] == "0")
        add(sits, ts, "RPO (of plays)", True, T(c["is_rpo"]))
        nb = int(float(c["n_blitzers"] or 0)); nr = int(float(c["n_pass_rushers"] or 0)); bx = int(float(c["n_defense_box"] or 0))
        add(sits, dts, "D blitz (of dropbacks)", db, nb > 0)
        add(sits, dts, "D 5+ rushers (of dropbacks)", db, nr >= 5)
        add(sits, dts, "D 8+ box (all plays)", True, bx >= 8)
        add(sits, dts, "D light box <=5 (all plays)", True, 0 < bx <= 5)
measures = sorted({m for _, m in cnt})
sitlist = []
for s, _ in cnt:
    if s not in sitlist: sitlist.append(s)
order = lambda s: (0 if s == "all" else 1 if s.startswith("down") else 2 if s.startswith("zone") else 3 if s.startswith("score") else 4, s)
print("situation".ljust(26) + "".join(m[:14].rjust(15) for m in measures))
for s in sorted(sitlist, key=order):
    row = s.ljust(26)
    for m in measures:
        n, d = cnt.get((s, m), (0, 0))
        row += (f"{n / d:6.1%} n={d:<6d}" if d >= 150 else "-").rjust(15)
    print(row)
print("\nSpread across team-seasons (min 150 plays in denominator): 10th / median / 90th percentile")
for m in measures:
    v = sorted(n / d for (ts, mm), (n, d) in team.items() if mm == m and d >= 150)
    if len(v) < 10: continue
    q = lambda p: v[int(p * (len(v) - 1))]
    print(f"  {m:30s} {q(0.1):6.1%} / {q(0.5):6.1%} / {q(0.9):6.1%}   (n={len(v)})")
