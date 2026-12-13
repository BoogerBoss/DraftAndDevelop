"""The words painted on the turf (stadium plan, bowl extras): every team name and city the end zones or midfield may show,
in one mask atlas, so they are paint on the grass like the yard numbers instead of floating text.

  py art/stadium/make_field_names.py   -> art/stadium/turf/T_FieldNames.png and data/stadiums/field-names.json

The names: every identity's and identity-pool name and every slot's and city file's city (data/league), upper case, sorted,
plus HOME and AWAY. Drawn by Edge (headless) like make_field_marks.py, in the same font (Bahnschrift bold): white on black,
one name a cell of 1024 x 120 px, 4 cells a row, centred, the capitals 86 px tall; a long name is squeezed to fit. The
index (data/stadiums/field-names.json) lists the names in cell order and how much of its cell each one's width uses; the
game (FootballField::PaintGame) reads it and falls back to text for a name not in it. Rerun after adding teams or cities,
then the headless Scripts/make_field_logo.py, which imports the atlas and builds M_FieldName.
"""
import base64
import json
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
OUT = os.path.join(HERE, "turf", "T_FieldNames.png")
INDEX = os.path.join(ROOT, "data", "stadiums", "field-names.json")
EDGE = r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
FONT = os.environ.get("FIELD_FONT", "Bahnschrift")
CELL_W, CELL_H, COLS = 1024, 120, 4

PAGE = r"""<!DOCTYPE html><html><body><pre id="out"></pre><script>
const NAMES = %(names)s, CW = %(cw)d, CH = %(ch)d, COLS = %(cols)d, H = %(h)d;
const c = document.createElement('canvas'); c.width = CW * COLS; c.height = H;
const g = c.getContext('2d');
g.fillStyle = '#000'; g.fillRect(0, 0, c.width, c.height);
g.fillStyle = '#fff'; g.textAlign = 'center'; g.textBaseline = 'alphabetic';
g.font = 'bold 122px %(font)s';
const used = [];
NAMES.forEach((n, i) => {
  const x = (i %% COLS) * CW, y = Math.floor(i / COLS) * CH;
  const w = g.measureText(n).width, room = CW - 24, sq = Math.min(1, room / w);
  g.save(); g.translate(x + CW / 2, y + CH - 17); g.scale(sq, 1); g.fillText(n, 0, 0); g.restore();
  used.push(Math.min(w, room) / CW + 8 / CW);
});
document.getElementById('out').textContent = JSON.stringify(used) + '|' + c.toDataURL('image/png');
</script></body></html>"""


def jsonc(path):
    text = open(path, encoding="utf-8").read()
    return json.loads(re.sub(r"(?m)^\s*//.*$", "", text))


def names():
    league = os.path.join(ROOT, "data", "league")
    teams = jsonc(os.path.join(league, "teams.json"))
    out = {"HOME", "AWAY"}
    out |= {i["name"] for i in teams["identities"]} | {s["city"] for s in teams["slots"]}
    for alts in jsonc(os.path.join(league, "identity-pool.json"))["pool"].values():
        out |= {a["name"] for a in alts}
    out |= {c["name"] for c in jsonc(os.path.join(league, "cities.json"))["cities"]}
    return sorted({n.upper() for n in out})


def main():
    ns = names()
    rows = (len(ns) + COLS - 1) // COLS
    h = 1
    while h < rows * CELL_H:
        h *= 2
    html = os.path.join(HERE, "turf", "raw", "field_names.html")
    os.makedirs(os.path.dirname(html), exist_ok=True)
    with open(html, "w", encoding="utf-8") as f:
        f.write(PAGE % {"names": json.dumps(ns), "cw": CELL_W, "ch": CELL_H, "cols": COLS, "h": h, "font": FONT})
    run = subprocess.run([EDGE, "--headless", "--disable-gpu", "--virtual-time-budget=30000", "--dump-dom",
                          "file:///" + html.replace("\\", "/")], capture_output=True, timeout=600)
    m = re.search(r"(\[[0-9.,e\- ]*\])\|data:image/png;base64,([A-Za-z0-9+/=]+)", run.stdout.decode("utf-8", "replace"))
    if not m:
        print("FAILED", run.stderr.decode("utf-8", "replace")[-2000:])
        return 1
    with open(OUT, "wb") as f:
        f.write(base64.b64decode(m.group(2)))
    used = [round(u, 4) for u in json.loads(m.group(1))]
    with open(INDEX, "w", encoding="utf-8", newline="\n") as f:
        json.dump({"_note": "Written by art/stadium/make_field_names.py: the turf names atlas (T_FieldNames), cell order.",
                   "size": [CELL_W * COLS, h], "cell": [CELL_W, CELL_H], "cols": COLS, "rows": h // CELL_H, "names": ns, "used": used}, f, indent=1)
        f.write("\n")
    print(f"NAMES -> {OUT} ({len(ns)} names, {CELL_W * COLS} x {h}) and {INDEX}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
