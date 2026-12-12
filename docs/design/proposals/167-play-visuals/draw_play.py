# Draws Smash from data/plays as a sample sheet for #167. Route shapes from rulebook 13.
import re, json
lib = json.loads(re.sub(r'(?m)//.*$', '', open(r'D:/football/data/plays/library.json', encoding='utf-8').read()))
play = next(p for p in lib['pass'] if p['id'] == 'smash')
S = 13; W = 54*S; TOP = 31; BOT = 9            # yards shown downfield / behind
H = (TOP+BOT)*S
OX = 40; OY = 80                                  # field origin on the sheet
def P(x, y):  # x depth (yd, + downfield), y across (+ = offense's left = screen left)
    return OX + W/2 - y*S, OY + (TOP - x)*S
ROUTES = {'go':[(40,0)],'seam':[(40,-1.5)],'hitch':[(6,0),(5,0)],'corner':[(12,0),(28,10)],
          'curl':[(12,0),(10,-1.5)],'flat':[(1,4),(3,12),(4,25)]}
spots = {'outside':(-0.5,19),'slot':(-1,9),'slot_away':(-1,-9),'outside_away':(-0.5,-19)}
out = []
a = out.append
a(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W+OX*2+300} {H+OY+60}" font-family="Segoe UI, Arial" font-size="13">')
a('<defs><marker id="ar" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z" fill="#111"/></marker>'
  '<marker id="arg" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path d="M0,0 L10,5 L0,10 z" fill="#777"/></marker></defs>')
a(f'<rect width="100%" height="100%" fill="#fff"/>')
# title block
a(f'<text x="{OX}" y="30" font-size="22" font-weight="700">{play["name"]}</text>')
a(f'<text x="{OX}" y="52" fill="#444">Family: {play["family"]} · Formation: {play["formation"]} · Personnel: any · Drop: {play["drop"]} · Reads from {play["read_at"]} s · "{play["read"]["text"]}"</text>')
# field
a(f'<rect x="{OX}" y="{OY}" width="{W}" height="{H}" fill="#f4f7f2" stroke="#bbb"/>')
for yd in range(-5, TOP+1, 5):
    _, yy = P(yd, 0); a(f'<line x1="{OX}" y1="{yy}" x2="{OX+W}" y2="{yy}" stroke="#d5dcd2"/>')
    if yd > 0: a(f'<text x="{OX+4}" y="{yy-3}" fill="#999" font-size="11">+{yd}</text>')
for hy in (3.08, -3.08):  # hash marks (NFL-width hashes are 18.5 ft apart; FLA placeholder)
    for yd in range(-BOT, TOP):
        xx, yy = P(yd, hy); a(f'<line x1="{xx-3}" y1="{yy}" x2="{xx+3}" y2="{yy}" stroke="#ccc"/>')
_, los = P(0, 0); a(f'<line x1="{OX}" y1="{los}" x2="{OX+W}" y2="{los}" stroke="#2a6fdb" stroke-width="2"/>')
_, ltg = P(10, 0); a(f'<line x1="{OX}" y1="{ltg}" x2="{OX+W}" y2="{ltg}" stroke="#e0b000" stroke-width="2" stroke-dasharray="8 5"/>')
a(f'<text x="{OX+W-90}" y="{ltg-4}" fill="#b08a00" font-size="11">line to gain</text>')
# line: C square, others circles
for i, y in enumerate((2.4, 1.2, 0, -1.2, -2.4)):
    xx, yy = P(-0.7, y)
    if y == 0: a(f'<rect x="{xx-7}" y="{yy-7}" width="14" height="14" fill="#fff" stroke="#111" stroke-width="2"/>')
    else: a(f'<circle cx="{xx}" cy="{yy}" r="7" fill="#fff" stroke="#111" stroke-width="2"/>')
    # pass pro: short T
    a(f'<line x1="{xx}" y1="{yy+7}" x2="{xx}" y2="{yy+15}" stroke="#111" stroke-width="2"/><line x1="{xx-5}" y1="{yy+15}" x2="{xx+5}" y2="{yy+15}" stroke="#111" stroke-width="2"/>')
# QB and drop
qx, qy = P(-5, 0); a(f'<circle cx="{qx}" cy="{qy}" r="8" fill="#111"/><text x="{qx-34}" y="{qy+4}" font-weight="700">QB</text>')
dx, dy = P(-6.5, 0); a(f'<line x1="{qx}" y1="{qy+8}" x2="{dx}" y2="{dy}" stroke="#111" stroke-dasharray="3 3" marker-end="url(#ar)"/>')
# receivers
order = play['read']['progression']; labels = {'outside':'X','slot':'H','slot_away':'Y','outside_away':'Z','back':'RB'}
def path(pts): return 'M' + ' L'.join(f'{x:.1f},{y:.1f}' for x, y in pts)
for slot, (sx, sy) in spots.items():
    side = 1 if sy > 0 else -1
    r = play['assignments'][slot]['route']
    pts = [P(sx, sy)] + [P(sx + dx_, sy + side*ay) for dx_, ay in ROUTES[r]]
    a(f'<path d="{path(pts)}" fill="none" stroke="#111" stroke-width="2.5" marker-end="url(#ar)"/>')
    x0, y0 = pts[0]
    a(f'<circle cx="{x0}" cy="{y0}" r="8" fill="#fff" stroke="#111" stroke-width="2"/><text x="{x0-4.5}" y="{y0+4.5}" font-size="12" font-weight="700">{labels[slot][0]}</text>')
    n = order.index(slot)+1; ex, ey = pts[-1]
    a(f'<circle cx="{ex+side*-16}" cy="{ey-12}" r="9" fill="#c0392b"/><text x="{ex+side*-16-4}" y="{ey-8}" fill="#fff" font-size="12" font-weight="700">{n}</text>')
    if r == 'corner':  # coverage conversions (rulebook 13): two-high flatten, one-high push
        for alt in ([(12,0),(16.5,8)], [(12,0),(24,10)]):
            apts = [P(sx, sy)] + [P(sx + dx_, sy + side*ay) for dx_, ay in alt]
            a(f'<path d="{path(apts[1:])}" fill="none" stroke="#777" stroke-width="1.5" stroke-dasharray="5 4" marker-end="url(#arg)"/>')
    # open time at the break
    t = {'slot':1.75,'outside':1.05,'outside_away':1.6}.get(slot)
    if t: bx, by = pts[1]; a(f'<text x="{bx+side*8 - (34 if side<0 else 0)}" y="{by+16}" fill="#2a6fdb" font-size="11">{t} s</text>')
# back: swing to his side, 2 yd behind the line, 12 wide
bpts = [P(-5,-1.5), P(-5.5,-5), P(-3.5,-9), P(-2,-12)]
a(f'<path d="M{bpts[0][0]},{bpts[0][1]} C{bpts[1][0]},{bpts[1][1]} {bpts[2][0]},{bpts[2][1]} {bpts[3][0]},{bpts[3][1]}" fill="none" stroke="#111" stroke-width="2.5" marker-end="url(#ar)"/>')
bx, by = bpts[0]; a(f'<circle cx="{bx}" cy="{by}" r="8" fill="#fff" stroke="#111" stroke-width="2"/><text x="{bx-4.5}" y="{by+4.5}" font-size="12" font-weight="700">R</text>')
ex, ey = bpts[3]; a(f'<circle cx="{ex+14}" cy="{ey-14}" r="9" fill="#c0392b"/><text x="{ex+10}" y="{ey-10}" fill="#fff" font-size="12" font-weight="700">5</text>')
a(f'<text x="{ex-10}" y="{ey+20}" fill="#2a6fdb" font-size="11">checkdown 2.0 s</text>')
# key defender (the flat defender), ghosted
kx, ky = P(5, 13); a(f'<text x="{kx-8}" y="{ky+6}" font-size="20" fill="#c0392b" font-weight="700">▽</text><text x="{kx+12}" y="{ky+4}" fill="#c0392b" font-size="11">key: flat defender</text>')
# legend
LX = OX + W + 25; ly = OY + 10
def leg(txt, svg):
    global ly; a(svg.format(x=LX, y=ly)); a(f'<text x="{LX+50}" y="{ly+4}" font-size="12">{txt}</text>'); ly += 30
a(f'<text x="{LX}" y="{ly-14}" font-weight="700">Legend (draft)</text>')
leg('route', '<line x1="{x}" y1="{y}" x2="{x}" y2="{y}" /><path d="M{x},{y} h38" stroke="#111" stroke-width="2.5" marker-end="url(#ar)"/>')
leg('coverage conversion', '<path d="M{x},{y} h38" stroke="#777" stroke-width="1.5" stroke-dasharray="5 4" marker-end="url(#arg)"/>')
leg('QB drop', '<path d="M{x},{y} h38" stroke="#111" stroke-dasharray="3 3" marker-end="url(#ar)"/>')
leg('pass protection', '<path d="M{x},{y} h30 M{x},{y} m30,-6 v12" stroke="#111" stroke-width="2"/>')
leg('read order', '<circle cx="{x}" cy="{y}" r="9" fill="#c0392b"/>')
leg('earliest throw', '<text x="{x}" y="{y}" fill="#2a6fdb" font-size="11">1.05 s</text>')
leg('read key (defender)', '<text x="{x}" y="{y}" font-size="18" fill="#c0392b">▽</text>')
leg('line to gain', '<path d="M{x},{y} h38" stroke="#e0b000" stroke-width="2" stroke-dasharray="8 5"/>')
a(f'<text x="{LX}" y="{ly+10}" font-size="11" fill="#555">Field to scale: 13 px a yard.</text>')
a(f'<text x="{LX}" y="{ly+26}" font-size="11" fill="#555">Labels X H Y Z R are a draft;</text>')
a(f'<text x="{LX}" y="{ly+40}" font-size="11" fill="#555">the data names slots, not letters.</text>')
a('</svg>')
open(r'D:/football/docs/design/proposals/167-play-visuals/smash-sample.svg', 'w', encoding='utf-8', newline='').write('\n'.join(out))
print('ok')
