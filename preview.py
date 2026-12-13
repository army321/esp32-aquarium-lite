"""Produce one offline HTML file by stripping types in the shared C++ subset."""
from pathlib import Path
import re

root = Path(__file__).resolve().parent
sketch = root / 'AquariumLite'
js = '''const light=new Uint8Array(57600), colors=new Uint16Array(256);
let ox,oy,co,si,lastX,lastY,ink;
const {sin:sinf,cos:cosf,abs:fabsf,sqrt:sqrtf,trunc:int,acos:acosf,atan2:atan2f}=Math;
const fmodf=(x,y)=>x%y, float=Number, erase=()=>light.fill(0);
'''
for name in ['Light', 'Jelly', 'Manta', 'Habitat', 'Feeding', 'Clown', 'Shark', 'Glider', 'Tank', 'Render']:
    code = (sketch / (name+'.h')).read_text().split('// shared\n')[1].rstrip()[:-1]
    if name=='Clown':
        code = re.sub(r'static const char clownArt\[\]\[20\]=\{(.*?)\};',r'const clownArt=[\1];',code,flags=re.S)
        code = code.replace('int(clownArt[j][i])','clownArt[j].charCodeAt(i)')
    code = re.sub(r'inline (?:int|float|void) (\w+)\(([^)]*)\)',
                  lambda m: 'function '+m[1]+'('+re.sub(r'(float|int) ', '', m[2])+')', code)
    code = re.sub(r'static (?:int|float) (\w+)\[(\d+)\];',r'const \1=new Array(\2).fill(0);',code)
    code = re.sub(r'float (\w+)\[(\d+)\];',r'const \1=new Array(\2);',code)
    code = re.sub(r'(?:static )?\b(?:int|float) ', 'let ', code)
    code = re.sub(r'(\d*\.\d*)f\b', r'\1', code)
    js += code
cfg = (sketch/'Config.h').read_text()
for key in ['interval','sceneMs','mode']:
    js += f'const {key}=' + re.search(r'\b'+key+r'=(\d+)', cfg)[1] + ';\n'
page = (root/'screen.html.in').read_text(encoding='utf8').replace('/* SHARED */', js)
(root/'index.html').write_text(page, encoding='utf8')
