# #167 step 2: every pass concept in data/plays drawn in the locked small-card look, from the data and the sim's route
# table (rulebook 13; the back's swing, bubble and screen, play-action and the boot). Spread, 10 personnel. Routes as
# written are solid; only drawn options are dashed (Q10). Long routes cropped at the card's edge with their arrowhead
# (Q14). Args: play id, out name.
import re, json, sys, math
PID = sys.argv[1] if len(sys.argv) > 1 else 'four_verticals'
OUT = sys.argv[2] if len(sys.argv) > 2 else PID.replace('_','-')
VAR = sys.argv[3] if len(sys.argv) > 3 else ''   # an option variant: bender, stop (four verticals)
lib = json.loads(re.sub(r'(?m)//.*$', '', open(r'E:/football/data/plays/library.json', encoding='utf-8').read()))
play = next(p for p in lib['pass'] if p['id'] == PID)
FIELD_TURF='#26302a'; FIELD_STRIPE='#29342d'; OOB='#1b1f1d'; LOS='#a0c3ff'; LTG='#ffd84a'
GOLD='#ffd60a'; CHIP='#ff4fd8'; RUN='#ff8a1f'; WHITE='#ffffff'; EDGE='#0b0f0d'; TILE='#0e1117'; TXT='#eef0f4'; DIM='#a3aab6'
S=11; DEEP=22; BACK=10.5; W=58*S; H=(DEEP+BACK)*S; OX=20; OY=70; BALL=35; RW=5
def P(x,y): return OX+W/2-y*S, OY+(DEEP-x)*S
o=[]; a=o.append; TOP=[]
a(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W+OX*2} {H+OY+16}" font-family="Segoe UI, Roboto, Arial">')
a('<defs><filter id="blur" x="-20%" y="-20%" width="140%" height="140%"><feGaussianBlur stdDeviation="2.2"/></filter></defs>')
def arrow(x1,y1,x2,y2,col,w):
    d=math.hypot(x2-x1,y2-y1) or 1; ux,uy=(x2-x1)/d,(y2-y1)/d; sx,sy=-uy,ux; A=9
    a(f'<polyline points="{x2-ux*A+sx*A*0.6},{y2-uy*A+sy*A*0.6} {x2},{y2} {x2-ux*A-sx*A*0.6},{y2-uy*A-sy*A*0.6}" fill="none" stroke="{col}" stroke-width="{w}" stroke-linejoin="round" stroke-linecap="round"/>')
def tee(x1,y1,x2,y2,col,w):
    d=math.hypot(x2-x1,y2-y1) or 1; ux,uy=(x2-x1)/d,(y2-y1)/d; sx,sy=-uy,ux
    a(f'<line x1="{x2+sx*6}" y1="{y2+sy*6}" x2="{x2-sx*6}" y2="{y2-sy*6}" stroke="{col}" stroke-width="{w}" stroke-linecap="round"/>')
def line(pts,col,w,end='arrow',glow=None,dash=None):
    # The locked look: a dark outline under every line, the soft glow under routes and run paths; the arrowhead's
    # outline redrawn over its own line (a hitch turns back over its stem). end: arrow, tee, none.
    if glow is None: glow = col in (GOLD,CHIP,RUN) and not dash
    d=' '.join(f'{x:.1f},{y:.1f}' for x,y in pts); (x1,y1),(x2,y2)=pts[-2],pts[-1]
    da=f' stroke-dasharray="{dash}"' if dash else ''
    if glow: a(f'<g opacity="0.28" filter="url(#blur)"><polyline points="{d}" fill="none" stroke="{col}" stroke-width="{w+5}"/></g>')
    a(f'<polyline points="{d}" fill="none" stroke="{EDGE}" stroke-width="{w+3}"{da} stroke-linejoin="miter" stroke-miterlimit="6" stroke-linecap="butt"/>')
    if end=='arrow': arrow(x1,y1,x2,y2,EDGE,w+3)
    if end=='tee': tee(x1,y1,x2,y2,EDGE,w+3.5)
    a(f'<polyline points="{d}" fill="none" stroke="{col}" stroke-width="{w}"{da} stroke-linejoin="miter" stroke-miterlimit="6" stroke-linecap="butt"/>')
    if end=='arrow': arrow(x1,y1,x2,y2,EDGE,w+3); arrow(x1,y1,x2,y2,col,w)
    if end=='tee': tee(x1,y1,x2,y2,col,w+0.5)
def ring(x,y,lab=None,shape='circle'):
    E=f'stroke="{EDGE}" stroke-width="1.6"'
    if shape=='square': TOP.append(f'<rect x="{x-6}" y="{y-6}" width="12" height="12" fill="{WHITE}" {E}/>')
    else: TOP.append(f'<circle cx="{x}" cy="{y}" r="6" fill="{WHITE}" {E}/>')
    if lab: T(x,y+19,lab)
def T(x,y,t,anc='middle'): TOP.append(f'<text x="{x}" y="{y}" fill="{WHITE}" font-size="10" font-weight="700" text-anchor="{anc}" stroke="{EDGE}" stroke-width="3" paint-order="stroke">{t}</text>')
def curve(p0,p1,p2,n=14):
    return [((1-t)**2*p0[0]+2*(1-t)*t*p1[0]+t*t*p2[0], (1-t)**2*p0[1]+2*(1-t)*t*p1[1]+t*t*p2[1]) for t in [k/n for k in range(n+1)]]
YMAX=26.67-3.3; XMAX=DEEP-0.7   # 3 m inside the sidelines (rulebook 13); the card's top edge (Q14: cropped with its arrowhead)
def clip(pts):
    # Field yards in, card pixels out: across held 3 m inside the sideline; a route past the card's top stops at the
    # edge, its arrowhead there.
    out=[(pts[0][0],max(-YMAX,min(YMAX,pts[0][1])))]
    for (x1,y1),(x2,y2) in zip(pts,pts[1:]):
        y2=max(-YMAX,min(YMAX,y2))
        if x2>XMAX:
            t=(XMAX-x1)/(x2-x1) if x2!=x1 else 0; out.append((XMAX, y1+(y2-y1)*t)); break
        out.append((x2,y2))
    return [P(x,y) for x,y in out]
TITLE={'bender':play['name']+' Bender','stop':play['name']+' Stop','bend':play['name']+' Bend'}.get(VAR, play['name'])
# --- card, title (name, formation, personnel; Q12), the dimmed real field
a(f'<rect x="{OX-12}" y="12" width="{W+24}" height="{H+OY-6}" rx="6" fill="{TILE}" stroke="#2a3140"/>')
a(f'<text x="{OX}" y="38" fill="{TXT}" font-size="17" font-weight="700">{TITLE}</text>')
a(f'<text x="{OX}" y="57" fill="{DIM}" font-size="11">Spread · 10 personnel</text>')
a(f'<svg x="{OX}" y="{OY}" width="{W}" height="{H}" viewBox="{OX} {OY} {W} {H}" overflow="hidden">')
LW='rgba(255,255,255,0.20)'; NUM='rgba(255,255,255,0.13)'
a(f'<rect x="{OX}" y="{OY}" width="{W}" height="{H}" fill="{OOB}"/>')
xl,_=P(0,26.67); xr,_=P(0,-26.67)
a(f'<rect x="{xl}" y="{OY}" width="{xr-xl}" height="{H}" fill="{FIELD_TURF}"/>')
for fy in range(0,101,5):
    if (fy//5)%2==0:
        _,y1=P(fy+5-BALL,0); _,y2=P(fy-BALL,0); a(f'<rect x="{xl}" y="{y1}" width="{xr-xl}" height="{y2-y1}" fill="{FIELD_STRIPE}"/>')
for X in (xl,xr): a(f'<line x1="{X}" y1="{OY}" x2="{X}" y2="{OY+H}" stroke="rgba(255,255,255,0.35)" stroke-width="3"/>')
for fy in range(int(BALL-BACK-1), int(BALL+DEEP+2)):
    x=fy-BALL; _,y=P(x,0)
    if fy%5==0: a(f'<line x1="{xl}" y1="{y}" x2="{xr}" y2="{y}" stroke="{LW}" stroke-width="1.6"/>')
    else:
        for hy in (3.08,-3.08):
            hx,_=P(x,hy); a(f'<line x1="{hx-4}" y1="{y}" x2="{hx+4}" y2="{y}" stroke="{LW}" stroke-width="1.2"/>')
        a(f'<line x1="{xl}" y1="{y}" x2="{xl+7}" y2="{y}" stroke="{LW}" stroke-width="1.2"/>'); a(f'<line x1="{xr-7}" y1="{y}" x2="{xr}" y2="{y}" stroke="{LW}" stroke-width="1.2"/>')
    if fy%10==0 and 10<=fy<=90:
        lab = fy if fy<=50 else 100-fy
        for side in (1,-1):
            nx,ny=P(x, side*(26.67-12)); rot=-90 if side>0 else 90
            a(f'<text x="{nx}" y="{ny}" fill="{NUM}" font-size="{int(S*2)}" font-weight="700" font-family="Arial Narrow, Arial" text-anchor="middle" dominant-baseline="middle" letter-spacing="{S*0.9}" transform="rotate({rot} {nx} {ny})">{lab}</text>')
_,y=P(0,0); a(f'<line x1="{xl}" y1="{y}" x2="{xr}" y2="{y}" stroke="{LOS}" stroke-width="2.2" opacity="0.25"/>')
_,y=P(10,0); a(f'<line x1="{xl}" y1="{y}" x2="{xr}" y2="{y}" stroke="{LTG}" stroke-width="2" opacity="0.25"/>')
# --- routes (rulebook 13): yards from his spot, downfield first; across + toward his own sideline
R={'go':[(40,0)],'seam':[(40,0)]   # straight up (four-verts research 2026-12-04; the sim drifts it 1.5 inside)
   ,'_':[],'slant':[(3,0),(7.5,-4.5),(11,-16),(12,-30)],'out':[(10,0),(10,8),(10,25)],
   'dig':[(12,0),(12,-14),(12,-30)],'post':[(12,0),(32,-12)],'corner':[(12,0),(19,8)],'curl':[(12,0),(10,-1.5)],
   'hitch':[(6,0),(5,0)],'flat':[(1,4),(3,12),(4,25)],'drag':[(3,-1),(6,-20),(6,-35)],'shallow':[(2,-1),(5,-20),(5,-35)],
   'deep_dig':[(15,0),(15,-14),(15,-30)],'stick_nod':[(5,0),(6,1),(40,0)],'bubble':[(-0.7,2),(-0.5,5),(4,6.5)]}
# Drawn length (a card rule candidate): crossing and flat routes stop where they're usually caught, just past the far
# hash, not at the sim's endpoint (it keeps running them until the throw); the route's shape is unchanged.
R.update({'slant':[(3,0),(7.5,-4.5),(11,-12)],'out':[(10,0),(10,7)],'dig':[(12,0),(12,-16)],'flat':[(1,4),(3,10)],
          'drag':[(3,-1),(6,-18)],'shallow':[(2,-1),(5,-18)],'deep_dig':[(15,0),(15,-20)]})
if PID=='dagger': R['drag']=[(3,-1),(5.4,-16)]   # the sim's drag (release to 3, climbing to 6 by 20 across, then flat), drawn short (Rob 2026-12-04): stops 2 yd before SLOT1's seam
if PID=='slant_flat': R['slant']=[(3,0),(6.5,-6)]   # research 2026-12-04: a 3-yd stem, a sharp break 30 deg off the line (Rob 2026-12-04), caught at 6-7
if PID=='slant_flat': R['flat']=[(1,4),(2.5,8.5)]   # the flat stops short of the slant's stem (Rob 2026-12-04: no overlap)
if PID=='outs': R['out']=[(7,0),(7,7)]                       # Outs: 7-yard outs (#34 step 2b)
SPOT={'outside':(-0.5,19),'slot':(-1,9),'slot_away':(-1,-9),'outside_away':(-0.5,-19)}
LAB={'outside':'WR1','slot':'SLOT1','slot_away':'SLOT2','outside_away':'WR2'}   # 10 personnel, by depth-chart rank (Q2, Q11)
BLKS=[]; ROUTES=[]; DASH=[]; RUNS=[]; CHIPS=[]
for slot,(sx,sy) in SPOT.items():
    side=1 if sy>0 else -1; r=play['assignments'][slot]['route']
    if r=='stalk': BLKS.append((clip([(sx,sy),(sx+4.5,sy-side*0.8)]),'tee',2.6)); continue
    if r=='option':   # the Y's option (rulebook 13): a 6-yard stem, then out or in away from his man's leverage, or sit vs zone
        ROUTES.append(clip([(sx,sy),(sx+6,sy)]))                               # the stem, and his sit
        DASH.append(clip([(sx,sy),(sx+5,sy),(sx+6,sy+side*3),(sx+6,sy+side*7)]))  # out
        DASH.append(clip([(sx,sy),(sx+5,sy),(sx+6,sy-side*3),(sx+6,sy-side*7)]))  # in
        continue
    if PID=='dagger' and r=='seam':   # the dig crosses the seam at 15: the seam is drawn first, behind the dig (Rob 2026-12-04)
        ROUTES.insert(0,clip([(sx,sy)]+[(sx+dx,sy+side*ay) for dx,ay in R[r]]))
    else: ROUTES.append(clip([(sx,sy)]+[(sx+dx,sy+side*ay) for dx,ay in R[r]]))
    if VAR=='bend' and r=='seam' and slot=='slot':   # research 2026-12-04 (Coiner; FirstDown PlayBook): vs two-high (middle open) the seam bends to a skinny post inside the near safety at 10-12; vs one-high it stays on the seam
        DASH.append(clip([(sx+10.5,sy),(sx+19,sy-side*3.6)]))
    if VAR=='bender' and r=='seam' and slot=='slot':   # one slot only (Rob 2026-12-04: two benders would run into each other)   # research 2026-12-04: vs two-high bend about 30 deg inside at 12, between the safeties at 18-20; vs one-high stay on the seam
        DASH.append(clip([(sx+12,sy-side*0.45),(sx+19.5,sy-side*4.8)]))
    if VAR=='stop' and r=='go':   # research 2026-12-04: the fade-stop, vs a bailing or off corner: stop at about 15, back 1-2 yd down the stem
        DASH.append(clip([(sx+13,sy),(sx+15.2,sy-side*0.9),(sx+13.6,sy-side*1.5)]))
# --- the line: pass set, or the screen's release; the QB's drop, the boot, the fake; the back
OL=[3.06,1.53,0,-1.53,-3.06]; LX=-0.66; BX,BY=-5,-1.5; QX=-5
br=play['assignments']['back']['route']
if PID=='four_verticals': br='option5'   # Rob 2026-12-04, per research: the Air Raid back's option at 5 over the ball
if PID=='dagger': br='checkswing'   # research 2026-12-04: the back protects; the swing only as a check-release
if PID=='slant_flat': br='checkrel'   # research 2026-12-04: blitz check, then up the A gap to settle at 5 over the ball, facing the QB
pa=play.get('play_action'); drop=play.get('drop','rhythm')
SET={'quick':-6,'rhythm':-7.5,'deep':-9.8}[drop]
for yy in OL:
    if br=='screen' and yy<=0:   # the screen side's guard, centre and tackle let their men go and lead it (0.9 s)
        BLKS.append((clip([(LX,yy),(-1.2,yy-1.0),(1.5,yy-3.8)]),'tee',2.6))
    else: BLKS.append(([P(LX,yy),P(LX-1.2,yy)],'tee',1.5))   # pass set
if pa and pa.get('boot'):   # the fake is outside zone toward the tight end, then he rolls the other way, 6 deep, 5 across
    QPATH=[P(x,y) for x,y in curve((QX,0),(-6.4,-1.0),(-6,-5))]
    RUNS.append([P(x,y) for x,y in curve((BX,BY),(-4.2,1.5),(-2.2,3.0))])           # the back's fake (run path, orange)
    ROUTES.append(clip(curve((-2.2,3.0),(-1.0,4.5),(1,9))+[(2.5,12)]))            # then the flat on the fake side
elif pa:   # play-action: the QB rides the back on an inside-zone fake away from the tight end, then drops
    QPATH=[P(QX,0),P(SET,0)]
    RUNS.append([P(x,y) for x,y in curve((BX,BY),(-4.4,-0.6),(-2.4,-1.5))])         # the fake toward the hole
    ROUTES.append(clip(curve((-2.4,-1.5),(-1.0,-2.5),(0.5,-6))+[(2.5,-11)]))   # then the flat
else: QPATH=[P(QX,0),P(SET,0)]
if br=='swing':   # out and around from beside the QB to 2 yd behind the line, 12 wide, and settles
    ROUTES.append(clip([(BX+3*t*t-0.9*math.sin(t*math.pi), BY-10.5*t) for t in [k/16 for k in range(17)]]))
elif br=='screen':   # slips out at once to 2 yd behind the line outside his tackle, and settles
    ROUTES.append(clip(curve((BX,BY),(-4.6,-3.8),(-2.2,-4.6))))
elif br=='option5':   # check-release through the B gap to 5 over the ball: sit vs zone (solid), out or in vs man (dashed)
    ROUTES.append(clip([(BX,BY),(-2.6,-2.3),(-0.2,-2.3),(5,-0.4)]))
    DASH.append(clip([(3.8,-0.9),(5.2,-2.4),(5.4,-5.5)])); DASH.append(clip([(3.8,-0.9),(5.4,1.4),(5.6,4.5)]))
elif br=='checkswing':   # check-release: the blitz check (white block T), then the swing to his side (magenta)
    CHIPS.append((clip([(BX,BY),(-3.0,-2.4)]),'tee'))
    CHIPS.append((clip(curve((-3.4,-3.3),(-4.3,-5.1),(-3.5,-6.8))),'arrow'))   # settles 2-3 behind the line, short of SLOT2
elif br=='checkrel':
    # Check-release (Rob 2026-12-04): the check a white block T, then the release in magenta as a route,
    # turning back to face the QB at 5 (a hitch's turn).
    CHIPS.append((clip([(BX,BY),(-3.2,-1.5)]),'tee'))   # the check ends clear of the line, so the gap before the release shows
    CHIPS.append((clip([(-3.0,-1.3),(-1.8,-0.8),(6.4,-0.8),(5.1,0.6)]),'arrow'))
elif br=='stalk': BLKS.append((clip([(BX,BY),(-3.2,-4.2)]),'tee',2.6))
elif not pa:      # the back's depths count from the line; across toward his side
    ROUTES.append(clip([(BX,BY)]+[(dx,BY-ay) for dx,ay in R[br]]))
# --- draw: blocks, the fake, routes, options, the QB's path, then players and labels over everything
for pts,end,w in BLKS: line(pts,WHITE,w,end=end)
for r in RUNS: line(r,RUN,3.8,end='none')
for d in DASH: line(d,GOLD,2.6,dash='7 5')
for r in ROUTES:
    if isinstance(r,tuple): line(r[0],GOLD,RW,end=r[1])
    else: line(r,GOLD,RW)
CHIPSTYLE = sys.argv[4] if len(sys.argv) > 4 else 'white'   # white (Rob 2026-12-04, option B): the check a white block T, the release magenta; gap: all magenta with a space
for c,end in CHIPS:
    if end=='tee' and CHIPSTYLE=='white': line(c,WHITE,2.6,end='tee'); continue
    if end=='arrow' and CHIPSTYLE=='gap':   # the release starts 14 px past the T, so the two don't run together
        (x1,y1),(x2,y2)=c[0],c[1]; d=math.hypot(x2-x1,y2-y1) or 1; c=[(x1+(x2-x1)*14/d,y1+(y2-y1)*14/d)]+c[1:]
    line(c,CHIP,RW,end=end)
line(QPATH,WHITE,1.5,dash='1 4')
for slot,(sx,sy) in SPOT.items(): ring(*P(sx,sy),LAB[slot])
for i,yy in enumerate(OL): ring(*P(LX,yy),shape='square' if yy==0 else 'circle')
qx,qy=P(QX,0); rx,ry=P(BX,BY); ring(qx,qy); ring(rx,ry); T(qx-15,qy+19,'QB'); T(rx+3,ry+19,'RB')
for t in TOP: a(t)
a('</svg></svg>')
open(rf'E:/football/docs/design/proposals/167-play-visuals/{OUT}.svg','w',encoding='utf-8',newline='').write('\n'.join(o))
print('ok', PID)
