"""Produce one offline HTML file by stripping types in the shared C++ subset."""
from pathlib import Path
import re

root = Path(__file__).resolve().parent
sketch = root / 'AquariumLite'
js = '''const light=new Uint8Array(57600), colors=new Uint16Array(256);
let ox,oy,co,si,lastX,lastY,ink;
const {sin:sinf,cos:cosf,abs:fabsf,sqrt:sqrtf,trunc:int}=Math;
const fmodf=(x,y)=>x%y, float=Number, erase=()=>light.fill(0);
'''
for name in ['Light', 'Jelly', 'Manta', 'Habitat', 'Glider', 'Tank', 'Render']:
    code = (sketch / (name+'.h')).read_text().split('// shared\n')[1].rstrip()[:-1]
    code = re.sub(r'inline (?:int|void) (\w+)\(([^)]*)\)',
                  lambda m: 'function '+m[1]+'('+re.sub(r'(float|int) ', '', m[2])+')', code)
    code = re.sub(r'\b(?:int|float) ', 'let ', code)
    code = re.sub(r'(\d*\.\d*)f\b', r'\1', code)
    js += code
cfg = (sketch/'Config.h').read_text()
for key in ['interval','sceneMs','mode']:
    js += f'const {key}=' + re.search(r'\b'+key+r'=(\d+)', cfg)[1] + ';\n'
page = (root/'screen.html.in').read_text(encoding='utf8').replace('/* SHARED */', js)
(root/'index.html').write_text(page, encoding='utf8')
