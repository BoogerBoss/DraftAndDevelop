"""Blind A/B ratings for the booth (booth plan 6c).

Two steps. First make transcripts with tune (the same seeds both times):

    build/all/tools/tune/Release/tune.exe --booth 12 --booth-golden <dirA>                        (A: the line files now)
    build/all/tools/tune/Release/tune.exe --booth 12 --booth-golden <dirB> --booth-data <data B>  (B: the change under test)

Then:

    py tools/commentary/ab.py make <dirA> <dirB> <session dir> [--sets 8] [--quarter 2] [--seed 1]
    (rate: read each set_NN.txt, fill ratings.csv; don't open key.json)
    py tools/commentary/ab.py score <session dir>

Each set shows two anonymised transcripts (one quarter of the same game) in random order, because SCoReS found the
first clip rated lower whatever it held. Half the sets are A against B; the other half are real commentary (A)
against C, a mismatch control: A with its stories and angles swapped in from other games. Ratings are 1-5 on three
scales: fit (does what they say fit this game), variety, keep (would you keep listening). If C doesn't rate below
real commentary, the scales aren't sensitive enough to trust the A/B result.
"""
import csv
import json
import os
import random
import statistics
import sys

SWAPPED = {"Story", "StoryFollow", "Angle", "Sifted"}  # what the mismatch control takes from another game
SCALES = ["fit", "variety", "keep"]


def read(path):
    with open(path, encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def quarter_text(rows, q):
    out = []
    for r in rows:
        if r["quarter"] != str(q):
            continue
        out.append(f'{r["clock"]:>5}  {r["speaker"]}: {r["text"]}')
    return "\n".join(out)


def mismatch(rows, others, rng):
    """A's game with every story / angle line replaced by one of the same event from another game."""
    pool = {}
    for o in others:
        for r in o:
            if r["event"] in SWAPPED:
                pool.setdefault(r["event"], []).append(r["text"])
    out = []
    for r in rows:
        r = dict(r)
        if r["event"] in SWAPPED and pool.get(r["event"]):
            r["text"] = rng.choice(pool[r["event"]])
        out.append(r)
    return out


def make(a_dir, b_dir, session, sets, quarter, seed):
    rng = random.Random(seed)
    names = sorted(n for n in os.listdir(a_dir) if n.endswith(".tsv") and os.path.exists(os.path.join(b_dir, n)))
    if len(names) < 2:
        sys.exit("need at least two games in both folders (the same seeds)")
    os.makedirs(session, exist_ok=True)
    games = {n: (read(os.path.join(a_dir, n)), read(os.path.join(b_dir, n))) for n in names}
    rng.shuffle(names)
    key = []
    with open(os.path.join(session, "ratings.csv"), "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f)
        w.writerow(["set", "transcript"] + SCALES + ["note"])
        for i in range(sets):
            game = names[i % len(names)]
            a, b = games[game]
            if i % 2 == 0:
                pair = [("A", a), ("B", b)]
            else:
                others = [games[n][0] for n in names if n != game]
                pair = [("A", a), ("C", mismatch(a, others, rng))]
            rng.shuffle(pair)
            with open(os.path.join(session, f"set_{i + 1:02d}.txt"), "w", encoding="utf-8") as t:
                t.write(f"Set {i + 1}: two broadcasts of quarter {quarter} of the same game. Rate each 1-5 on fit, variety and keep.\n")
                for k, (_, rows) in enumerate(pair):
                    t.write(f"\n===== Transcript {k + 1} =====\n\n{quarter_text(rows, quarter)}\n")
            for k, (cond, _) in enumerate(pair):
                key.append({"set": i + 1, "transcript": k + 1, "condition": cond, "game": game})
                w.writerow([i + 1, k + 1, "", "", "", ""])
    with open(os.path.join(session, "key.json"), "w", encoding="utf-8") as f:
        json.dump(key, f)
    print(f"wrote {sets} sets to {session}: rate them in ratings.csv, then run: ab.py score {session}")


def score(session):
    key = {(k["set"], k["transcript"]): k["condition"] for k in json.load(open(os.path.join(session, "key.json"), encoding="utf-8"))}
    by = {}
    missing = 0
    for r in csv.DictReader(open(os.path.join(session, "ratings.csv"), encoding="utf-8")):
        cond = key[(int(r["set"]), int(r["transcript"]))]
        for s in SCALES:
            if not r[s].strip():
                missing += 1
                continue
            by.setdefault((cond, s), []).append(float(r[s]))
    if missing:
        print(f"{missing} ratings left blank (skipped)")
    print("condition  " + "  ".join(f"{s:>8}" for s in SCALES) + "   (mean, n)")
    for cond, label in (("A", "A (now)"), ("B", "B (change)"), ("C", "C (mismatch)")):
        cells = []
        for s in SCALES:
            v = by.get((cond, s), [])
            cells.append(f"{statistics.mean(v):5.2f} {len(v):2d}" if v else "    -   ")
        print(f"{label:<12}" + "  ".join(cells))
    real = [x for s in SCALES for x in by.get(("A", s), [])]
    ctrl = [x for s in SCALES for x in by.get(("C", s), [])]
    if real and ctrl:
        ok = statistics.mean(ctrl) < statistics.mean(real)
        print("mismatch control rated " + ("below" if ok else "NOT below") + " real commentary" +
              ("" if ok else ": the scales aren't sensitive enough to trust the A/B result"))


def main(argv):
    if len(argv) >= 5 and argv[1] == "make":
        opt = {"--sets": 8, "--quarter": 2, "--seed": 1}
        for i in range(5, len(argv) - 1):
            if argv[i] in opt:
                opt[argv[i]] = int(argv[i + 1])
        make(argv[2], argv[3], argv[4], opt["--sets"], opt["--quarter"], opt["--seed"])
    elif len(argv) == 3 and argv[1] == "score":
        score(argv[2])
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main(sys.argv)
