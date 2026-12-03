import csv, gzip, glob, sys, collections as C
root = sys.argv[1]
T = lambda v: v.strip().upper() == "TRUE"
def f(v):
    try: return float(v)
    except: return None
ch = {}
for fn in glob.glob(root + "/ftn_charting/*.csv"):
    for r in csv.DictReader(open(fn, encoding="utf-8")):
        ch[(r["nflverse_game_id"], r["nflverse_play_id"])] = r
agg = C.defaultdict(lambda: [0, 0.0, 0.0, 0.0, 0, 0, 0])  # n, epa, success, yards, sack, int, fd
def add(k, p):
    a = agg[k]; a[0] += 1; a[1] += p["epa"]; a[2] += p["succ"]; a[3] += p["yds"]; a[4] += p["sack"]; a[5] += p["int"]; a[6] += p["fd"]
joined = 0; total = 0
for fn in sorted(glob.glob(root + "/pbp/*.csv.gz")):
    for r in csv.DictReader(gzip.open(fn, "rt", encoding="utf-8")):
        if r["play_type"] not in ("pass", "run") or r["two_point_attempt"] == "1": continue
        if r["qb_kneel"] == "1" or r["qb_spike"] == "1": continue
        e = f(r["epa"])
        if e is None: continue
        total += 1
        c = ch.get((r["game_id"], str(int(float(r["play_id"])))))
        if not c: continue
        joined += 1
        db = r["qb_dropback"] == "1"
        p = dict(epa=e, succ=f(r["success"]) or 0, yds=f(r["yards_gained"]) or 0, sack=r["sack"] == "1", int=r["interception"] == "1", fd=r["first_down"] == "1")
        side = "DB" if db else "RUN"
        add((side, "all"), p)
        add((side, "motion", T(c["is_motion"])), p)
        if db:
            add(("DB", "PA", T(c["is_play_action"])), p)
            add(("DB", "screen", T(c["is_screen_pass"])), p)
            nb = int(float(c["n_blitzers"] or 0)); nr = int(float(c["n_pass_rushers"] or 0))
            add(("DB", "blitzers", min(nb, 3)), p)
            if 3 <= nr <= 8: add(("DB", "rushers", min(nr, 7)), p)
            add(("DB", "empty", c["n_offense_backfield"] == "0"), p)
            add(("DB", "read", c["read_thrown"]), p)
            dn = r["down"]; tg = f(r["ydstogo"]) or 0
            if dn == "3": add(("DB3", "dist", "short 1-3" if tg <= 3 else "medium 4-6" if tg <= 6 else "long 7+"), dict(p, epa=p["epa"]))
            if dn == "3": add(("DB3blitz", "short 1-3" if tg <= 3 else "medium 4-6" if tg <= 6 else "long 7+", nb > 0), p)
        else:
            add(("RUN", "box", min(max(int(float(c["n_defense_box"] or 0)), 5), 8)), p)
            add(("RUN", "rpo", T(c["is_rpo"])), p)
        add((side, "nohuddle", T(c["is_no_huddle"])), p)
        dn = r["down"] or "?"
        add(("bydown", dn, side, "motion", T(c["is_motion"])), p)
        if db: add(("bydown", dn, "PA", T(c["is_play_action"])), p)
print("plays", total, "joined", joined, f"{joined/total:.1%}")
for k in sorted(agg, key=str):
    n, ep, s, y, sk, it, fd = agg[k]
    if n < 200: continue
    print(f"{str(k):45s} n={n:6d} share? epa={ep/n:+.3f} succ={s/n:.1%} yds={y/n:5.2f} sack={sk/n:.1%} int={it/n:.1%}")
