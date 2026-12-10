"""Run a doctest program's tests in parallel slices, each memory-capped, and combine the results.

    py tools/test_shards.py [--jobs N] [--gb G] [--timeout S] -- <tests.exe> [doctest filters...]

Examples (from the repo root):
    py tools/test_shards.py -- build/all/mgmt/Release/footballmgmt_tests.exe -tse=slow   # mgmt tier 1
    py tools/test_shards.py -- build/all/mgmt/Release/footballmgmt_tests.exe             # mgmt, everything
    py tools/test_shards.py -- build/all/sim/Release/footballsim_tests.exe -ts=slow      # the sim's slow set

How: lists the tests that pass the filters, deals them into N slices balanced by each test's last measured
time (kept beside the exe in <exe>.times.json; a new test counts as the median), and runs every slice as its
own process through tools/capped.py (each capped at G GB, so N x G is the most it can ever take). Each slice
names its tests exactly (commas escaped), and the script checks every listed test ran once. Tests that share a
fixture stay together: every test that calls a function returning a reference to a static (a league
simulated once and read by several tests, e.g. test_roster.cpp's run()) goes into one slice, so that league is
simulated once a run instead of once a slice. Their recorded times then show the fixture on the first test only.

Defaults: 16 slices x 1.5 GB (24 GB worst case on a 32 GB machine; a slice measured 0.6 GB at most), 3600 s a slice. A slice past its time
is killed and reported as a hang with the test it was in. Logs: <exe folder>/shards/slice-K.txt.
Exit code: 0 all passed; 1 a failure, hang, memory cap or a test missing.
"""
import html
import json
import os
import re
import statistics
import subprocess
import sys
import threading
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
CAPPED = HERE / "capped.py"
DURATION = re.compile(r"^(\d+(?:\.\d+)?) s: (.*)$")
SUMMARY = re.compile(r"^\[doctest\] test cases:\s*(\d+)\s*\|\s*(\d+) passed\s*\|\s*(\d+) failed\s*\|\s*(\d+) skipped")


def list_tests(exe, filters):
    """The tests that pass the filters (in listing order), and each one's source file."""
    out = subprocess.run([exe, "--list-test-cases", "--no-version", "--reporters=xml"] + filters, capture_output=True,
                         text=True, encoding="utf-8", errors="replace").stdout
    found = re.findall(r'<TestCase name="([^"]*)" filename="([^"]*)" line="(\d+)"', out)
    return [html.unescape(n) for n, _, _ in found], {html.unescape(n): (f, int(l)) for n, f, l in found}


# A shared fixture: a top-level function returning a reference (`YearRun& run()`, `static League& league()`), a league
# simulated once and read by several tests
FIXTURE = re.compile(r"^(?:static\s+)?[A-Za-z_][\w:<>, ]*&\s*([a-z_]\w*)\(\)\s*$", re.M)


def fixture_groups(where):
    """Test name -> "file|fixture" for every test whose body calls a shared fixture (its first, if several)."""
    groups, by_file = {}, {}
    for name, (f, line) in where.items():
        by_file.setdefault(f, []).append((line, name))
    for f, tests in by_file.items():
        try:
            src = Path(f).read_text(encoding="utf-8", errors="replace").splitlines()
        except OSError:
            continue
        fixtures = FIXTURE.findall("\n".join(src))
        if not fixtures:
            continue
        calls = re.compile(r"\b(" + "|".join(map(re.escape, fixtures)) + r")\(\)")
        tests.sort()
        for i, (line, name) in enumerate(tests):
            end = tests[i + 1][0] - 1 if i + 1 < len(tests) else len(src)
            m = calls.search("\n".join(src[line - 1:end]))
            if m:
                groups[name] = f + "|" + m.group(1)
    return groups


def escape(name):
    # A non-ASCII character (an em dash) doesn't survive the Windows command line: match it with a wildcard
    name = re.sub(r"[^\x00-\x7f]+", "*", name)
    return name.replace("\\", "\\\\").replace(",", "\\,")


def deal(names, times, jobs, groups=None):
    known = [times[n] for n in names if n in times]
    guess = statistics.median(known) if known else 1.0
    cost = {n: times.get(n, guess) for n in names}
    # units: the tests that call one shared fixture together (it is built once in that slice); every other test alone
    units, grouped = [], {}
    for n in names:
        g = (groups or {}).get(n)
        if g:
            if g not in grouped:
                grouped[g] = []
                units.append(grouped[g])
            grouped[g].append(n)
        else:
            units.append([n])
    slices = [[] for _ in range(jobs)]
    load = [0.0] * jobs
    for u in sorted(units, key=lambda u: -sum(cost[n] for n in u)):  # longest first, onto the lightest slice
        k = load.index(min(load))
        slices[k].extend(u)
        load[k] += sum(cost[n] for n in u)
    return [(s, l) for s, l in zip(slices, load) if s]


def main():
    args = sys.argv[1:]
    jobs, gb, timeout = 16, 1.5, 3600
    while args and args[0] != "--":
        flag = args.pop(0)
        if flag == "--jobs":
            jobs = int(args.pop(0))
        elif flag == "--gb":
            gb = float(args.pop(0))
        elif flag == "--timeout":
            timeout = int(args.pop(0))
        else:
            print(__doc__)
            return 2
    if not args or args[0] != "--" or len(args) < 2:
        print(__doc__)
        return 2
    exe = str(Path(args[1]).resolve())
    filters = args[2:]
    if not os.path.isfile(exe):
        print("test_shards.py: no program at", exe)
        return 2

    times_file = Path(exe + ".times.json")
    times = json.loads(times_file.read_text(encoding="utf-8-sig")) if times_file.exists() else {}
    names, where = list_tests(exe, filters)
    if not names:
        print("test_shards.py: no tests pass those filters")
        return 1
    slices = deal(names, times, max(1, jobs), fixture_groups(where))
    logdir = Path(exe).parent / "shards"
    logdir.mkdir(exist_ok=True)
    print(f"test_shards.py: {len(names)} tests in {len(slices)} slices x {gb:g} GB cap"
          f" (estimated longest slice {max(l for _, l in slices):.0f} s)", flush=True)

    results = [None] * len(slices)
    t0 = time.time()

    def run(k, tests):
        log = logdir / f"slice-{k + 1}.txt"
        cmd = [sys.executable, str(CAPPED), "--gb", str(gb), "--", exe] + filters + \
              ["--duration=true", "--test-case=" + ",".join(escape(n) for n in tests)]
        start = time.time()
        with open(log, "w", encoding="utf-8", errors="replace") as f:
            p = subprocess.Popen(cmd, stdout=f, stderr=subprocess.STDOUT)
            try:
                code = p.wait(timeout=timeout)
                hung = False
            except subprocess.TimeoutExpired:
                p.kill()  # capped.py's job object takes the test program down with it
                p.wait()
                code, hung = -1, True
        results[k] = (tests, code, hung, time.time() - start, log)

    threads = [threading.Thread(target=run, args=(k, s)) for k, (s, _) in enumerate(slices)]
    for t in threads:
        t.start()
    for t in threads:
        t.join()

    total = passed = failed = skipped = 0
    ran, bad = set(), False
    for k, (tests, code, hung, secs, log) in enumerate(results):
        text = log.read_text(encoding="utf-8", errors="replace").splitlines()
        got = None
        for line in text:
            m = DURATION.match(line)
            if m:
                times[m.group(2)] = float(m.group(1))
                ran.add(m.group(2))
            m = SUMMARY.match(line)
            if m:
                got = tuple(int(x) for x in m.groups())
        peak = next((l for l in text if l.startswith("capped.py:")), "")
        status = "ok"
        if hung:
            stuck = next((n for n in tests if n not in ran), "?")
            status = f"HUNG past {timeout} s, in: {stuck}"
        elif "hit the" in peak:
            status = "HIT THE MEMORY CAP"
        elif got is None:
            stuck = next((n for n in tests if n not in ran), "?")
            status = f"CRASHED (exit {code}), in: {stuck}"
        elif got[2] > 0:
            status = f"{got[2]} FAILED"
        if got:
            total += got[0]; passed += got[1]; failed += got[2]
            if k == 0:  # every slice skips the others' tests; the real skips (the filters) are the rest
                skipped = got[3] - (len(names) - len(tests))
        if status != "ok":
            bad = True
        print(f"  slice {k + 1:2}: {len(tests):3} tests, {secs:6.0f} s, {peak.replace('capped.py: ', '')} - {status}")
        if got and got[2] > 0:  # the failing blocks, as doctest printed them
            block, keep = [], False
            for line in text:
                if line.startswith("====="):
                    if keep:
                        print("\n".join("      " + b for b in block))
                    block, keep = [], False
                    continue
                block.append(line)
                keep = keep or "ERROR" in line or "FATAL" in line
            if keep:
                print("\n".join("      " + b for b in block))

    missing = [n for n in names if n not in ran]
    if missing and not bad:
        bad = True
        print(f"  {len(missing)} listed test(s) never ran, e.g.: {missing[0]}")
    times_file.write_text(json.dumps(dict(sorted(times.items())), indent=0), encoding="utf-8")
    print(f"[doctest] test cases: {total} | {passed} passed | {failed} failed | {skipped} skipped"
          f"  ({time.time() - t0:.0f} s wall, {len(slices)} slices)")
    return 1 if bad or failed else 0


if __name__ == "__main__":
    sys.exit(main())
