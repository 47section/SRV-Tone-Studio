"""Verify the active amplifier registrations, source alpha, and embedded assets.
Requires Pillow for read-only pixel diagnostics; the core C++ geometry tests do not.
"""
import hashlib, re
from pathlib import Path
from PIL import Image
p=Path(__file__).resolve().parents[1]
layout=(p/'Source/AmpPanelLayout.h').read_text()
art=(p/'Source/AmpPhotoArt.h').read_text()
editor=(p/'Source/PluginEditor.cpp').read_text()
cm=(p/'CMakeLists.txt').read_text()
assert 'VERSION 0.21.10' in cm
assert 'loadShell(shellAsset)' in editor
assert 'ampGeometry,displayModel,knobCount,index' in editor
assert 'g.reduceClipRegion(at(geo.power,origin))' in art
pattern=r'\{Sh_(\w+),(\d+),(\d+),(\d+),\{(\d+),(\d+),(\d+),(\d+)\}\}'
models=re.findall(pattern,layout)
assert len(models)==24
seen=set()
for name,pref,w,h,x,y,fw,fh in models:
    if name in seen:continue
    seen.add(name)
    rel='Assets/Amp/HeadShells/'+{'filmo':'filmosound385_shell.png','silver':'silvertone1484_shell.png'}.get(name,'Registered/'+name+'_head.png')
    assert rel in cm
    sym=Path(rel).stem+'_png'
    assert f'{sym},{sym}Size' in art
    im=Image.open(p/rel)
    w,h,x,y,fw,fh=map(int,(w,h,x,y,fw,fh))
    assert im.mode=='RGBA' and im.size==(w,h)
    alpha=im.getchannel('A')
    assert alpha.getextrema()[0]==0
    assert all(alpha.getpixel((i,j))==0 for i,j in [(0,0),(w-1,0),(0,h-1),(w-1,h-1)])
    assert 0<x<x+fw<w and 0<y<y+fh<h
    assert alpha.crop((x,y,x+fw,y+fh)).getextrema()[0]>=250
    print(f'{name}: {w}x{h}, safe face=({x},{y},{fw},{fh}), 4 transparent corners, SHA256={hashlib.sha256((p/rel).read_bytes()).hexdigest()}')
assert len(seen)==17
assert 'g.fillRoundedRectangle(o.translated' not in art
print('24 model registrations / 17 RGBA shell assets passed.')
