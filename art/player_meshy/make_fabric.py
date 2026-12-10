"""The jersey's fabric: a tiling knit normal map for M_PlayerTeam's cloth (Rob 2026-12-07: the team colours "are
currently very shiny"; add texture).

  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/make_fabric.py -- <abs art/player_meshy>

Writes textures/T_FabricKnit_N.png (512 px, OpenGL normal: green = up the texture; Unreal's import flips it) and
textures/T_FabricKnit_H.png (the height, for the colour's slight darkening between stitches).
One tile is 16 x 16 stitches. The bodies' uniforms carry about 80 in per UV unit (measured on WR/RB/LB, 73-89 in), so
M_PlayerTeam's KnitTiling 24 makes a tile 3.3 in and a stitch 1/5 in: a jersey knit you see up close that fades to plain
colour at playing distance (the mips average it out).
Each stitch is a V of two slanted loops (a stockinette knit), with a small vent hole between columns every other row
(the mesh of a game jersey).
"""
import bpy, sys, os
import numpy as np

ROOT = sys.argv[sys.argv.index("--") + 1]
N, CELLS = 512, 16
c = N // CELLS
u = (np.arange(N) + 0.5) / c                                   # position in stitches
U, V = np.meshgrid(u, u)                                      # V: rows (down the image)
fu, fv = U % 1.0 - 0.5, V % 1.0 - 0.5                         # inside a stitch, -0.5..0.5
row = np.floor(V).astype(int)

def loop(x0, ang):
    """A slanted loop: an ellipse 0.28 wide, 0.62 long, centred at (x0, 0), turned by ang."""
    ca, sa = np.cos(ang), np.sin(ang)
    x, y = fu - x0, fv
    a = x * ca + y * sa
    b = -x * sa + y * ca
    return np.exp(-((a / 0.16) ** 2 + (b / 0.36) ** 2))

h = np.maximum(loop(-0.22, np.radians(25)), loop(0.22, np.radians(-25)))
# vents: between columns (fu near +-0.5) in odd rows, a small round hole
hole = np.exp(-(((np.abs(fu) - 0.5) / 0.09) ** 2 + (fv / 0.12) ** 2)) * (row % 2 == 1)
h = np.clip(h - 0.9 * hole, 0.0, 1.0)

# normal from the height's slope (wraps at the edges: it tiles)
k = 2.2                                                       # strength: how deep the knit reads
dx = (np.roll(h, -1, 1) - np.roll(h, 1, 1)) * 0.5 * c / 4
dy = (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * 0.5 * c / 4
n = np.dstack([-k * dx, k * dy, np.ones_like(h)])             # image rows run down; OpenGL green points up
n /= np.linalg.norm(n, axis=2, keepdims=True)


def save(name, rgb):
    img = bpy.data.images.new(name, N, N, alpha=False)
    px = np.dstack([rgb, np.ones((N, N))])[::-1]               # Blender's pixels start at the bottom row
    img.pixels = px.astype(np.float32).ravel()
    img.filepath_raw = os.path.join(ROOT, "textures", name + ".png")
    img.file_format = "PNG"
    img.save()
    print("FABRIC wrote", img.filepath_raw)


save("T_FabricKnit_N", n * 0.5 + 0.5)
save("T_FabricKnit_H", np.dstack([h, h, h]))
