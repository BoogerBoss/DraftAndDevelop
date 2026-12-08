"""The jersey digits 0-9 as one texture, for numbers drawn into the uniform's materials (M_PlayerTeam, M_FootballHelmet).

  py unreal/Football/Scripts/make_digit_atlas.py

A 2048 x 256 strip: ten cells 204.8 px wide, digit d in cell d, red on black (green its outline, blue the stitching: tackle twill), the digits scaled alike (a block face; the
widest and tallest ink 92% of the cell, each centred) so a two-digit number is just two cells side by
side. Drawn by Edge (headless) on a canvas: art/player_meshy/textures/T_Digits.png.
"""
import os
import subprocess

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
OUT = os.path.join(REPO, "art", "player_meshy", "textures", "T_Digits.png")
HTML = os.path.join(REPO, "art", "player_meshy", "textures", "raw", "digits.html")
EDGE = r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
FONT = os.environ.get("DIGIT_FONT", "900 300px 'Arial Black'")

page = """<!DOCTYPE html><html><head><style>html,body{margin:0;background:#000;overflow:hidden}</style></head><body>
<canvas id="c" width="2048" height="256"></canvas><script>
const c = document.getElementById('c').getContext('2d');
c.fillStyle = '#000'; c.fillRect(0, 0, 2048, 256);
c.font = "%s"; c.textBaseline = 'alphabetic';
const cw = 204.8, ch = 256, fill = 0.84;
let W = 0, H = 0;   // one scale for every digit (the widest fills its cell): a 1 stays narrow, as on a jersey
for (let d = 0; d < 10; ++d) {
  const m = c.measureText(String(d));
  W = Math.max(W, m.actualBoundingBoxLeft + m.actualBoundingBoxRight);
  H = Math.max(H, m.actualBoundingBoxAscent + m.actualBoundingBoxDescent);
}
const sx = cw * fill / W, sy = ch * fill / H;
// Tackle twill (Direction A): R the number's face, G the face and its outline layer (OUTLINE of the height each side),
// B the stitching: a dashed seam just inside the face's edge and another inside the outline's edge.
const OUTLINE = 0.04, SEAM = 0.008;
c.globalCompositeOperation = 'lighter';
for (let d = 0; d < 10; ++d) {
  const m = c.measureText(String(d));
  const x = -(m.actualBoundingBoxRight - m.actualBoundingBoxLeft) / 2, y = (m.actualBoundingBoxAscent - m.actualBoundingBoxDescent) / 2;
  const unit = H;   // the digit's height in font units: line widths as a share of it
  c.save();
  c.translate(d * cw + cw / 2, ch / 2);
  c.scale(sx, sy);
  c.lineJoin = 'round';
  c.fillStyle = '#00ff00'; c.strokeStyle = '#00ff00'; c.lineWidth = 2 * OUTLINE * unit;
  c.strokeText(String(d), x, y); c.fillText(String(d), x, y);
  c.fillStyle = '#ff0000'; c.fillText(String(d), x, y);
  c.strokeStyle = '#0000ff'; c.lineWidth = SEAM * unit; c.setLineDash([0.02 * unit, 0.015 * unit]);
  c.save(); c.clip(); c.restore();
  c.strokeText(String(d), x, y);
  c.lineWidth = SEAM * unit;
  c.restore();
}
</script></body></html>""" % FONT
os.makedirs(os.path.dirname(HTML), exist_ok=True)
open(HTML, "w", encoding="utf-8").write(page)
if os.path.exists(OUT):
    os.remove(OUT)
subprocess.run([EDGE, "--headless", "--disable-gpu", "--hide-scrollbars", "--force-device-scale-factor=1",
                "--window-size=2048,256", f"--screenshot={OUT}", "file:///" + HTML.replace("\\", "/")],
               timeout=120, check=False)
print("DIGITS ->", OUT, "ok" if os.path.exists(OUT) else "MISSING")
