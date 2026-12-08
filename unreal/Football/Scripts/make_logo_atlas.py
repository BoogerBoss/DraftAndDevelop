"""The league's logos (data/league/logos.json, two-colour SVG marks) as one texture for the helmet's sides.

  py unreal/Football/Scripts/make_logo_atlas.py

Lays the logos on an 8 x 8 grid of 256 px cells in logos.json's order (a team's FFootballTeamInfo::Logo is that place),
the primary colour {P} drawn pure red and the secondary {S} pure green on black, and has Edge (headless) shoot it:
art/player_meshy/textures/T_LogoAtlas.png. M_FootballHelmet reads red as the team's primary, green as its secondary.
"""
import json
import os
import subprocess

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
LOGOS = json.load(open(os.path.join(REPO, "data", "league", "logos.json"), encoding="utf-8"))["logos"]
OUT = os.path.join(REPO, "art", "player_meshy", "textures", "T_LogoAtlas.png")
HTML = os.path.join(REPO, "art", "player_meshy", "textures", "raw", "logo_atlas.html")
EDGE = r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
CELL, GRID = 256, 8
PAD = 12   # each logo drawn inside its cell with a margin: the texture's mips don't bleed between neighbours

cells = []
for i, logo in enumerate(LOGOS):
    svg = logo["svg"].replace("{P}", "#FF0000").replace("{S}", "#00FF00")
    svg = svg.replace("<svg ", '<svg width="100%" height="100%" ', 1)
    x, y = (i % GRID) * CELL, (i // GRID) * CELL
    cells.append(f'<div style="position:absolute;left:{x + PAD}px;top:{y + PAD}px;width:{CELL - 2 * PAD}px;'
                 f'height:{CELL - 2 * PAD}px">{svg}</div>')
page = ('<!DOCTYPE html><html><head><style>html,body{margin:0;background:#000;overflow:hidden;'
        f'width:{CELL * GRID}px;height:{CELL * GRID}px}}</style></head><body>' + "".join(cells) + "</body></html>")
os.makedirs(os.path.dirname(HTML), exist_ok=True)
open(HTML, "w", encoding="utf-8").write(page)
if os.path.exists(OUT):
    os.remove(OUT)
subprocess.run([EDGE, "--headless", "--disable-gpu", "--hide-scrollbars", "--force-device-scale-factor=1",
                f"--window-size={CELL * GRID},{CELL * GRID}", f"--screenshot={OUT}", "file:///" + HTML.replace("\\", "/")],
               timeout=120, check=False)
print("LOGO_ATLAS", len(LOGOS), "logos ->", OUT, "ok" if os.path.exists(OUT) else "MISSING")
