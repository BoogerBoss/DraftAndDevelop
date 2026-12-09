"""Golden booth broadcasts: regenerate them and compare with the stored set (booth plan, Phase 0).

    py tools/commentary/golden/diff.py                 # exit 0: no change; 1: something changed
    py tools/commentary/golden/diff.py --update        # print the summary, then overwrite the stored set
    py tools/commentary/golden/diff.py --data DIR      # read the line files from DIR (a scratch copy) instead

The commands that make the set are in tests/booth_golden/manifest.json. Each transcript is one tab-separated row per
booth line: play, quarter, clock, event, speaker, slot, rule, variant, text.
"""

import argparse
import difflib
import json
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
GOLDEN = ROOT / "tests" / "booth_golden"


def read_rows(path):
    lines = path.read_text(encoding="utf-8").splitlines()
    return lines[1:] if lines else []  # the header row aside


def regenerate(manifest, out, data):
    for run in manifest["runs"]:
        cmd = [str(ROOT / c) if i == 0 else c.replace("{out}", str(out)) for i, c in enumerate(run["command"])]
        if data:
            cmd += [run["data_flag"], str(Path(data).resolve())]
        r = subprocess.run(cmd, cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, timeout=run.get("timeout_s", 600))
        if r.returncode != 0:
            sys.exit(f"'{run['name']}' failed (exit {r.returncode}): {r.stderr.decode(errors='replace')[-500:]}")
        for f in run["files"]:
            if not (out / f).exists():
                sys.exit(f"'{run['name']}' did not write {f}")


def field(row, i):
    parts = row.split("\t")
    return parts[i] if i < len(parts) else ""


def compare(name, old, new):
    """The changes in one game: (play, old rule, new rule, old text, new text)."""
    changes = []
    sm = difflib.SequenceMatcher(a=old, b=new, autojunk=False)
    for op, a0, a1, b0, b1 in sm.get_opcodes():
        if op == "equal":
            continue
        for k in range(max(a1 - a0, b1 - b0)):
            o = old[a0 + k] if a0 + k < a1 else None
            n = new[b0 + k] if b0 + k < b1 else None
            play = field(o if o is not None else n, 0)
            changes.append((play, field(o, 6) if o else "-", field(n, 6) if n else "-",
                            field(o, 8) if o else "(none)", field(n, 8) if n else "(none)"))
    return changes


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--update", action="store_true", help="overwrite the stored golden set after the summary")
    ap.add_argument("--data", help="line files folder to use instead of data/commentary (self-tests)")
    args = ap.parse_args()

    manifest = json.loads((GOLDEN / "manifest.json").read_text(encoding="utf-8"))
    with tempfile.TemporaryDirectory() as tmp:
        out = Path(tmp)
        regenerate(manifest, out, args.data)
        games_changed = lines_changed = total = 0
        report = []
        for run in manifest["runs"]:
            for f in run["files"]:
                old_path = GOLDEN / f
                old = read_rows(old_path) if old_path.exists() else []
                new = read_rows(out / f)
                total += len(new)
                ch = compare(f, old, new)
                if ch:
                    games_changed += 1
                    lines_changed += len(ch)
                    report.append((f, ch))
        print(f"golden: {sum(len(r['files']) for r in manifest['runs'])} games, {total} lines; "
              f"{games_changed} games changed, {lines_changed} lines changed")
        for f, ch in report:
            for play, orule, nrule, otext, ntext in ch:
                print(f"\n{f}  play {play}")
                print(f"  rule: {orule} -> {nrule}" if orule != nrule else f"  rule: {orule}")
                print(f"  old:  {otext}")
                print(f"  new:  {ntext}")
        if args.update:
            for run in manifest["runs"]:
                for f in run["files"]:
                    shutil.copyfile(out / f, GOLDEN / f)
            print("\ngolden set updated")
            return 0
        return 1 if games_changed else 0


if __name__ == "__main__":
    sys.exit(main())
