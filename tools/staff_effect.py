"""#20 R3 staff-effect test (Rob 2026-12-11): does a better coach make a difference?

For every row (a staff role) and every seed, the same league is lived twice with the first team's role holders held at 5
(poor) and at 15 (elite) on the role's key ratings (league.exe --staff-effect). The two runs are paired by seed; each
measure is elite minus poor, averaged over the league years, with its standard error across seeds.

A row FAILS if the coach moves nothing (the difference isn't two standard errors in the right direction); it's
in range when the difference sits in the placeholder target (docs/design/proposals/20-enhanced-soak.md R3); WATCH if a
coach is worth more than a star player (a points margin above a 90 quarterback's +3.74 a game over a 75, the sim's
position-impact report).

usage: py tools/staff_effect.py [--seeds 24] [--years 5] [--teams 8] [--jobs 16] [--rows hc,oc,...] [--out FILE]
"""
import argparse
import json
import math
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LEAGUE = ROOT / "build/all/tools/league/Release/league.exe"
STAR_MARGIN = 3.74  # points a game: a 90 QB over a 75 (docs/reports/position-impact.md)
GAMES = 17          # wins are scaled to a 17-game season

ROWS = {
    # row: (label, measure, target low, target high, unit)
    "hc": ("Head coach (game management, influence, game preparation)", "wins", 1.0, 2.0, "wins a season"),
    "oc": ("Offensive coordinator (offence, play-calling, game preparation)", "pf", 1.5, 3.0, "points scored a game"),
    "dc": ("Defensive coordinator (defence, play-calling, game preparation)", "pa", 1.5, 3.0, "points allowed a game (fewer)"),
    "pos": ("Position coaches (technical, mental, physical teaching)", "grow3", 2.0, 4.0, "overall over 3 seasons, players 24 and under"),
    "med": ("Doctor, trainer, physio, strength and conditioning", "inj", 10.0, 20.0, "% fewer injured player-days"),
    "st": ("Special teams coordinator", "margin", 0.25, 1.0, "points margin a game (all phases)"),
    "scout": ("Director of player personnel and college scouts", "rookie", 0.5, None, "drafted rookies' true potential overall"),
}


def run_one(row, level, seed, years, teams, gb):
    cmd = [sys.executable, str(ROOT / "tools/capped.py"), "--gb", str(gb), "--", str(LEAGUE), "--staff-effect", row,
           str(level), "--seed", str(seed), "--teams", str(teams), "--soak-seasons", str(years)]
    p = subprocess.run(cmd, capture_output=True, text=True, timeout=3600, cwd=ROOT)
    lines = [json.loads(x) for x in p.stdout.splitlines() if x.startswith("{")]
    if p.returncode != 0 or len(lines) < years:
        raise RuntimeError(f"{row} {level} seed {seed}: exit {p.returncode}, {len(lines)} years\n{p.stderr[-2000:]}")
    return lines


def summarise(lines):
    g = sum(x["games"] for x in lines)
    yn = len(lines)
    out = {
        "wins": sum(x["wins"] for x in lines) / g * GAMES,
        "pf": sum(x["pf"] for x in lines) / g,
        "pa": sum(x["pa"] for x in lines) / g,
        "margin": (sum(x["pf"] for x in lines) - sum(x["pa"] for x in lines)) / g,
        "grow3": 3 * sum(x["youngGrowth"] for x in lines) / yn,
        "injDays": sum(x["injDays"] for x in lines) / yn,
    }
    rn = sum(x["rookieN"] for x in lines)
    out["rookie"] = sum(x["rookiePot"] * x["rookieN"] for x in lines) / rn if rn else 0.0
    return out


def mean_se(xs):
    n = len(xs)
    m = sum(xs) / n
    if n < 2:
        return m, float("inf")
    v = sum((x - m) ** 2 for x in xs) / (n - 1)
    return m, math.sqrt(v / n)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--seeds", type=int, default=24)
    ap.add_argument("--years", type=int, default=5)
    ap.add_argument("--teams", type=int, default=8)
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 2))
    ap.add_argument("--gb", type=int, default=3)
    ap.add_argument("--rows", default=",".join(ROWS))
    ap.add_argument("--out", default=str(ROOT / "docs/tuning-staffeffect.txt"))
    a = ap.parse_args()
    rows = [r for r in a.rows.split(",") if r]
    jobs = [(r, lv, s) for r in rows for s in range(1, a.seeds + 1) for lv in (5, 15)]
    t0 = time.time()
    res = {}
    with ThreadPoolExecutor(a.jobs) as ex:
        futs = {ex.submit(run_one, r, lv, s, a.years, a.teams, a.gb): (r, lv, s) for r, lv, s in jobs}
        done = 0
        for f, k in futs.items():
            res[k] = summarise(f.result())
            done += 1
            if done % 20 == 0:
                print(f"{done}/{len(jobs)} runs, {time.time() - t0:.0f} s", flush=True)

    out = []
    out.append("# #20 R3 staff-effect test (tools/staff_effect.py)")
    out.append(f"# {a.teams}-team league, {a.seeds} seeds x {a.years} league years, the first team's staff held at 5 vs 15;")
    out.append(f"# elite minus poor, paired by seed (mean +- standard error). {len(jobs)} runs, {time.time() - t0:.0f} s on {a.jobs} jobs.")
    out.append("")
    verdicts = {}
    for r in rows:
        label, meas, lo, hi, unit = ROWS[r]
        d, dm = [], []
        for s in range(1, a.seeds + 1):
            p, e = res[(r, 5, s)], res[(r, 15, s)]
            if meas == "pa":
                d.append(p["pa"] - e["pa"])
            elif meas == "inj":
                d.append(100.0 * (p["injDays"] - e["injDays"]) / p["injDays"] if p["injDays"] else 0.0)
            else:
                d.append(e[meas] - p[meas])
            dm.append(e["margin"] - p["margin"])
        m, se = mean_se(d)
        mm, mse = mean_se(dm)
        moved = m > 2 * se
        if not moved:
            v = "FAIL (moves nothing)"
        elif m < lo:
            v = "LOW (moves, below target)"
        elif hi is not None and m > hi:
            v = "HIGH (above target)"
        else:
            v = "PASS"
        if mm > STAR_MARGIN:
            v += "; WATCH: worth more than a star player"
        verdicts[r] = v
        tgt = f"{lo:g} to {hi:g}" if hi is not None else f"a clear edge (> {lo:g})"
        out.append(f"{label}")
        out.append(f"  {unit}: {m:+.2f} +- {se:.2f} (target {tgt}) -> {v}")
        out.append(f"  points margin a game: {mm:+.2f} +- {mse:.2f} (a star player: +{STAR_MARGIN})")
        base = [res[(r, 5, s)] for s in range(1, a.seeds + 1)]
        out.append("  poor coach's team, mean: " + ", ".join(
            f"{k} {sum(b[k] for b in base) / len(base):.2f}" for k in ("wins", "pf", "pa", "grow3", "injDays", "rookie")))
        out.append("")
    text = "\n".join(out) + "\n"
    print(text)
    Path(a.out).write_text(text, encoding="utf-8")
    print(f"written {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
