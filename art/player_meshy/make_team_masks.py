"""Team-colour masks for the Meshy player (art/player_meshy).

Run headless with Blender (it bundles numpy):
  D:/Blender-5.3.1/blender.exe -b --factory-startup --python art/player_meshy/make_team_masks.py -- <source basecolor.png> <out dir>

Reads the painted base colour (navy jersey/socks, white pants/trim, skin) and writes:
  T_Player_Mask.png   R = primary team colour (the navy parts), G = secondary (the white/grey parts),
                      B = skin. Where R + G + B < 1 the original paint shows (dark trim, cleat studs, black).
  T_Player_Shade.png  grey: the original's light and dark detail (folds, seams, dirt) relative to its group's
                      own colour, stored halved (0.5 = the group's average; the material doubles it).
  T_Player_MaskPreview.png  a 1024 px look at the mask, for checking.

The material (M_PlayerTeam) then builds:
  tint  = (R * Primary + G * Secondary) * Shade * 2
  final = Original * (1 - R - G) * lerp(1, SkinTint, B) + tint
All maths in linear colour.
"""
import bpy, sys, os
import numpy as np

argv = sys.argv[sys.argv.index("--") + 1:]
src, out_dir = argv[0], argv[1]
os.makedirs(out_dir, exist_ok=True)

img = bpy.data.images.load(src)
w, h = img.size
px = np.empty(w * h * 4, np.float32)
img.pixels.foreach_get(px)
srgb = px.reshape(-1, 4)[:, :3].copy()      # 8-bit PNG: Blender hands back the stored (sRGB) values / 255


def to_linear(c):
    return np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)


def smoothstep(e0, e1, x):
    t = np.clip((x - e0) / (e1 - e0), 0.0, 1.0)
    return t * t * (3 - 2 * t)


lin = to_linear(srgb)
lum = lin @ np.array([0.2126, 0.7152, 0.0722], np.float32)

# Hue / saturation / value on the stored sRGB values (what the eye sees in the image).
r, g, b = srgb.T
mx = srgb.max(1)
mn = srgb.min(1)
d = np.maximum(mx - mn, 1e-6)
sat = np.where(mx > 1e-6, (mx - mn) / np.maximum(mx, 1e-6), 0.0)
hue = np.where(mx == r, ((g - b) / d) % 6, np.where(mx == g, (b - r) / d + 2, (r - g) / d + 4)) * 60.0
val = mx

# Group weights (soft edges, so borders blend rather than step).
blue = smoothstep(185, 200, hue) * (1 - smoothstep(275, 290, hue))
primary = blue * smoothstep(0.15, 0.30, sat) * smoothstep(0.015, 0.03, val)
skinhue = smoothstep(0, 5, hue) * (1 - smoothstep(40, 50, hue)) + (hue > 350)
skin = skinhue * smoothstep(0.22, 0.32, sat) * (1 - smoothstep(0.75, 0.85, sat)) * smoothstep(0.15, 0.22, val)
grey = (1 - smoothstep(0.12, 0.25, sat)) * smoothstep(0.22, 0.32, val)   # white, shaded white, dirt, silver
secondary = grey * (1 - primary) * (1 - skin)
skin = skin * (1 - primary)
total = primary + secondary + skin
over = total > 1
for m in (primary, secondary, skin):
    m[over] /= total[over]

# Reference brightness of each group: its median, so Shade 0.5 = "an average pixel of this group".
ref_p = float(np.median(lum[primary > 0.9]))
ref_s = float(np.median(lum[secondary > 0.9]))
ref = np.where(primary + secondary > 1e-4,
               (primary * ref_p + secondary * ref_s) / np.maximum(primary + secondary, 1e-4), 1.0)
shade = np.clip(lum / ref * 0.5, 0.0, 1.0)
shade = np.where(primary + secondary > 1e-4, shade, 0.5)

print(f"size {w}x{h}  primary {np.mean(primary > 0.5) * 100:.1f}%  secondary {np.mean(secondary > 0.5) * 100:.1f}%"
      f"  skin {np.mean(skin > 0.5) * 100:.1f}%  ref lum primary {ref_p:.4f} secondary {ref_s:.4f}")


def save(name, rgba, size=None):
    im = bpy.data.images.new(name, w, h, alpha=True, float_buffer=False)
    im.colorspace_settings.name = "Non-Color"
    im.pixels.foreach_set(rgba.astype(np.float32).ravel())
    if size:
        im.scale(size, size)
    im.filepath_raw = os.path.join(out_dir, name + ".png")
    im.file_format = "PNG"
    im.save()


one = np.ones_like(primary)
save("T_Player_Mask", np.stack([primary, secondary, skin, one], 1))
save("T_Player_Shade", np.stack([shade, shade, shade, one], 1))
save("T_Player_MaskPreview", np.stack([primary, secondary, skin, one], 1), 1024)
print("wrote", out_dir)
