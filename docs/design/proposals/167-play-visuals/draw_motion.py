# #167: Smash drawn in the 3D game's call-card style (FootballPlayCall / FootballCallBook colours), from data/plays.
import re, json, sys
TURF_ARG = sys.argv[1] if len(sys.argv) > 1 else None
OUT = sys.argv[2] if len(sys.argv) > 2 else 'smash-card'
MSTYLE = sys.argv[3] if len(sys.argv) > 3 else 'zigzag'   # motion style: zigzag, wavy, dotted
LOOK = sys.argv[4] if len(sys.argv) > 4 else 'now'   # contrast treatment: now, bright, outline, glow
lib = json.loads(re.sub(r'(?m)//.*$', '', open(r'D:/football/data/plays/library.json', encoding='utf-8').read()))
play = next(p for p in lib['pass'] if p['id'] == 'smash')
# sRGB of the game's FLinearColor values (approx.)
TURF=TURF_ARG or '#3e4441'; FIELD_TURF='#26302a'; FIELD_STRIPE='#29342d'; FIRST='#ff9a2e'; CHIP='#5fe3e0'; YDL='rgba(255,255,255,0.28)'; LOS='#a0c3ff'; GOLD='#ffef89'; BLOCK='#eef1fa'; OFF='#f6f8ff'
RUN='#ffb47c'; DEF='#ff4f45'; TIME='#e6f6ff'; TILE='#0e1117'; TXT='#eef0f4'; DIM='#a3aab6'; LTG='#ffd84a'
RW=3; HALO=None; GLOW=False
if LOOK in ('bright','outline','glow','both'):
    GOLD='#ffd60a'; CHIP='#00e5ff'; RUN='#ff8a1f'; BLOCK='#ffffff'; OFF='#ffffff'; RW=5
if LOOK=='outline': HALO='#0b0f0d'
if LOOK=='glow': GLOW=True
S=11; DEEP=22; BACK=8; W=58*S; H=(DEEP+BACK)*S; OX=20; OY=70
def P(x,y): return OX+W/2-y*S, OY+(DEEP-x)*S
ROUTES={'hitch':[(6,0),(5,0)],'corner':[(12,0),(19,8)]}   # corner to the front pylon, caught about 14-20 (Q10, research 2026-12-04)
ALT={}          # the drawn option: sit down a yard outside vs a deep corner (Cover 3, high quarters)
spots={'outside':(-0.5,19),'slot':(-1,9),'slot_away':(-1,-9),'outside_away':(-0.5,-19)}
LET={'outside':'X','slot':'H','slot_away':'Y','outside_away':'Z'}
o=[]; a=o.append; LABELS=[]   # player labels, drawn last so routes never hide them
a(f'<svg xmlns="http://www.w3.org/2000/svg" data-look="{LOOK}" viewBox="0 0 {W+OX*2} {H+OY+16}" font-family="Segoe UI, Roboto, Arial">')
a('<defs><filter id="blur" x="-20%" y="-20%" width="140%" height="140%"><feGaussianBlur stdDeviation="2.2"/></filter></defs>')
def arrow(x1,y1,x2,y2,col,w):
    # The open chevron head with rounded ends (Rob 2026-12-04: keep the rounder arrows).
    import math
    d=math.hypot(x2-x1,y2-y1); ux,uy=(x2-x1)/d,(y2-y1)/d; sx,sy=-uy,ux; A=9
    a(f'<polyline points="{x2-ux*A+sx*A*0.6},{y2-uy*A+sy*A*0.6} {x2},{y2} {x2-ux*A-sx*A*0.6},{y2-uy*A-sy*A*0.6}" fill="none" stroke="{col}" stroke-width="{w}" stroke-linejoin="round" stroke-linecap="round"/>')
def line(pts,col,w,dash=None,arr=True,tee=False,_inner=False):
    d=' '.join(f'{x:.1f},{y:.1f}' for x,y in pts)
    da=f' stroke-dasharray="{dash}"' if dash else ''
    if not _inner and col in (GOLD,CHIP,RUN):
        if GLOW or LOOK=='both':
            a('<g opacity="0.28" filter="url(#blur)">'); line(pts,col,w+5,arr=arr,tee=tee,_inner=True); a('</g>')
        if HALO or LOOK=='both':
            line(pts,'#0b0f0d',w+3,dash=dash,arr=arr,tee=tee,_inner=True)
    a(f'<polyline points="{d}" fill="none" stroke="{col}" stroke-width="{w}"{da} stroke-linejoin="miter" stroke-miterlimit="6" stroke-linecap="butt"/>')
    (x1,y1),(x2,y2)=pts[-2],pts[-1]
    if arr and not _inner and (HALO or LOOK=='both') and col in (GOLD,CHIP,RUN):
        arrow(x1,y1,x2,y2,'#0b0f0d',w+3)   # the head's outline over its own line (a hitch turns back over its stem)
    if arr: arrow(x1,y1,x2,y2,col,w)
    if tee:
        import math; d_=math.hypot(x2-x1,y2-y1); ux,uy=(x2-x1)/d_,(y2-y1)/d_; sx,sy=-uy,ux
        a(f'<line x1="{x2+sx*6}" y1="{y2+sy*6}" x2="{x2-sx*6}" y2="{y2-sy*6}" stroke="{col}" stroke-width="{w+0.5}" stroke-linecap="round"/>')
def ring(x,y,col,lab=None,sq=False,shape=None):
    # Players are filled shapes drawn last, over the routes (Rob 2026-12-04): a circle for receivers, backs and the
    # line, the centre a square, a tight end a diamond. A thin dark edge keeps them apart from the routes under them.
    shape = shape or ('square' if sq else 'circle')
    E='stroke="#0b0f0d" stroke-width="1.6"'
    if shape=='square': LABELS.append(f'<rect x="{x-6}" y="{y-6}" width="12" height="12" fill="{col}" {E}/>')
    elif shape=='diamond': LABELS.append(f'<polygon points="{x},{y-7.5} {x+7.5},{y} {x},{y+7.5} {x-7.5},{y}" fill="{col}" {E}/>')
    else: LABELS.append(f'<circle cx="{x}" cy="{y}" r="6" fill="{col}" {E}/>')
    if lab: LABELS.append(f'<text x="{x}" y="{y+19}" fill="{col}" font-size="10" font-weight="700" text-anchor="middle" stroke="#0b0f0d" stroke-width="3" paint-order="stroke">{lab}</text>')
# card
a(f'<rect x="{OX-12}" y="12" width="{W+24}" height="{H+OY}" rx="6" fill="{TILE}" stroke="#2a3140"/>')
a(f'<text x="{OX}" y="36" fill="{TXT}" font-size="17" font-weight="700">Jet Flood <tspan fill="{DIM}" font-size="12" font-weight="400">motion: {MSTYLE}</tspan></text>')
a(f'<text x="{OX}" y="55" fill="{DIM}" font-size="11">WR2 in jet motion in front of the QB, snapped as he passes, to the flat; Slot1 out at 12 under the WR1 go; TE1 deep dig behind; the RB stays in</text>')
a(f'<svg x="{OX}" y="{OY}" width="{W}" height="{H}" viewBox="{OX} {OY} {W} {H}" overflow="hidden">')
# --- A real field, dimmed (Rob 2026-12-04): sidelines, 5-yard lines, hash and sideline ticks every yard, numbers
# every 10 yards facing their sideline with the direction arrows, faint mowing stripes. The ball is on the own 35.
BALL=35                      # line of scrimmage: own 35 (field yard = BALL + x)
FLD=FIELD_TURF; STRIPE=FIELD_STRIPE; OOB='#1b1f1d'; LW='rgba(255,255,255,0.20)'; NUM='rgba(255,255,255,0.13)'
a(f'<rect x="{OX}" y="{OY}" width="{W}" height="{H}" fill="{OOB}"/>')
xl,_=P(0,26.67); xr,_=P(0,-26.67)
a(f'<rect x="{xl}" y="{OY}" width="{xr-xl}" height="{H}" fill="{FLD}"/>')
for fy in range(0,101,5):           # 5-yard mowing stripes
    if (fy//5)%2==0:
        _,y1=P(fy+5-BALL,0); _,y2=P(fy-BALL,0)
        a(f'<rect x="{xl}" y="{y1}" width="{xr-xl}" height="{y2-y1}" fill="{STRIPE}"/>')
a(f'<line x1="{xl}" y1="{OY}" x2="{xl}" y2="{OY+H}" stroke="rgba(255,255,255,0.35)" stroke-width="3"/>')
a(f'<line x1="{xr}" y1="{OY}" x2="{xr}" y2="{OY+H}" stroke="rgba(255,255,255,0.35)" stroke-width="3"/>')
for fy in range(BALL-BACK-1, BALL+DEEP+2):
    x=fy-BALL; _,y=P(x,0)
    if fy%5==0:
        a(f'<line x1="{xl}" y1="{y}" x2="{xr}" y2="{y}" stroke="{LW}" stroke-width="1.6"/>')
    else:
        for hy in (3.08,-3.08):    # hash marks (placeholder pro width)
            hx,_=P(x,hy); a(f'<line x1="{hx-4}" y1="{y}" x2="{hx+4}" y2="{y}" stroke="{LW}" stroke-width="1.2"/>')
        a(f'<line x1="{xl}" y1="{y}" x2="{xl+7}" y2="{y}" stroke="{LW}" stroke-width="1.2"/>')
        a(f'<line x1="{xr-7}" y1="{y}" x2="{xr}" y2="{y}" stroke="{LW}" stroke-width="1.2"/>')
    if fy%10==0 and 10<=fy<=90:
        lab = fy if fy<=50 else 100-fy
        for side in (1,-1):         # numbers about 12 yards in, tops toward their sideline
            nx,ny=P(x, side*(26.67-12))
            rot = -90 if side>0 else 90
            a(f'<text x="{nx}" y="{ny}" fill="{NUM}" font-size="{int(S*2)}" font-weight="700" font-family="Arial Narrow, Arial" text-anchor="middle" dominant-baseline="middle" letter-spacing="{S*0.9}" transform="rotate({rot} {nx} {ny})">{lab}</text>')
            if lab!=50:              # the arrow beside the number points to the nearer goal
                gx,gy=P(x + (-1.6 if fy<50 else 1.6), side*(26.67-12-1.6*side*0))
                ax,ay=P(x + (-1.6 if fy<50 else 1.6), side*(26.67-12)+side*1.9)
                d=-1 if fy<50 else 1   # down the screen = toward own goal
                a(f'<polygon points="{ax-4},{ay} {ax+4},{ay} {ax},{ay+d*-6}" fill="{NUM}"/>')
_,y=P(0,0); a(f'<line x1="{xl}" y1="{y}" x2="{xr}" y2="{y}" stroke="{LOS}" stroke-width="2.2" opacity="0.25"/>')   # faded like the line to gain
_,y=P(10,0); a(f'<line x1="{xl}" y1="{y}" x2="{xr}" y2="{y}" stroke="{LTG}" stroke-width="2" opacity="0.25"/>')

import math
OLY=[3.06,1.53,0,-1.53,-3.06]   # the sim's line spacing (1.4 m; splits checked 2026-12-04)
for i,yy in enumerate(OLY):
    x,y=P(-0.66,yy); ring(x,y,OFF,sq=(i==2))
    line([P(-0.66,yy),P(-1.86,yy)],BLOCK,1.5,arr=False,tee=True)
qx,qy=P(-5,0); ring(qx,qy,OFF); LABELS.append(f'<text x="{qx-15}" y="{qy+19}" fill="{OFF}" font-size="10" font-weight="700" text-anchor="middle" stroke="#0b0f0d" stroke-width="3" paint-order="stroke">QB</text>')
line([P(-5,0),P(-6.6,0)],OFF,1.5,dash='1 4')
def route(start, pts, lab, side):
    p=[P(*start)]+[P(start[0]+dx, start[1]+side*ay) for dx,ay in pts]
    line(p,GOLD,RW); x,y=p[0]; ring(x,y,OFF,lab,shape='diamond' if lab.startswith('TE') else None)
route((-0.5,19), [(40,0)], 'WR1', 1)                    # go: clears the corner
route((-1,9), [(12,0),(12,9)], 'SLOT1', 1)                # out at 12 (the flood's middle level)
route((-1,-9), [(15,0),(15,-11)], 'TE1', -1)            # deep dig behind at 15 (inside is toward +y for the right side)
# the back stays in: a pass set to the right
rx,ry=P(-5,-1.5); ring(rx,ry,OFF); LABELS.append(f'<text x="{rx+3}" y="{ry+19}" fill="{OFF}" font-size="10" font-weight="700" text-anchor="middle" stroke="#0b0f0d" stroke-width="3" paint-order="stroke">RB</text>')
line([P(-5,-1.5),P(-3.6,-3.2)],BLOCK,1.5,arr=False,tee=True)
# Z: jet motion (before the snap), then the flat (after it)
mpath=[P(-0.5,-19),P(-2.8,-14),P(-2.8,-1.0)]
def along(pts, step=2.0):
    segs=[(pts[i],pts[i+1]) for i in range(len(pts)-1)]; out=[]; acc=0
    for (x1,y1),(x2,y2) in segs:
        L=math.hypot(x2-x1,y2-y1); n=max(1,int(L/step))
        for k in range(n):
            t=k/n; out.append((x1+(x2-x1)*t, y1+(y2-y1)*t, -(y2-y1)/L, (x2-x1)/L, acc+L*t))
        acc+=L
    x2,y2=pts[-1]; out.append((x2,y2,0,0,acc)); return out
def motion_pts():
    pts=[]
    for x,y,nx,ny,dist in along(mpath):
        if MSTYLE=='wavy': off=4.5*math.sin(dist/5.0)
        elif MSTYLE=='zigzag': ph=(dist/12.0)%1; off=4.5*(4*abs(ph-0.5)-1)
        else: off=0
        if dist<6 or dist>along(mpath)[-1][4]-6: off=0
        pts.append((x+nx*off, y+ny*off))
    return pts
mp=motion_pts()
d=' '.join(f'{x:.1f},{y:.1f}' for x,y in mp)
dash=' stroke-dasharray="1 6" stroke-linecap="round"' if MSTYLE=='dotted' else ' stroke-linejoin="miter" stroke-linecap="butt"'
a(f'<polyline points="{d}" fill="none" stroke="#0b0f0d" stroke-width="5"{dash if MSTYLE=="dotted" else ""}/>')
a(f'<polyline points="{d}" fill="none" stroke="{OFF}" stroke-width="2.4"{dash}/>')
sx,sy=mpath[-1]; a(f'<circle cx="{sx}" cy="{sy}" r="4" fill="{OFF}" stroke="#0b0f0d" stroke-width="1.5"/>')
a(f'<text x="{sx-14}" y="{sy+16}" fill="{OFF}" font-size="9">snap</text>')
flat=[P(-2.8,-1.0),P(-2.7,6),P(-2.3,11.5),P(0.2,16.5),P(2.0,22)]
line(flat,GOLD,RW)
zx,zy=P(-0.5,-19); ring(zx,zy,OFF,'WR2')
for L in LABELS: a(L)
a('</svg>')
a('</svg>')
open(rf'D:/football/docs/design/proposals/167-play-visuals/{OUT}.svg','w',encoding='utf-8',newline='').write('\n'.join(o))
print('ok')
