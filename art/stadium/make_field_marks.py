"""The field's painted marks as one mask texture, for the turf material (M_Turf; stadium plan steps 1-2).

  py art/stadium/make_field_marks.py            -> art/stadium/turf/T_FieldMarks_NFL.png and T_FieldMarks_College.png

Drawn by Edge (headless) on a canvas and read back through the page (the canvas's PNG printed into the DOM), so any size
works. One pixel grid over the whole turf box the game spawns: 150 x 76.55 yd (450 x 229.66 ft), centred on midfield,
8192 x 4096 px (about 18 px a foot: a 4 in line is 6 px).

Channels:
  R  white paint: the 6 ft border outside the sidelines and end lines, the 8 in goal lines, a 4 in line every 5 yards
     (stopping 8 in short of the border), 2 ft ticks every yard 4 in inside the border and at the hashes, the try line
     (1 yard long, on the 2), the numbers (6 ft tall, 4 ft wide, tops 9 yd in from the sideline, bottoms toward it) and
     an arrow beside each number but the 50 (36 in sides, 18 in base, pointing to the nearer goal).
  G  yellow paint: the coaches' line, 8 in wide, 6 ft behind the border, goal line to goal line.
  B  wear: soft patches between the hashes (most between the 20s), in the goal mouths and in front of the benches.

Hashes (NFL Rule 1): inner edges 70 ft 9 in from each sideline (18 ft 6 in apart, the goalposts' width); college: 60 ft
(40 ft apart). Top view: image x = the field's length (own end zone left), image y = the game's +Y downward, so the
texture reads unmirrored from above; the marks are the same turned 180 degrees, as a real field is.
"""
import base64
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT_DIR = os.path.join(HERE, "turf")
EDGE = r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
FONT = os.environ.get("FIELD_FONT", "Bahnschrift")

PAGE = r"""<!DOCTYPE html><html><body><pre id="out"></pre><script>
const W = 8192, H = 4096;
const LEN = 450, WID = 229.66;            // feet the image covers (the turf box)
const SX = W / LEN, SY = H / WID;         // px a foot
const HASH = %(hash)s;                    // feet from the sideline to the hash's inner edge
const FONT = "%(font)s";

function canvas() { const c = document.createElement('canvas'); c.width = W; c.height = H; return c; }
// Feet: x from the offense's own goal line (end zones -30..0 and 300..330), y from the middle (+y = image down).
function feet(ctx) { ctx.setTransform(SX, 0, 0, SY, SX * (LEN / 2 - 150), SY * (WID / 2)); }

const main = canvas(), m = main.getContext('2d');
m.fillStyle = '#000'; m.fillRect(0, 0, W, H);
feet(m);

// --- R: white paint --------------------------------------------------------------------------------------------
const w = canvas(), p = w.getContext('2d');
feet(p); p.fillStyle = '#fff';
const rect = (x0, y0, x1, y1) => p.fillRect(Math.min(x0, x1), Math.min(y0, y1), Math.abs(x1 - x0), Math.abs(y1 - y0));
const IN = 1 / 12;
// The border: 6 ft outside the sidelines and end lines.
rect(-36, -86, 336, -80); rect(-36, 80, 336, 86);
rect(-36, -86, -30, 86); rect(330, -86, 336, 86);
// Goal lines, 8 in, in the end zone.
rect(-8 * IN, -80, 0, 80); rect(300, -80, 300 + 8 * IN, 80);
// A line every 5 yards, 4 in, stopping 8 in short of the border.
for (let yd = 5; yd <= 95; yd += 5) rect(yd * 3 - 2 * IN, -80 + 8 * IN, yd * 3 + 2 * IN, 80 - 8 * IN);
// Ticks every yard: 2 ft at the border (4 in inside it) and at both hashes.
for (let yd = 1; yd <= 99; ++yd) {
  if (yd %% 5 === 0) continue;
  const x = yd * 3;
  for (const s of [-1, 1]) {
    rect(x - 2 * IN, s * (80 - 4 * IN), x + 2 * IN, s * (80 - 4 * IN - 2));
    rect(x - 2 * IN, s * (80 - HASH), x + 2 * IN, s * (80 - HASH - 2));
  }
}
// The try line: 1 yard long, on the 2.
for (const x of [6, 294]) rect(x - 2 * IN, -1.5, x + 2 * IN, 1.5);
// The numbers and arrows. Each number's tens digit on the goal side of its line... both digits 4 x 6 ft, 1 ft off the line.
function glyph(ch, cx, cy, rot) {
  // Draw ch filling a 4 x 6 ft box centred at (cx, cy) turned rot (0: upright, bottom to +y).
  // One scale for every digit (the widest fills 4 ft, the tallest 6 ft), so a 1 stays narrow; each centred in its box.
  const g = document.createElement('canvas').getContext('2d');
  g.font = "bold 400px " + FONT;
  let maxW = 0, maxH = 0;
  for (let d = 0; d < 10; ++d) {
    const k = g.measureText(String(d));
    maxW = Math.max(maxW, k.actualBoundingBoxLeft + k.actualBoundingBoxRight);
    maxH = Math.max(maxH, k.actualBoundingBoxAscent + k.actualBoundingBoxDescent);
  }
  const mt = g.measureText(ch);
  const gw = mt.actualBoundingBoxLeft + mt.actualBoundingBoxRight, gh = mt.actualBoundingBoxAscent + mt.actualBoundingBoxDescent;
  p.save();
  p.translate(cx, cy); p.rotate(rot); p.scale(4 / maxW, 6 / maxH);
  p.font = "bold 400px " + FONT; p.textBaseline = 'alphabetic';
  p.fillText(ch, -gw / 2 + mt.actualBoundingBoxLeft, gh / 2 - mt.actualBoundingBoxDescent);
  p.restore();
}
function arrow(tipX, cy, dir) {
  // Base 18 in along y at the number's side, the two 36 in sides meeting at the tip toward the goal (dir -1 / +1).
  const h = Math.sqrt(9 - 0.75 * 0.75);
  p.beginPath(); p.moveTo(tipX, cy); p.lineTo(tipX - dir * h, cy - 0.75); p.lineTo(tipX - dir * h, cy + 0.75); p.closePath(); p.fill();
}
for (let yd = 10; yd <= 90; yd += 10) {
  const shown = String(yd <= 50 ? yd : 100 - yd), x = yd * 3;
  for (const s of [-1, 1]) {
    const cy = s * (80 - 24);             // 21..27 ft in: centre 24
    const rot = s > 0 ? 0 : Math.PI;      // bottoms toward the sideline
    // Reading order: from this sideline, the left digit is toward -x on the +y side, toward +x on the -y side.
    const left = x - s * 3, right = x + s * 3;
    glyph(shown[0], left, cy, rot); glyph(shown[1], right, cy, rot);
    if (yd !== 50) {
      const dir = yd < 50 ? -1 : 1;       // to the nearer goal
      const top = s * (80 - 27);          // the number's top edge
      arrow(x + dir * (5.5 + Math.sqrt(9 - 0.5625)), top - s * 1.25, dir);
    }
  }
}
// White into red.
m.setTransform(1, 0, 0, 1, 0, 0);
m.globalCompositeOperation = 'lighter';
function tinted(src, colour) {
  const t = canvas(), c = t.getContext('2d');
  c.drawImage(src, 0, 0);
  c.globalCompositeOperation = 'multiply'; c.fillStyle = colour; c.fillRect(0, 0, W, H);
  c.globalCompositeOperation = 'destination-in'; c.drawImage(src, 0, 0);
  return t;
}
m.drawImage(tinted(w, '#f00'), 0, 0);

// --- G: yellow paint: the coaches' line --------------------------------------------------------------------------
const y = canvas(), q = y.getContext('2d');
feet(q); q.fillStyle = '#fff';
q.fillRect(0, 92, 300, 8 * IN); q.fillRect(0, -92 - 8 * IN, 300, 8 * IN);
m.drawImage(tinted(y, '#0f0'), 0, 0);

// --- B: wear ------------------------------------------------------------------------------------------------------
let seed = 12345;
const rnd = () => (seed = (seed * 1103515245 + 12345) & 0x7fffffff) / 0x7fffffff;
const r = canvas(), b = r.getContext('2d');
b.fillStyle = '#000'; b.fillRect(0, 0, W, H);
feet(b);
function blob(x, y, rx, ry, a) {
  b.fillStyle = 'rgba(255,255,255,' + a + ')';
  b.beginPath(); b.ellipse(x, y, rx, ry, rnd() * Math.PI, 0, 2 * Math.PI); b.fill();
}
// Between the hashes, heaviest between the 20s and round midfield, and the snaps' spots in the middle.
for (let i = 0; i < 900; ++i) {
  const x = -6 + rnd() * 312;
  const inside = x > 60 && x < 240 ? 1 : 0.6;
  const yy = (rnd() - 0.5) * 2 * (80 - HASH + 4);
  blob(x, yy, 2 + rnd() * 5, 1.5 + rnd() * 4, 0.10 * inside + rnd() * 0.10);
}
for (let i = 0; i < 260; ++i) blob(-6 + rnd() * 312, (rnd() - 0.5) * 10, 1.5 + rnd() * 3, 1 + rnd() * 2.5, 0.12 + rnd() * 0.12);
// The goal mouths (the kicks' and the goal-line plays' ground).
for (const gx of [-4, 304]) for (let i = 0; i < 80; ++i) blob(gx + (rnd() - 0.5) * 30, (rnd() - 0.5) * 34, 2 + rnd() * 4, 2 + rnd() * 3, 0.12 + rnd() * 0.12);
// In front of each bench (between the 32s, from the sideline to the coaches' line).
for (const s of [-1, 1]) for (let i = 0; i < 220; ++i)
  blob(96 + rnd() * 108, s * (80 + rnd() * 13), 2 + rnd() * 5, 1 + rnd() * 3, 0.10 + rnd() * 0.14);
const soft = canvas(), sc = soft.getContext('2d');
sc.filter = 'blur(' + Math.round(1.6 * SX) + 'px)';
sc.drawImage(r, 0, 0);
m.drawImage(tinted(soft, '#00f'), 0, 0);

document.getElementById('out').textContent = main.toDataURL('image/png');
</script></body></html>"""


def make(name, hash_ft):
    os.makedirs(OUT_DIR, exist_ok=True)
    html = os.path.join(OUT_DIR, "raw", f"marks_{name}.html")
    os.makedirs(os.path.dirname(html), exist_ok=True)
    with open(html, "w", encoding="utf-8") as f:
        f.write(PAGE % {"hash": hash_ft, "font": FONT})
    run = subprocess.run([EDGE, "--headless", "--disable-gpu", "--virtual-time-budget=60000", "--dump-dom",
                          "file:///" + html.replace("\\", "/")], capture_output=True, timeout=600)
    dom = run.stdout.decode("utf-8", "replace")
    m = re.search(r"data:image/png;base64,([A-Za-z0-9+/=]+)", dom)
    if not m:
        print("FAILED", name, run.stderr.decode("utf-8", "replace")[-2000:])
        return False
    out = os.path.join(OUT_DIR, f"T_FieldMarks_{name}.png")
    with open(out, "wb") as f:
        f.write(base64.b64decode(m.group(1)))
    print("MARKS ->", out, os.path.getsize(out), "bytes")
    return True


if __name__ == "__main__":
    ok = make("NFL", 70.75) and make("College", 60.0)
    sys.exit(0 if ok else 1)
