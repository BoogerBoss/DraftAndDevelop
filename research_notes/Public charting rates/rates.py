import csv, sys, glob, collections as C
files = sorted(glob.glob(sys.argv[1] + "/ftn_charting_*.csv"))
T = lambda v: v.strip().upper() == "TRUE"
tot = C.Counter(); n = 0; rush = C.Counter(); blitz = C.Counter(); box = C.Counter(); read = C.Counter(); bf = C.Counter()
yr = C.defaultdict(C.Counter)
for f in files:
    for r in csv.DictReader(open(f, encoding="utf-8")):
        npr = int(float(r["n_pass_rushers"] or 0))
        nb = int(float(r["n_defense_box"] or 0))
        if nb == 0 and npr == 0: continue  # untracked rows (kicks etc)
        n += 1; y = r["season"]; yr[y]["n"] += 1
        for k in ["is_motion","is_play_action","is_screen_pass","is_rpo","is_no_huddle","is_trick_play","is_qb_out_of_pocket","is_throw_away","is_interception_worthy","is_drop","is_catchable_ball","is_contested_ball","is_qb_fault_sack","is_created_reception","is_qb_sneak"]:
            if T(r[k]): tot[k] += 1; yr[y][k] += 1
        if npr > 0:
            tot["dropbacks"] += 1; yr[y]["db"] += 1
            rush[npr] += 1; blitz[int(float(r["n_blitzers"] or 0))] += 1
            if int(float(r["n_blitzers"] or 0)) > 0: yr[y]["blitz"] += 1
            if T(r["is_play_action"]): tot["pa_db"] += 1
            read[r["read_thrown"]] += 1
        box[nb] += 1; bf[r["n_offense_backfield"]] += 1
print("plays", n, "files", [f.split("_")[-1] for f in files])
for k, v in sorted(tot.items()): print(f"{k:24s} {v:7d} {v/n:6.1%}")
d = tot["dropbacks"]
print("\nPA share of dropbacks", f"{tot['pa_db']/d:.1%}")
print("rushers on dropbacks", {k: f"{v/d:.1%}" for k, v in sorted(rush.items())})
print("blitzers on dropbacks", {k: f"{v/d:.1%}" for k, v in sorted(blitz.items())})
print("box count", {k: f"{v/n:.1%}" for k, v in sorted(box.items()) if v/n > .005})
print("backfield", {k: f"{v/n:.1%}" for k, v in sorted(bf.items()) if v/n > .005})
print("read thrown", {k: f"{v/d:.1%}" for k, v in sorted(read.items()) if v/d > .003})
print("\nby season: motion, PA, RPO, screen, blitz/db")
for y in sorted(yr):
    c = yr[y]; print(y, c["n"], *(f"{c[k]/c['n']:.1%}" for k in ["is_motion","is_play_action","is_rpo","is_screen_pass"]), f"{c['blitz']/max(1,c['db']):.1%}")
