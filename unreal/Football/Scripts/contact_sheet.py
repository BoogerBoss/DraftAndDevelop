"""A contact sheet from a folder of frames (3D roadmap captures: a drive as one picture).

Blender, headless (its Python has numpy; no PIL needed):
  blender.exe -b --python contact_sheet.py -- <frames dir> <out.png> [columns=4] [thumb width=480] [pick=all|i,j,k...]
Frames are taken in name order; 'pick' keeps only those indices (0-based).
"""
import os
import sys

import bpy
import numpy as np


def main():
    argv = sys.argv[sys.argv.index("--") + 1:]
    src, out = argv[0], argv[1]
    cols = int(argv[2]) if len(argv) > 2 else 4
    tw = int(argv[3]) if len(argv) > 3 else 480
    files = sorted(f for f in os.listdir(src) if f.lower().endswith(".png"))
    if len(argv) > 4 and argv[4] != "all":
        keep = [int(x) for x in argv[4].split(",")]
        files = [files[i] for i in keep if i < len(files)]
    thumbs = []
    for f in files:
        img = bpy.data.images.load(os.path.join(src, f))
        w, h = img.size
        px = np.array(img.pixels[:], dtype=np.float32).reshape(h, w, 4)
        step = max(1, w // tw)
        thumbs.append(px[::step, ::step, :])
        bpy.data.images.remove(img)
    th, tw2 = thumbs[0].shape[0], thumbs[0].shape[1]
    rows = (len(thumbs) + cols - 1) // cols
    gap = 4
    H = rows * th + (rows + 1) * gap
    W = cols * tw2 + (cols + 1) * gap
    sheet = np.zeros((H, W, 4), dtype=np.float32)
    sheet[:, :, 3] = 1.0
    sheet[:, :, :3] = 0.08
    for i, t in enumerate(thumbs):
        r, c = i // cols, i % cols
        # (Blender's pixel rows run bottom-up: the first frame goes at the top.)
        y0 = H - gap - (r + 1) * th - r * gap
        x0 = gap + c * (tw2 + gap)
        sheet[y0:y0 + t.shape[0], x0:x0 + t.shape[1], :] = t
    img = bpy.data.images.new("sheet", W, H, alpha=False)
    img.pixels[:] = sheet.ravel()
    img.filepath_raw = out
    img.file_format = "PNG"
    img.save()
    print(f"CONTACT_SHEET: {len(thumbs)} frames -> {out} ({W}x{H})")


main()
