"""Export the reference diagram; not a GUI screenshot. Mirrors SignalFlowLayout.h."""
from html import escape
from pathlib import Path
W,H=1212,538
svg=[f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" viewBox="0 0 {W} {H}">', '<rect width="100%" height="100%" rx="6" fill="#1b2223"/>']
gold,cyan,green,purple,wire,faint="#d9b675","#8dbec7","#8dc6a1","#b4a6dc","#9cb2ac","#b2bcba"
for i,c in enumerate((gold,cyan,green,purple,wire,faint)):
    svg.append(f'<defs><marker id="a{i}" markerWidth="5" markerHeight="5" refX="4" refY="2.5" orient="auto"><path d="M0 0 L5 2.5 L0 5Z" fill="{c}"/></marker></defs>')
def text(x,y,t,size=13,color="#f1eee3"):
    svg.append(f'<text x="{x}" y="{y}" text-anchor="middle" font-family="DejaVu Sans, sans-serif" font-size="{size}" fill="{color}">{escape(t)}</text>')
def line(x1,y1,x2,y2,c=wire,arrow=False,dotted=False):
    marker=f' marker-end="url(#a{(gold,cyan,green,purple,wire,faint).index(c)})"' if arrow else ''
    dash=' stroke-dasharray="4 4"' if dotted else ''
    svg.append(f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" stroke="{c}" stroke-width="1.5"{marker}{dash}/>')
def card(r,a,b,c,lane=False):
    x,y,w,h=r
    svg.append(f'<rect x="{x+.5}" y="{y+.5}" width="{w-1}" height="{h-1}" rx="5" fill="{("#344743" if lane else "#242d2e")}" stroke="{c}" stroke-opacity=".75"/>')
    svg.append(f'<rect x="{x}" y="{y+4}" width="3" height="{h-8}" rx="1.5" fill="{c}"/>')
    text(x+w/2,y+h*.34+3,a,15 if lane else 13)
    text(x+w/2,y+h*.76+3,b,10.5,"#b9c6c4")
def center(r): return (r[0]+r[2]/2,r[1]+r[3]/2)
def right(r): return r[0]+r[2]
def bottom(r): return r[1]+r[3]
text(W/2,20,"SIGNAL FLOW",17,gold)
text(W/2,40,"One input, four independent processing chains, independently routed stereo outputs.",12,faint)
input_w=min(172,(W-100-3*24)//4)
inputs=[(46+i*(input_w+24),49,input_w,43) for i in range(4)]
for i,(a,b) in enumerate(zip(("Guitar input","Pickup loading","Global pedals","Parallel split"),("DI / input channels","Impedance + cable","Ordered, optional","Same input to A-D"))):
    card(inputs[i],a,b,gold)
    if i: line(right(inputs[i-1]),center(inputs[i-1])[1],inputs[i][0]-2,center(inputs[i])[1],gold,True)
out_top=H-106
row_top=115
rh=min(73,(out_top-row_top-22)//4)
cw=(W-46-50-5*18)//6
rows=[[(46+j*(cw+18),row_top+i*rh,cw,rh-7) for j in range(6)] for i in range(4)]
feed,route=24,W-24
split=inputs[-1]
line(center(split)[0],bottom(split),center(split)[0],bottom(split)+10)
line(center(split)[0],bottom(split)+10,feed,bottom(split)+10)
line(feed,bottom(split)+10,feed,center(rows[-1][0])[1])
for i,row in enumerate(rows):
    names=(f"Signal Chain {chr(65+i)}","Chain pedals","Amp / NAM","Cab / IR + rotary","Post-cab effects","Mixer / routing")
    subs=("Independent rig","Input trim + ordered pedals","Circuit / NAM + EQ","Stationary + rotor","Ordered FX + output trim","Level, align, polarity, pan")
    colors=(green,wire,gold,cyan,purple,wire)
    for j,r in enumerate(row):
        card(r,names[j],subs[j],colors[j],j==0)
        if j: line(right(row[j-1]),center(r)[1],r[0]-2,center(r)[1],wire,True)
    line(feed,center(row[0])[1],row[0][0]-2,center(row[0])[1],wire,True)
    line(right(row[-1]),center(row[-1])[1],route,center(row[-1])[1],cyan,dotted=True)
branch=out_top-10
line(route,center(rows[0][-1])[1],route,branch,cyan,dotted=True)
ow=(W-48-3*26)//4
outputs=[(24+i*(ow+26),out_top,ow,49) for i in range(4)]
line(route,branch,center(outputs[0])[0],branch,cyan,dotted=True)
for i,(a,b,c) in enumerate(zip(("Independent DAW stems","Aux A / B reverb","Main stereo sum","Main L / R output"),("One stereo pair per chain (VST3)","Main-routed, post-fader/pan","Direct + wet returns","Side trims, master, limiter"),(cyan,purple,green,gold))):
    r=outputs[i]
    card(r,a,b,c)
    if i<3: line(center(r)[0],branch,center(r)[0],r[1]-2,c,True)
    if i>=2: line(right(outputs[i-1]),center(r)[1],r[0]-2,center(r)[1],purple if i==2 else green,True)
text(W/2,H-38,"Dotted lines: independent routing choices. Aux sends are main-routed only; DAW stems exclude shared returns and master.",11,faint)
text(W/2,H-22,"Rotary splits before the cab / IR and recombines before the post effects. Full-rig NAM bypasses native cab / rotary.",11,faint)
text(W/2,H-6,"Optional feedback returns the processed chain to its own input, before mixer/aux routing (feedback review pending).",11,faint)
svg.append("</svg>")
Path(__file__).with_name("Signal_Flow_Reference.svg").write_text("\n".join(svg))
