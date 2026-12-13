from pathlib import Path
from playwright.sync_api import sync_playwright
from PIL import Image
import io, base64, os
root=Path(__file__).resolve().parent
work=root/'.work'
work.mkdir(exist_ok=True)
os.environ['TEMP']=os.environ['TMP']=str(work)
with sync_playwright() as p:
    b=p.chromium.launch()
    page=b.new_page(viewport=dict(width=1050,height=820))
    errors=[]
    page.on('pageerror',lambda err:errors.append(str(err)))
    page.goto((root/'index.html').as_uri())
    assert not errors, errors
    page.locator('#pause').click()
    page.screenshot(path=work/'desktop.png')
    sheet=Image.new('RGB',(240*4,720))
    for animal,name in enumerate(['jelly','manta','tank']):
        page.locator(f'[data-mode="{animal+1}"]').click()
        assert page.evaluate('ray')==animal
        frames=[]
        count=480 if name=='tank' else 240
        assert page.evaluate('period')==count*50
        if name=='tank':
            page.evaluate('startTank(41)')
        for k in range(0,count,20):
            batch=page.evaluate('''k=>Array.from({length:20},(_,j)=>{
                time=(k+j)*50;
                if(ray===2){if(time===500 || time===12500) feed(); stepTank(.05)}
                draw();return ctx.canvas.toDataURL().split(',')[1]})''',k)
            frames.extend(Image.open(io.BytesIO(base64.b64decode(s))).convert('RGB') for s in batch)
        bounds=[f.convert('L').point(lambda x:255 if x>43 else 0).getbbox() for f in frames]
        print(name,'bounds',min(t[0] for t in bounds),min(t[1] for t in bounds),max(t[2] for t in bounds),max(t[3] for t in bounds))
        assert len(set(hash(f.tobytes()) for f in frames))==count
        for i,k in enumerate([0,34,60,158]): sheet.paste(frames[k],(240*i,240*animal))
        if name=='tank':
            assert page.evaluate('meals.every(n=>n>0) && foodCount()===0')
            turns=Image.new('RGB',(960,720))
            for i,k in enumerate([0,30,60,90,105,120,135,150,210,240,330,360]):
                turns.paste(frames[k],(240*(i%4),240*(i//4)))
            turns.save(work/'turns.png')
            assert page.evaluate('''()=>{
                startTank(41);
                let prev=0, turns=0;
                for(let j=0;j<600;j++) {
                    const yaw=sharkYaw, x=ax[0], y=ay[0];
                    stepTank(.05);
                    const step=sharkYaw-yaw;
                    if(Math.abs(step-prev)>.03 || Math.hypot(ax[0]-x,ay[0]-y)<.1) return false;
                    if((yaw>Math.PI/2)!==(sharkYaw>Math.PI/2)) turns++;
                    prev=step;
                }
                return turns>=2;
            }''')
            assert page.evaluate('''()=>{
                for(const interrupt of [false,true]) {
                    startTank(41);
                    for(let j=0;j<400 && stay<=0;j++) stepTank(.05);
                    if(guest<3 || stay<=0 || Math.abs(ax[guest]-nestX(nest))>7) return false;
                    if(interrupt) {
                        if(feed()!==5 || guest!==-1 || stay!==0) return false;
                    } else {
                        for(let j=0;j<100;j++) stepTank(.05);
                        if(guest!==-1) return false;
                    }
                }
                startTank(41);
                return true;
            }''')
        if name=='tank' or not (root/(name+'.gif')).exists():
            frames[0].save(root/(name+'.gif'),save_all=True,append_images=frames[1:],loop=0,duration=50,optimize=False)
    sheet.save(work/'motion.png')
    page.set_viewport_size(dict(width=360,height=740))
    page.locator('#feed').click()
    assert page.evaluate('foodCount()===5 && running')
    page.keyboard.press('f')
    page.locator('canvas').click()
    assert page.evaluate('foodCount()===15 && feed()===0')
    assert page.locator('#feed').is_disabled()
    page.locator('#pause').click()
    page.evaluate('for(let j=0;j<16;j++) stepTank(.05);draw()')
    page.screenshot(path=work/'mobile.png')
    assert page.evaluate('document.documentElement.scrollWidth<=360')
    assert page.evaluate('''()=>{for(let j=0;j<400;j++) stepTank(.05);draw();return foodCount()===0}''')
    assert page.locator('#feed').is_enabled()
    page.locator('#zoom').click()
    assert page.locator('canvas').bounding_box()['width']==240
    page.locator('[data-mode="0"]').click()
    page.evaluate('time=11990')
    page.locator('#pause').click()
    page.wait_for_function('ray===1 && time>50',timeout=1800)
    page.locator('[data-mode="3"]').click()
    page.evaluate('time=23990')
    page.wait_for_function('ray===2 && time>50 && time<1000',timeout=1800)
    assert not errors,errors
    b.close()
