# Lays out make_tackle_variants.py's preview frames as one GIF: each tackle's six variants in a 3 x 2 grid, played
# together (shorter ones hold their last frame), one tackle after another. Needs Pillow.
#   py art/tackle/preview_gif.py <preview dir> <out.gif>
import json
import os
import sys

from PIL import Image

src, out = sys.argv[1], sys.argv[2]
with open(os.path.join(src, "manifest.json")) as f:
    tackles = json.load(f)
gif = []
for t in tackles:
    seqs = t["variants"]
    n = max(len(q) for q in seqs)
    for i in range(n + 8):
        sheet = Image.new("RGB", (480 * 3, 300 * 2), (240, 240, 235))
        for k, q in enumerate(seqs):
            sheet.paste(Image.open(q[min(i, len(q) - 1)]).convert("RGB"), ((k % 3) * 480, (k // 3) * 300))
        gif.append(sheet.resize((960, 400)).quantize(colors=32))
gif[0].save(out, save_all=True, append_images=gif[1:], duration=66, loop=0, optimize=True)
print("%d frames -> %s" % (len(gif), out))
