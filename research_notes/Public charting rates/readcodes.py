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
S = C.defaultdict(C.Counter); AY = C.defaultdict(list)
for fn in sorted(glob.glob(root + "/pbp/*.csv.gz")):
    for r in csv.DictReader(gzip.open(fn, "rt", encoding="utf-8")):
        if r["qb_dropback"] != "1": continue
        c = ch.get((r["game_id"], str(int(float(r["play_id"])))))
        if not c: continue
        k = c["read_thrown"] or "(blank)"; s = S[k]; s["n"] += 1
        s["pass_attempt"] += r["pass_attempt"] == "1"; s["complete"] += r["complete_pass"] == "1"
        s["sack"] += r["sack"] == "1"; s["scramble"] += r["qb_scramble"] == "1"; s["int"] += r["interception"] == "1"
        s["screen"] += T(c["is_screen_pass"]); s["oop"] += T(c["is_qb_out_of_pocket"]); s["throwaway"] += T(c["is_throw_away"])
        s["rpo"] += T(c["is_rpo"]); s["pa"] += T(c["is_play_action"]); s["behindLOS"] += (f(r["air_yards"]) or 99) <= 0
        s["rb_target"] += r["receiver_player_id"] != "" and False
        a = f(r["air_yards"])
        if a is not None and r["pass_attempt"] == "1" and r["sack"] != "1": AY[k].append(a)
cols = ["pass_attempt","complete","sack","scramble","int","screen","oop","throwaway","rpo","pa","behindLOS"]
print(f"{'code':8s} {'n':>6s} " + " ".join(f"{c[:8]:>8s}" for c in cols) + "  airYds  med")
for k in sorted(S, key=lambda k: -S[k]["n"]):
    s = S[k]; n = s["n"]; ay = sorted(AY[k])
    print(f"{k:8s} {n:6d} " + " ".join(f"{s[c]/n:8.1%}" for c in cols) + f"  {sum(ay)/max(1,len(ay)):6.1f}  {ay[len(ay)//2] if ay else 0:5.1f}")
