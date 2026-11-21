"""Automated check of a built report viewer (V7). Standard library only.

1. The page loads nothing from the internet (no http/https script, link, image, font or CSS url).
2. Every embedded JSON block parses and has meta.schemaVersion.
3. Each tab opens in headless Microsoft Edge and reports data-ok="1" in its #status element.
4. Optionally saves a screenshot per tab for Rob to look at.

Usage:
  py tools/league/viewer/check_viewer.py build/viewer-sample/index.html [--shots build/viewer-sample/shots]
Exit code 0 = everything passed, 1 = a failure (listed), 2 = Edge not found.
"""
import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

TABS = ["league", "schedule", "season", "team", "player", "draft", "fog", "development", "staff", "moves", "depth", "cap", "draftroom", "frontoffice", "draftvalue", "freeagency", "gameplan", "practice", "injuries", "coaches", "morale", "lockerroom", "club", "story", "health", "talentflow", "market", "trades", "scouting", "owner", "business", "charts"]
EDGE_PATHS = [r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
              r"C:\Program Files\Microsoft\Edge\Application\msedge.exe"]
EXTERNAL = re.compile(r"""(?:\b(?:src|href)\s*=\s*["']\s*(?:https?:)?//)|(?:url\(\s*["']?\s*(?:https?:)?//)|(?:@import\s+["']?(?:https?:)?//)""", re.I)
DATA_BLOCK = re.compile(r'<script type="application/json" id="(data-[^"]+)">(.*?)</script>', re.S)
STATUS = re.compile(r'<div id="status"[^>]*?data-ok="([^"]*)"[^>]*>(.*?)</div>', re.S)


def find_edge(given):
    for p in [given] + EDGE_PATHS if given else EDGE_PATHS:
        if p and os.path.exists(p):
            return p
    return None


def run_edge(edge, profile, args, timeout=90):
    cmd = [edge, "--headless=new", "--disable-gpu", "--no-first-run", "--no-default-browser-check",
           f"--user-data-dir={profile}", "--virtual-time-budget=10000"] + args
    return subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=timeout)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("html")
    ap.add_argument("--shots", help="folder for one PNG per tab")
    ap.add_argument("--edge", help="path to msedge.exe")
    ap.add_argument("--tabs", default=",".join(TABS), help="comma-separated tab hashes, e.g. league,fog/NY")
    ap.add_argument("--size", default="1400,1800")
    a = ap.parse_args()
    failures = []
    passed = 0
    path = Path(a.html).resolve()
    text = path.read_text(encoding="utf-8")

    hits = sorted(set(m.group(0) for m in EXTERNAL.finditer(text)))
    if hits:
        failures.append(f"page references external resources: {hits[:5]}")
    else:
        passed += 1
    blocks = DATA_BLOCK.findall(text)
    if not blocks:
        failures.append("no embedded data blocks found")
    for name, body in blocks:
        try:
            doc = json.loads(body)
            if doc.get("meta", {}).get("schemaVersion") is None:
                failures.append(f"{name}: no meta.schemaVersion")
            else:
                passed += 1
        except json.JSONDecodeError as e:
            failures.append(f"{name}: JSON does not parse ({e})")

    edge = find_edge(a.edge)
    if not edge:
        print("Microsoft Edge not found; pass --edge <path to msedge.exe>")
        sys.exit(2)
    if a.shots:
        os.makedirs(a.shots, exist_ok=True)
    url = path.as_uri()
    with tempfile.TemporaryDirectory() as profile:
        for tab in [t for t in a.tabs.split(",") if t]:
            r = run_edge(edge, profile, ["--dump-dom", f"{url}#{tab}"])
            m = STATUS.search(r.stdout)
            if not m:
                failures.append(f"#{tab}: no status element in the rendered page (Edge exit {r.returncode})")
            elif m.group(1) != "1":
                failures.append(f"#{tab}: status {m.group(1)!r} — {m.group(2).strip()[:300]}")
            else:
                passed += 1
                print(f"ok   #{tab}")
            if a.shots:
                shot = os.path.abspath(os.path.join(a.shots, tab.replace("/", "_") + ".png"))
                run_edge(edge, profile, ["--hide-scrollbars", f"--window-size={a.size}", f"--screenshot={shot}", f"{url}#{tab}"])
                if not os.path.exists(shot):
                    failures.append(f"#{tab}: screenshot was not written")
    for f in failures:
        print("FAIL", f)
    print(f"{passed} checks passed, {len(failures)} failed")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
