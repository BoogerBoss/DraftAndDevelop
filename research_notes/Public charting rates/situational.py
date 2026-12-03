# #143 situation-adjusted effects. Stdlib only. Usage: py -I situational.py <research_data folder>
# Method: exact stratification. Each play goes in a situation cell; within each cell the tactic's mean is compared with
# the no-tactic mean, and the cell differences are averaged weighted by how often the tactic was used in that cell
# (the effect "where it's actually called"). Cells with fewer than MIN plays on either side are dropped.
# Two cell sets: S = game situation; ST = coarser situation x team-season (offence for offensive tactics, defence for
# defensive ones), to strip out team quality as well.
import csv, gzip, glob, sys, collections as C
root = sys.argv[1]
MIN = 5
T = lambda v: v.strip().upper() == "TRUE"
def f(v):
    try: return float(v)
    except: return None
def dist(tg): return "1-2" if tg <= 2 else "3-6" if tg <= 6 else "7-10" if tg <= 10 else "11+"
def zone(yl): return "own" if yl > 80 else "mid-own" if yl > 50 else "mid-opp" if yl > 20 else "red"
def wpb(wp): return "trail" if wp < 0.2 else "lead" if wp > 0.8 else "close"
ch = {}
for fn in glob.glob(root + "/ftn_charting/*.csv"):
    for r in csv.DictReader(open(fn, encoding="utf-8")):
        ch[(r["nflverse_game_id"], r["nflverse_play_id"])] = r
# data[effect][cellset][cell][group] = [n, epa, succ, yds, sack, int]
data = C.defaultdict(lambda: C.defaultdict(lambda: C.defaultdict(lambda: C.defaultdict(lambda: [0, 0.0, 0.0, 0.0, 0, 0, 0.0]))))
def add(eff, cells, grp, p):
    for name, cell in cells.items():
        a = data[eff][name][cell][grp]
        a[0] += 1; a[1] += p[0]; a[2] += p[1]; a[3] += p[2]; a[4] += p[3]; a[5] += p[4]; a[6] += p[0] * p[0]
for fn in sorted(glob.glob(root + "/pbp/*.csv.gz")):
    for r in csv.DictReader(gzip.open(fn, "rt", encoding="utf-8")):
        if r["play_type"] not in ("pass", "run") or r["two_point_attempt"] == "1": continue
        if r["qb_kneel"] == "1" or r["qb_spike"] == "1" or r["season_type"] != "REG": continue
        e = f(r["epa"]); wp = f(r["wp"]); yl = f(r["yardline_100"]); tg = f(r["ydstogo"])
        if None in (e, wp, yl, tg) or r["down"] not in ("1", "2", "3", "4"): continue
        c = ch.get((r["game_id"], str(int(float(r["play_id"])))))
        if not c: continue
        p = (e, f(r["success"]) or 0, f(r["yards_gained"]) or 0, r["sack"] == "1", r["interception"] == "1")
        late = (f(r["half_seconds_remaining"]) or 999) <= 120
        sit = (r["down"], dist(tg), zone(yl), wpb(wp), late)
        coarse = (r["down"], dist(tg))
        off = (r["posteam"], r["season"]); de = (r["defteam"], r["season"])
        db = r["qb_dropback"] == "1"
        if db:
            O = {"S": sit, "ST": coarse + off}; D = {"S": sit, "ST": coarse + de}
            add("PA", O, T(c["is_play_action"]), p)
            add("motion-pass", O, T(c["is_motion"]), p)
            add("screen", O, T(c["is_screen_pass"]), p)
            add("no-huddle-pass", O, T(c["is_no_huddle"]), p)
            add("shotgun-pass", O, r["shotgun"] == "1", p)
            add("empty", O, c["n_offense_backfield"] == "0", p)
            if c["read_thrown"] in ("1", "2"): add("second read vs first", O, c["read_thrown"] == "2", p)
            if c["read_thrown"] in ("1", "CHK"): add("checkdown vs first read", O, c["read_thrown"] == "CHK", p)
            nb = int(float(c["n_blitzers"] or 0)); nr = int(float(c["n_pass_rushers"] or 0))
            for k in (1, 2, 3):
                if nb == 0 or min(nb, 3) == k: add(f"blitzers {k}+ vs 0" if k == 3 else f"blitzers {k} vs 0", D, nb > 0, p)
            for k in (3, 5, 6, 7):
                if nr == 4 or min(nr, 7) == k and nr >= 3: add(f"rushers {k}{'+' if k == 7 else ''} vs 4", D, nr != 4, p)
        else:
            O = {"S": sit, "ST": coarse + off}; D = {"S": sit, "ST": coarse + de}
            add("motion-run", O, T(c["is_motion"]), p)
            add("rpo-run", O, T(c["is_rpo"]), p)
            add("shotgun-run", O, r["shotgun"] == "1", p)
            bx = int(float(c["n_defense_box"] or 0))
            for k in (5, 7, 8):
                if bx == 6 or min(max(bx, 5), 8) == k: add(f"box {k}{'+' if k == 8 else ''} vs 6 (runs)", D, bx != 6, p)
def effect(cells):
    # weight each cell by treated plays; returns raw diff, adjusted diff, treated n
    tn = 0; raw_t = [0.0] * 5; raw_c = [0.0] * 5; cn = 0; adj = [0.0] * 5; w = 0; var = 0.0
    for cell, g in cells.items():
        t = g.get(True); u = g.get(False)
        if t: tn += t[0]; raw_t = [x + y for x, y in zip(raw_t, t[1:6])]
        if u: cn += u[0]; raw_c = [x + y for x, y in zip(raw_c, u[1:6])]
        if not t or not u or t[0] < MIN or u[0] < MIN: continue
        w += t[0]
        vt = t[6] / t[0] - (t[1] / t[0]) ** 2; vu = u[6] / u[0] - (u[1] / u[0]) ** 2
        var += t[0] ** 2 * (vt / t[0] + vu / u[0])
        adj = [a + t[0] * (t[i] / t[0] - u[i] / u[0]) for a, i in zip(adj, range(1, 6))]
    raw = [raw_t[i] / tn - raw_c[i] / cn for i in range(5)]
    return raw, [a / w for a in adj], tn, w / tn, var ** 0.5 / w
print(f"{'effect':28s} {'set':3s} {'treated':>8s} {'kept':>5s} | {'EPA raw':>8s} {'adj':>7s} {'±2se':>6s} | {'succ raw':>8s} {'adj':>6s} | {'yds raw':>7s} {'adj':>6s} | {'sack raw':>8s} {'adj':>6s} | {'int raw':>7s} {'adj':>6s}")
for eff in data:
    for s in ("S", "ST"):
        raw, adj, tn, kept, se = effect(data[eff][s])
        print(f"{eff:28s} {s:3s} {tn:8d} {kept:5.0%} | {raw[0]:+8.3f} {adj[0]:+7.3f} {2*se:6.3f} | {raw[1]:+8.1%} {adj[1]:+6.1%} | {raw[2]:+7.2f} {adj[2]:+6.2f} | {raw[3]:+8.1%} {adj[3]:+6.1%} | {raw[4]:+7.1%} {adj[4]:+6.1%}")
