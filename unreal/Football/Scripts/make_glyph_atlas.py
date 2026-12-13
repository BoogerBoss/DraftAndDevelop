"""The jersey's lettering (jersey v2 step 3): four team fonts, digits and letters, each with its outlines, as one texture.

  py unreal/Football/Scripts/make_glyph_atlas.py

art/player_meshy/textures/T_Glyphs.png, 4096 x 2048, drawn by Edge (headless) on a canvas. Font f (0 block, 1 condensed,
2 serif, 3 modern; data/uniforms/README.md) owns the band y = 512 f .. 512 f + 512:
  - its digits 0-9 in the top half, cell d at x = 256 d, 256 x 256;
  - its letters A-Z, then ' . - in the bottom half, cell c at x = 128 c, 128 x 256 (names on the back).
Channels: R the glyph, G the glyph with a 1st outline round it (OUTLINE of the cell's height), B with a 2nd outline
(twice that). Every glyph of a font is drawn at one scale, its ink INK of the cell's height (room for the outlines), centred
in its cell; the material (Scripts/add_jersey_v2.py) reads the same constants. Each font's digit width as a share of its
height (the narrowest font tightest) is in GLYPH_ASPECT there.
"""
import json
import os
import subprocess

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
OUT = os.path.join(REPO, "art", "player_meshy", "textures", "T_Glyphs.png")
HTML = os.path.join(REPO, "art", "player_meshy", "textures", "raw", "glyphs.html")
EDGE = r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
FONTS = ["900 220px 'Arial Black'", "400 220px Impact", "700 220px Georgia", "700 220px Bahnschrift"]
INK = 0.74        # the ink's height in its cell (the outlines go round it)
OUTLINE = 0.055   # one outline's width, a share of the cell's height

page = """<!DOCTYPE html><html><head><style>html,body{margin:0;background:#000;overflow:hidden}</style></head><body>
<canvas id="c" width="4096" height="2048"></canvas><script>
const FONTS = %s, INK = %f, OUT = %f;
const W = 4096, H = 2048;
const out = document.getElementById('c').getContext('2d');
out.fillStyle = '#000'; out.fillRect(0, 0, W, H);
const LETTERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ'.-";
// One channel at a time on a scratch canvas: grow = 0 the glyph, 1 one outline, 2 two.
function layer(grow) {
  const cv = document.createElement('canvas'); cv.width = W; cv.height = H;
  const c = cv.getContext('2d');
  c.fillStyle = '#000'; c.fillRect(0, 0, W, H);
  c.fillStyle = '#fff'; c.strokeStyle = '#fff'; c.lineJoin = 'round';
  FONTS.forEach((font, f) => {
    c.font = font; c.textBaseline = 'alphabetic';
    const cells = [];
    for (let d = 0; d < 10; ++d) cells.push({ch: String(d), x: d * 256, y: f * 512, w: 256, h: 256});
    for (let i = 0; i < LETTERS.length; ++i) cells.push({ch: LETTERS[i], x: i * 128, y: f * 512 + 256, w: 128, h: 256});
    // one scale per font: the tallest digit's ink INK of the cell (letters at the same scale, so a name's capitals line up)
    let Hd = 0, Wd = 0;
    for (let d = 0; d < 10; ++d) { const m = c.measureText(String(d)); Hd = Math.max(Hd, m.actualBoundingBoxAscent + m.actualBoundingBoxDescent); Wd = Math.max(Wd, m.actualBoundingBoxLeft + m.actualBoundingBoxRight); }
    for (const cell of cells) {
      const m = c.measureText(cell.ch);
      const s = cell.h * INK / Hd;
      // a letter cell is half a digit cell's width: squeeze the letters a little more if the widest wouldn't fit
      const sx = Math.min(s, (cell.w - 2 * OUT * cell.h * 2) / Math.max(1, Wd * (cell.w === 128 ? 0.9 : 1)));
      c.save();
      c.beginPath(); c.rect(cell.x, cell.y, cell.w, cell.h); c.clip();
      c.translate(cell.x + cell.w / 2, cell.y + cell.h / 2);
      c.scale(sx, s);
      const x = -(m.actualBoundingBoxRight - m.actualBoundingBoxLeft) / 2;
      const y = (m.actualBoundingBoxAscent - m.actualBoundingBoxDescent) / 2;
      if (grow > 0) { c.lineWidth = 2 * grow * OUT * cell.h / s; c.strokeText(cell.ch, x, y); }
      c.fillText(cell.ch, x, y);
      c.restore();
    }
  });
  return c.getImageData(0, 0, W, H).data;
}
const R = layer(0), G = layer(1), B = layer(2);
const img = out.createImageData(W, H);
for (let i = 0; i < W * H * 4; i += 4) { img.data[i] = R[i]; img.data[i + 1] = G[i]; img.data[i + 2] = B[i]; img.data[i + 3] = 255; }
out.putImageData(img, 0, 0);
</script></body></html>""" % (json.dumps(FONTS), INK, OUTLINE)
os.makedirs(os.path.dirname(HTML), exist_ok=True)
open(HTML, "w", encoding="utf-8").write(page)
if os.path.exists(OUT):
    os.remove(OUT)
subprocess.run([EDGE, "--headless", "--disable-gpu", "--hide-scrollbars", "--force-device-scale-factor=1",
                "--window-size=4096,2048", f"--screenshot={OUT}", "file:///" + HTML.replace("\\", "/")],
               timeout=180, check=False)
print("GLYPHS ->", OUT, "ok" if os.path.exists(OUT) else "MISSING")
