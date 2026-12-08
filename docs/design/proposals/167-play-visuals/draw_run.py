# #167 Q16: run sample cards (Inside Zone, Power) in the locked small-card look, from data/plays and the sim's run
# blocking (rulebook 16: inside zone scheme, gap runs with pullers). Spread, 10 personnel (the runs were built for one
# back and no tight end). Args: play id (inside_zone_left / power_left), out name.
import re, json, sys, math
QBL = sys.argv[4] if len(sys.argv) > 4 else 'below'   # the QB's label: below (Rob 2026-12-04), above, inside; all = every position in a disc
VAR = sys.argv[5] if len(sys.argv) > 5 else ''   # outside zone: reads = his bounce and cutback dashed (a sample; for #169's full view)
PID = sys.argv[1] if len(sys.argv) > 1 else 'inside_zone_left'
OUT = sys.argv[2] if len(sys.argv) > 2 else 'run-card'
S = float(sys.argv[3]) if len(sys.argv) > 3 else 11   # pixels a yard: 11 = the pass cards' scale; larger zooms on the line
lib = json.loads(re.sub(r'(?m)//.*$', '', open(r'E:/football/data/plays/library.json', encoding='utf-8').read()))
play = next(p for p in lib['run'] if p['id'] == PID)
FIELD_TURF='#26302a'; FIELD_STRIPE='#29342d'; OOB='#1b1f1d'; LOS='#a0c3ff'; LTG='#ffd84a'
RUN='#ff8a1f'; WHITE='#ffffff'; EDGE='#0b0f0d'; TILE='#0e1117'; TXT='#eef0f4'; DIM='#a3aab6'
DEEP,BACK=(16,8) if S<=11 else (8,6.8); W=58*11; H=(DEEP+BACK)*S; OX=20; OY=70; BALL=35
def P(x,y): return OX+W/2-y*S, OY+(DEEP-x)*S
def onc(y): return abs(y)*S < W/2-14   # on the card across; off it, an edge mark (Q14)
o=[]; a=o.append; TOP=[]
a(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W+OX*2} {H+OY+16}" font-family="Segoe UI, Roboto, Arial">')
a('<defs><filter id="blur" x="-20%" y="-20%" width="140%" height="140%"><feGaussianBlur stdDeviation="2.2"/></filter></defs>')
def arrow(x1,y1,x2,y2,col,w):
    d=math.hypot(x2-x1,y2-y1); ux,uy=(x2-x1)/d,(y2-y1)/d; sx,sy=-uy,ux; A=9
    a(f'<polyline points="{x2-ux*A+sx*A*0.6},{y2-uy*A+sy*A*0.6} {x2},{y2} {x2-ux*A-sx*A*0.6},{y2-uy*A-sy*A*0.6}" fill="none" stroke="{col}" stroke-width="{w}" stroke-linejoin="round" stroke-linecap="round"/>')
def tee(x1,y1,x2,y2,col,w):
    d=math.hypot(x2-x1,y2-y1); ux,uy=(x2-x1)/d,(y2-y1)/d; sx,sy=-uy,ux
    a(f'<line x1="{x2+sx*6}" y1="{y2+sy*6}" x2="{x2-sx*6}" y2="{y2-sy*6}" stroke="{col}" stroke-width="{w}" stroke-linecap="round"/>')
def line(pts,col,w,end='arrow',glow=False,dash=None):
    # Every line gets the dark outline; the run path also the soft glow (the locked look). end: arrow, tee, none.
    d=' '.join(f'{x:.1f},{y:.1f}' for x,y in pts); (x1,y1),(x2,y2)=pts[-2],pts[-1]
    if glow:
        a(f'<g opacity="0.28" filter="url(#blur)"><polyline points="{d}" fill="none" stroke="{col}" stroke-width="{w+5}"/></g>')
    for c,ww in ((EDGE,w+3),(col,w)):
        da=f' stroke-dasharray="{dash}"' if dash else ''
        a(f'<polyline points="{d}" fill="none" stroke="{c}" stroke-width="{ww}"{da} stroke-linejoin="round" stroke-linecap="butt"/>')
        if end=='arrow': arrow(x1,y1,x2,y2,c,ww)
        if end=='tee': tee(x1,y1,x2,y2,c,ww+0.5)
def curve(p0,p1,p2,n=14):   # quadratic curve in yards, for pulls and the back's path
    return [P((1-t)**2*p0[0]+2*(1-t)*t*p1[0]+t*t*p2[0], (1-t)**2*p0[1]+2*(1-t)*t*p1[1]+t*t*p2[1]) for t in [k/n for k in range(n+1)]]
def ring(x,y,lab=None,shape='circle'):
    E=f'stroke="{EDGE}" stroke-width="1.6"'
    if QBL=='all' and lab:   # every position inside its disc (a look sample, Rob 2026-12-04)
        r=8.5 if len(lab)<=2 else 11; fs=8 if len(lab)<=3 else 6.4
        if shape=='square': TOP.append(f'<rect x="{x-r}" y="{y-r}" width="{2*r}" height="{2*r}" fill="{WHITE}" {E}/>')
        else: TOP.append(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{WHITE}" {E}/>')
        TOP.append(f'<text x="{x}" y="{y+fs*0.36}" fill="{EDGE}" font-size="{fs}" font-weight="800" text-anchor="middle">{lab}</text>'); return
    if shape=='square': TOP.append(f'<rect x="{x-6}" y="{y-6}" width="12" height="12" fill="{WHITE}" {E}/>')
    else: TOP.append(f'<circle cx="{x}" cy="{y}" r="6" fill="{WHITE}" {E}/>')
    if lab: TOP.append(f'<text x="{x}" y="{y+19}" fill="{WHITE}" font-size="10" font-weight="700" text-anchor="middle" stroke="{EDGE}" stroke-width="3" paint-order="stroke">{lab}</text>')
# card and title: name, formation, personnel (Q12)
TITLE={'counter':'Same side counter'}.get(play['scheme'], play['name'].replace(' left','').replace(' right',''))   # Rob 2026-12-04: the sim's counter is a same-side counter
a(f'<rect x="{OX-12}" y="12" width="{W+24}" height="{H+OY-6}" rx="6" fill="{TILE}" stroke="#2a3140"/>')
a(f'<text x="{OX}" y="38" fill="{TXT}" font-size="17" font-weight="700">{TITLE}</text>')
a(f'<text x="{OX}" y="57" fill="{DIM}" font-size="11">Spread · 10 personnel</text>')
a(f'<svg x="{OX}" y="{OY}" width="{W}" height="{H}" viewBox="{OX} {OY} {W} {H}" overflow="hidden">')
# the dimmed real field (locked look; hashes at the pro width, Rob 2026-12-04)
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
PULL=None; PULLS=[]; READS=[]; BY=-1.5   # the back's spot across: away from the hole (rulebook 16, Alignment); counter on the play side
# the line: + = left (the play side of a "left" call). LT, LG, C, RG, RT.
LT,LG,C,RG,RT=3.06,1.53,0,-1.53,-3.06; LX=-0.66;   # the sim's line: 0, 1.4, 2.8 m apart (passplay.cpp)
BW=2.6
BLKS=[]
def blk(*pts,end='tee'): BLKS.append(([P(*q) for q in pts],end))   # drawn after the back's path, over it
if play['scheme']=='inside_zone':
    blk((LX,LT),(0.9,LT+0.8))                     # play-side tackle zones the end
    blk((LX,LG),(0.7,LG-0.6))                     # play-side guard and centre double the play-side tackle...
    blk((LX,C),(0.5,0.6),(4.2,1.0))               # ...the centre climbs to the Mike
    blk((LX,RG),(0.7,RG+0.6))                     # backside guard zones the other tackle
    blk((LX,RT),(-0.1,RT+1.0))                    # backside tackle cuts off (the end is left unblocked)
    back=[P(-5,-1.5),P(-4.5,-0.2)]+curve((-4.5,-0.2),(-3.2,1.8),(-2.5,1.95))[1:]+[P(-1.55,1.95)]   # the play-side guard's outside hip (the data's 1.5 is on the guard)
    mesh=(-4.5,-0.2)
elif play['scheme']=='power':
    blk((LX,LT),(0.8,LT))                         # play-side tackle base
    blk((LX,LG),(0.7,LG-0.8))                     # play-side guard down
    blk((LX,C),(0.6,C-0.8))                       # centre blocks back
    blk((LX,RT),(-1.0,RT-0.8))                    # backside tackle hinges
    pull=[P(LX,RG)]+curve((-1.75,RG+0.4),(-1.9,1.4),(-0.8,2.0))+curve((-0.8,2.0),(0.6,2.05),(3.8,1.7))[1:]
    PULL=pull                 # backside guard pulls and wraps up through the hole to the backer
    back=[P(-5,-1.5),P(-4.5,-0.2)]+curve((-4.5,-0.2),(-3.5,2.3),(-2.7,2.5))[1:]+[P(-1.6,2.5)]
    mesh=(-4.5,-0.2)
elif play['scheme']=='outside_zone':
    # every lineman reach-steps to the play side and blocks the man there; the centre climbs to the backer
    blk((LX,LT),(0.6,LT+1.0)); blk((LX,LG),(0.6,LG+0.9)); blk((LX,RG),(0.6,RG+0.9)); blk((LX,RT),(0.5,RT+1.0))
    blk((LX,C),(0.5,0.7),(4.0,1.9))
    back=[P(-5,-1.5),P(-4.5,-0.2)]+curve((-4.5,-0.2),(-3.4,3.6),(-2.4,4.0))[1:]+[P(-1.55,4.0)]   # the tackle's outside hip
    if True:   # the stretch (Rob 2026-12-04: flatter): a flat track aimed at the tackle's outside hip, still heading for the sideline
        back=[P(-5,-1.5),P(-4.6,-0.3)]+curve((-4.6,-0.3),(-4.1,2.6),(-2.6,4.3))[1:]+[P(-1.85,5.1)]
    if VAR=='reads':   # his reads off the edge, dashed like a route's option: bounce outside, or cut back inside
        READS.append(curve((-2.6,4.3),(-2.2,6.4),(-1.3,7.6)))
        READS.append(curve((-2.6,4.3),(-1.9,3.2),(-1.5,2.0)))
elif play['scheme']=='dive':
    # straight ahead: four man blocks, the centre climbs; the back hits the A gap on his own side, fast
    blk((LX,LT),(0.7,LT)); blk((LX,LG),(0.7,LG)); blk((LX,RG),(0.7,RG)); blk((LX,RT),(0.7,RT))
    blk((LX,C),(0.5,0.3),(4.0,0.6))
    BY=1.5; back=[P(-5,1.5),P(-4.5,0.2)]+curve((-4.5,0.2),(-3.3,-0.75),(-2.5,-0.8))[1:]+[P(-1.55,-0.8)]   # lines up away from the hole, across the QB's face
elif play['scheme']=='counter':
    blk((LX,LT),(0.5,LT-0.3),(4.0,LT-0.9))       # play-side tackle climbs to the backer
    blk((LX,LG),(0.7,LG-0.8))                     # play-side guard down
    blk((LX,C),(0.6,C-0.8))                       # centre blocks back (the backside end is left unblocked)
    # both backside linemen pull: the guard kicks out the end, the tackle wraps (0.8 m deeper) up through the hole
    PULLS.append(([P(LX,RG)]+curve((-1.75,RG+0.4),(-1.85,1.5),(-1.75,3.2))+[P(-1.25,3.95)],'tee'))
    PULLS.append(([P(LX,RT)]+curve((-2.9,RT+0.6),(-3.05,1.3),(-2.95,2.75))+[P(-2.05,2.9)],'arrow'))   # turns up at the hole, stops short of the kick
    BY=1.5; back=[P(-5,1.5),P(-5.6,0.75)]+curve((-5.6,0.75),(-5.1,2.5),(-4.2,2.8))[1:]+[P(-3.5,2.85)]   # on the play side: a counter step away, then back to the hole; stops short of the wrapper
elif play['scheme']=='trap':
    blk((LX,LT),(0.8,LT))                         # play-side tackle base on the end
    blk((LX,LG),(0.5,LG+0.1),(4.2,LG-0.5))        # play-side guard climbs past the tackle to the backer
    blk((LX,C),(0.6,C-0.8))                       # centre blocks back
    blk((LX,RT),(-1.0,RT-0.8))                    # backside tackle hinges
    # backside guard pulls flat and traps the play-side defensive tackle (left unblocked), driving him out
    PULL=[P(LX,RG)]+curve((-1.75,RG+0.4),(-1.9,0.5),(-1.4,1.05))   # stops short of the guard, aimed at the trapped tackle (Rob 2026-12-04)
    back=[P(-5,-1.5),P(-4.5,-0.2)]+curve((-4.5,-0.2),(-3.5,0.45),(-3.0,0.5))[1:]+[P(-2.2,0.5)]   # the centre's play-side hip; stops just short of the trap puller's path (Rob 2026-12-04: no overlap)
    mesh=(-4.5,-0.2)
# receivers stalk their man downfield (short T blocks); 10 personnel labels by depth-chart rank (Q2, Q11)
for (sx,sy),lab in (((-0.5,19),'WR1'),((-1,9),'SLOT1'),((-1,-9),'SLOT2'),((-0.5,-19),'WR2')):
    if onc(sy): blk((sx,sy),(sx+4.5,sy)); ring(*P(sx,sy),lab); continue
    ex=OX+6 if sy>0 else OX+W-6; _,ey=P(sx,0); d=1 if sy>0 else -1
    TOP.append(f'<polygon points="{ex},{ey} {ex+d*9},{ey-6} {ex+d*9},{ey+6}" fill="{WHITE}" stroke="{EDGE}" stroke-width="1.4"/>')
    TOP.append(f'<text x="{ex+d*13}" y="{ey+4}" fill="{WHITE}" font-size="10" font-weight="700" text-anchor="{"start" if d>0 else "end"}" stroke="{EDGE}" stroke-width="3" paint-order="stroke">{lab}</text>')
for pts,end in BLKS: line(pts,WHITE,BW,end=end)
for r in READS: line(r,RUN,2.4,dash='6 4')
line(back,RUN,3.8,glow=True)   # the back's path (run path orange, a touch thinner than a route), over the blocks, stopping short of the line, pointing at the gap he takes (Rob 2026-12-04)
if PULL: line(PULL,WHITE,BW,end='tee')
for pts,end in PULLS: line(pts,WHITE,BW,end=end)   # the backside guard pulls and wraps up through the hole to the backer
for yy,ln in ((LT,'LT'),(LG,'LG'),(C,'C'),(RG,'RG'),(RT,'RT')): ring(*P(LX,yy),ln if QBL=='all' else None,shape='square' if yy==C else 'circle')
qx,qy=P(-5,0); rx,ry=P(-5,BY)
T=lambda x,y,t,anc='middle': TOP.append(f'<text x="{x}" y="{y}" fill="{WHITE}" font-size="10" font-weight="700" text-anchor="{anc}" stroke="{EDGE}" stroke-width="3" paint-order="stroke">{t}</text>')
if QBL=='all': ring(qx,qy,'QB'); ring(rx,ry,'RB')
elif QBL=='inside':   # bigger discs with the label in them, dark on white
    for x,y,t in ((qx,qy,'QB'),(rx,ry,'RB')):
        TOP.append(f'<circle cx="{x}" cy="{y}" r="9" fill="{WHITE}" stroke="{EDGE}" stroke-width="1.6"/>')
        TOP.append(f'<text x="{x}" y="{y+3.2}" fill="{EDGE}" font-size="8.5" font-weight="800" text-anchor="middle">{t}</text>')
else:
    ring(qx,qy); ring(rx,ry)
    if QBL=='above': T(qx,qy-11,'QB'); T(rx,ry+19,'RB')
    elif BY<0: T(qx-4,qy+19,'QB'); T(rx+4,ry+19,'RB')   # below, nudged apart (no QB drop on a run)
    else: T(qx+4,qy+19,'QB'); T(rx-4,ry+19,'RB')   # the back on the QB's left
for t in TOP: a(t)
a('</svg></svg>')
open(rf'E:/football/docs/design/proposals/167-play-visuals/{OUT}.svg','w',encoding='utf-8',newline='').write('\n'.join(o))
print('ok', PID)
