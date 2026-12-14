#pragma once
#include "Glider.h"
#include "Habitat.h"
namespace tide {
// shared
static constexpr int shoalCount=192;
static float seaX[shoalCount];
static float seaY[shoalCount];
static float seaVX[shoalCount];
static float seaVY[shoalCount];
static float nextVX[shoalCount];
static float nextVY[shoalCount];
static float seaZ[shoalCount];
static float temper[shoalCount];
static float flick[shoalCount];
static float rise[48];
static int cellHead[64];
static int cellNext[shoalCount];
static float seaPhase=0, lureX=0, lureY=0, lureTime=0;
// Hunt stages: resting offscreen, entering, circling, leaving.
static int huntStage=0, huntSeed=0, huntDir=1, huntBank=1;
static int visitingRay=0;
static float huntWait=0, huntAngle=0, huntCX=0, huntCY=0;
static float hunterX=0, hunterY=0, huntBeat=0, huntPitch=0, huntArc=0;
static float huntYaw=0, huntSpine=0, huntTail=0;
static float huntDrive=0, huntRate=0, huntGlide=0, alarm=0;
inline float seaClip(float v,float lo,float hi) { return v<lo?lo:v>hi?hi:v; }
inline void huntStep(float dt) {
  if(huntStage==0) {
    huntWait-=dt;
    if(huntWait>0) return;
  }
  float mx=0, my=0;
  for(int i=0;i<shoalCount;i++) { mx+=seaX[i]; my+=seaY[i]; }
  mx=seaClip(mx/shoalCount,91,149); my=seaClip(my/shoalCount,77,163);
  if(huntStage==0) {
    huntSeed=(huntSeed*25173+13849)&65535;
    visitingRay=(huntSeed&32768)?1:0;
    huntDir=(huntSeed&256)?1:-1; huntBank=(huntSeed&512)?1:-1;
    huntStage=1; huntAngle=0; huntBeat=0; huntPitch=0; huntArc=0;
    huntDrive=.42f; huntRate=visitingRay?.86f:1.2f; huntGlide=0;
    huntCX=mx; huntCY=my;
    hunterX=120-(visitingRay?198:176)*huntDir; hunterY=my-(visitingRay?64:59)*huntBank;
    huntYaw=huntDir>0?0:3.14159265f; huntSpine=huntYaw; huntTail=huntYaw;
  }
  float oldY=hunterY, drive=.56f+.28f*cosf(huntBeat);
  huntCX+=seaClip((mx-huntCX)*1.2f,-14,14)*dt;
  huntCY+=seaClip((my-huntCY)*1.2f,-14,14)*dt;
  if(huntStage==1) {
    float approach=seaClip(huntDir*(huntCX-hunterX)/165.f,0,1);
    hunterX+=huntDir*(visitingRay?62-13*approach:84-21*approach)*dt;
    hunterY=huntCY-huntBank*((visitingRay?52:47)+12*approach*approach-4*sinf(6.2831853f*approach)*approach);
    if(huntDir*(hunterX-huntCX)>=0) { hunterX=huntCX; huntStage=2; }
  } else if(huntStage==2) {
    // Count two revolutions about the moving shoal, not two fixed timeouts.
    float full=12.5663706f;
    // Push out of a bend, coast into the next one. Let the two laps differ.
    drive=.54f+.31f*cosf(2*huntAngle+.72f)+.13f*sinf(1.5f*huntAngle);
    float rateGoal=visitingRay?.78f+.14f*drive:1.01f+.48f*drive+.10f*sinf(huntAngle*.5f);
    huntRate+=(rateGoal-huntRate)*dt*3;
    huntAngle=seaClip(huntAngle+dt*huntRate,0,full);
    float a=huntAngle, close=.5f-.5f*cosf(a*.25f);
    float width=visitingRay?74:66, taper=visitingRay?9:17;
    float reach=width-taper*close+7*sinf(1.5f*a), depth=visitingRay?52-6*close:47-12*close;
    hunterX=huntCX+huntDir*reach*sinf(a);
    hunterY=huntCY-huntBank*(depth*cosf(a)+6*sinf(a)*sinf(a*1.5f));
    float tangent=huntDir*(reach*cosf(a)+(10.5f*cosf(1.5f*a)-.125f*taper*sinf(a*.25f))*sinf(a));
    float heading=atan2f(fabsf(depth*sinf(a)),tangent);
    huntYaw+=(heading-huntYaw)*dt*8;
    huntArc=huntBank*sinf(a);
    if(huntAngle>=full) { huntStage=3; huntGlide=(width-taper)*huntRate; }
  } else {
    float out=seaClip(huntDir*(hunterX-huntCX)/160.f,0,1);
    drive=.25f+.56f*sinf(3.14159265f*out);
    huntGlide+=((visitingRay?43+13*drive:56+25*drive)-huntGlide)*dt*2;
    hunterX+=huntDir*huntGlide*dt;
    hunterY+=huntBank*17*sinf(4*out)*dt;
    huntYaw+=((huntDir>0?0.f:3.14159265f)-huntYaw)*dt*5;
    if(fabsf(hunterX-120)>(visitingRay?198:176)) {
      huntStage=0; huntWait=34+float(huntSeed%240)/10.f;
    }
  }
  huntSpine+=(huntYaw-huntSpine)*dt*5;
  huntTail+=(huntSpine-huntTail)*dt*4;
  huntPitch+=(seaClip((hunterY-oldY)*.012f/dt,-.56f,.56f)-huntPitch)*dt*6;
  huntDrive+=(drive-huntDrive)*dt*3.5f;
  float cadence=visitingRay?.255f+.045f*huntDrive:3.4f+4.2f*huntDrive;
  huntBeat=fmodf(huntBeat+dt*cadence,6.2831853f);
}
inline void gatherAt(float x,float y) {
  lureX=seaClip(x,32,208); lureY=seaClip(y,32,208); lureTime=4.8f;
}
inline void startOcean(int seed) {
  seaPhase=0; lureTime=0; alarm=0;
  huntStage=0; visitingRay=0; huntSeed=seed&65535; huntWait=8+float(huntSeed%40)/10.f; huntAngle=0;
  for(int i=0;i<shoalCount;i++) {
    seed=(seed*25173+13849)&65535;
    float jitter=seed/65536.f, a=i*2.399963f+.6f*jitter, r=sqrtf((i+.5f)/shoalCount);
    temper[i]=jitter;
    seaX[i]=108+94*r*cosf(a);
    seaY[i]=120+49*r*sinf(a)+23*sinf(.038f*seaX[i]);
    seaVX[i]=20+17*jitter; seaVY[i]=18*cosf(.038f*seaX[i])+9*sinf(a);
    seaZ[i]=.5f+.48f*sinf(6.2831853f*jitter);
    flick[i]=jitter*6.2831853f;
  }
  for(int i=0;i<48;i++) rise[i]=temper[i+48];
}
inline void stepOcean(float dt) {
  if(dt<=0) return;
  huntStep(dt);
  // Hold the scatter through the exit. Only relax after the entire tail clears.
  if(huntStage!=0 && (huntStage!=1 || fabsf(hunterX-120)<150)) alarm=seaClip(alarm+dt*.76f,0,1);
  else alarm=seaClip(alarm-dt*.115f,0,1);
  seaPhase=fmodf(seaPhase+dt*.19634954f,6.2831853f);
  float p=seaPhase;
  // Independent rise cycles continue across the 32-second current loop.
  for(int i=0;i<48;i++) {
    float rate=temper[i+96];
    rise[i]=fmodf(rise[i]+dt*(.016f+.052f*rate*rate),1.f);
  }
  if(lureTime>0) lureTime-=dt;
  float pull=seaClip(lureTime,0,1)*(1-alarm);
  float curl=seaClip(.38f+.87f*sinf(2*p-1.12f),0,1)*(1-pull);
  float cx=120+(55-34*curl)*sinf(2*p+.45f*sinf(3*p));
  float cy=119+(41-25*curl)*cosf(3*p+.85f);
  cx+=(lureX-cx)*pull; cy+=(lureY-cy)*pull;
  float spin=seaClip(3*sinf(p+.2f),-1,1);
  // A travelling pressure front divides fish on either side of its path.
  float wakeX=120+150*sinf(3*p-1.8f), wakeY=120+43*cosf(4*p+.3f);
  float wake=(1-curl)*(1-pull)*(1-alarm);
  float noseX=hunterX+23*cosf(huntYaw), noseY=hunterY+16*huntArc;
  cx+=(120-cx)*alarm; cy+=(120-cy)*alarm;
  curl*=1-alarm;
  float driftX=16*cosf(2*p)*(1-curl)*(1-pull), driftY=-11*sinf(3*p+.85f)*(1-curl)*(1-pull);
  // 32-pixel cells: the full perception radius fits inside a 3x3 search.
  for(int c=0;c<64;c++) cellHead[c]=-1;
  for(int i=0;i<shoalCount;i++) {
    float phase=temper[i]*6.2831853f;
    seaZ[i]=.5f+.31f*sinf(phase+2*p)+.18f*sinf(seaX[i]*.027f+seaY[i]*.019f-3*p+phase);
    int cell=(int(seaX[i])>>5)+8*(int(seaY[i])>>5);
    cellNext[i]=cellHead[cell]; cellHead[cell]=i;
  }
  for(int i=0;i<shoalCount;i++) {
    float x=seaX[i], y=seaY[i], vx=seaVX[i], vy=seaVY[i];
    float z=seaZ[i], speed=sqrtf(vx*vx+vy*vy+.001f);
    float fear=seaClip(alarm*(1.3f+.4f*temper[i])-.38f*temper[i],0,1);
    float spacing=10.6f+2.5f*z-2.6f*pull+fear*4.6f;
    int col=int(x)>>5, row=int(y)>>5;
    float sx=0, sy=0, mx=0, my=0, ux=0, uy=0, weight=0;
    for(int b=row-1;b<=row+1;b++) for(int a=col-1;a<=col+1;a++) {
      if(a<0 || b<0 || a>7 || b>7) continue;
      for(int j=cellHead[b*8+a];j>=0;j=cellNext[j]) {
        if(i==j) continue;
        float dx=seaX[j]-x, dy=seaY[j]-y, dz=32*(seaZ[j]-z);
        float rr=dx*dx+dy*dy+dz*dz;
        if(rr>=784) continue;
        float w=1-rr/784.f;
        if(dx*vx+dy*vy<0) w*=.24f;
        if(vx*seaVX[j]+vy*seaVY[j]<0) w*=.25f;
        mx+=dx*w; my+=dy*w; ux+=seaVX[j]*w; uy+=seaVY[j]*w; weight+=w;
        if(rr<spacing*spacing) {
          float avoid=(spacing*spacing-rr)/(rr+5);
          sx-=dx*avoid; sy-=dy*avoid;
        }
      }
    }
    // Local separation, alignment and cohesion. Current bends the whole shoal.
    float fx=0, fy=0;
    if(weight>0) {
      float align=2.3f-1.28f*fear, cohesion=.85f*(1-fear);
      fx=align*(ux/weight-vx)+cohesion*mx/weight;
      fy=align*(uy/weight-vy)+cohesion*my/weight;
    }
    float dx=cx-x, dy=cy-y, radius=sqrtf(36+dx*dx+dy*dy);
    float pulse=sinf(i*2.41f+5*p+.035f*x);
    float ring=60+18*(z-.5f)+9*sinf(.034f*y+3*p);
    float inward=(.32f+1.58f*pull)*(1-curl)+curl*(1.25f*(1-ring/radius)+.27f);
    float swirl=(spin*(8+51*curl)+16*pull)/radius;
    // Open lanes away from the chase instead of drawing everyone into one ring.
    inward+=fear*(.31f*(1-(74+24*pulse)/radius)-inward);
    swirl+=fear*((huntBank*huntDir*17+14*pulse)/radius-swirl);
    float wx=x-wakeX, wy=y-wakeY;
    float split=wake*seaClip(1-(wx*wx+wy*wy)/2500.f,0,1);
    float cruise=20+15*z+8*temper[i]+6*pulse+6*curl+12*pull;
    float flee=0;
    if(huntStage!=0) {
      // React to the approaching body; give the ray's wings a wider berth.
      float tx=noseX-hunterX, ty=noseY-hunterY;
      float along=seaClip(((x-hunterX)*tx+(y-hunterY)*ty)/(tx*tx+ty*ty+1),-.85f,1.35f);
      float ex=x-hunterX-along*tx, ey=y-hunterY-along*ty;
      float range=(visitingRay?54:48)+15*temper[i];
      flee=seaClip(1-(ex*ex+ey*ey)/(range*range),0,1);
      float rush=visitingRay?8:13;
      fx+=ex*rush*flee; fy+=ey*rush*flee; cruise+=(visitingRay?17:34)*flee;
    }
    fx+=sx*4.2f+dx*inward+dy*swirl+driftX+13*sinf(4*p+y*.055f)+wx*split*3;
    fy+=sy*4.2f+dy*inward-dx*swirl+driftY+14*cosf(3*p+x*.06f)+wy*split*6;
    // Anticipate the edge during a burst and slip sideways instead of piling up.
    float aheadX=x+.33f*fear*vx, aheadY=y+.33f*fear*vy;
    float edgeX=seaClip(aheadX,31,209)-aheadX, edgeY=seaClip(aheadY,31,209)-aheadY;
    float slip=fear*(temper[i]<.5f?-3.f:3.f);
    fx+=7*edgeX-slip*edgeY; fy+=7*edgeY+slip*edgeX;
    // Steer by rotating the velocity vector. Brake into a tight bend, never flip.
    float hx=vx/speed, hy=vy/speed;
    float side=fx*hy-fy*hx;
    float limit=2.1f+temper[i]+pull+4*flee;
    float turn=dt*seaClip(side/speed,-limit,limit);
    float drive=seaClip(fx*hx+fy*hy,-52,52)+2.5f*(cruise-speed);
    float pace=seaClip(speed+dt*drive,13,56);
    float ca=cosf(turn), sa=sinf(turn);
    nextVX[i]=(hx*ca+hy*sa)*pace; nextVY[i]=(hy*ca-hx*sa)*pace;
    flick[i]=fmodf(flick[i]+dt*(5+.25f*speed),6.2831853f);
  }
  // Commit at once so a fish never observes a mixture of old and new headings.
  for(int i=0;i<shoalCount;i++) {
    seaVX[i]=nextVX[i]; seaVY[i]=nextVY[i];
    seaX[i]=seaClip(seaX[i]+dt*seaVX[i],7,232);
    seaY[i]=seaClip(seaY[i]+dt*seaVY[i],7,232);
  }
}
inline void seaBubbles(float p) {
  for(int i=0;i<48;i++) {
    float t=rise[i], size=temper[i+96], phase=6.2831853f*temper[i+144];
    float y=244-242*t*(.83f+.17f*t);
    float x=8+222*temper[i]+6*sinf(2*p+phase+7*t)+3*sinf(19*t-phase)+9*t*cosf(3*p+phase);
    float fade=seaClip(t*13,0,1)*seaClip((1-t)*9,0,1);
    if(size<.81f) {
      spot(x,y,.84f+.7f*size,fade*(41+34*size+12*sinf(4*p+phase)));
    } else {
      float r=(1.65f+5*(size-.81f))*(.82f+.27f*t);
      float ry=r*(.94f+.07f*sinf(6*p+phase));
      float a=.5f*phase+2*p;
      for(int j=0;j<14;j++) {
        float dx=cosf(a), dy=sinf(a);
        spot(x+dx*r,y+dy*ry,.88f,fade*(62-19*dx-21*dy));
        a+=.44879895f;
      }
      spot(x-.56f*r,y-.66f*ry,1.02f,fade*141);
    }
  }
}
inline void openWater(float p) {
  ink=-1;
  for(int k=0;k<192;k++) {
    int i=k*4/3;
    int lo=i<64?0x00020b:i<128?0x053454:i<192?0x0f96bd:0x66e7fa;
    int hi=i<64?0x053454:i<128?0x0f96bd:i<192?0x66e7fa:0xffffff;
    int r=ramp(lo>>16,hi>>16,i&63), g=ramp((lo>>8)&255,(hi>>8)&255,i&63);
    int b=ramp(lo&255,hi&255,i&63);
    colors[k]=((r>>3)<<11)|((g>>2)<<5)|(b>>3);
  }
  // Project a common moving swell into a wide shaft and finer streaks below.
  float sun[320];
  for(int i=0;i<320;i++) {
    float swell=sinf(.039f*i-2*p+.72f*cosf(.071f*i+3*p));
    float crest=.5f+.5f*sinf(.135f*i+1.8f*swell+4*p);
    float skylight=seaClip(1-fabsf(i-142-36*sinf(p))*.0062f,0,1);
    sun[i]=19+skylight*(26+11*swell+crest*crest*(14+8*cosf(.39f*i-3*p)));
  }
  for(int y=0;y<240;y++) {
    int drift=int(.29f*y+2+1.5f*sinf(3*p+.05f*y));
    float depth=1-y/240.f;
    float fade=depth*depth*(.35f+.55f*depth);
    for(int x=0;x<240;x++) light[y*240+x]=int(2+fade*sun[x+drift]);
  }
  // Intersect two sets of ripples seen from below. Only crests catch the light.
  for(int x=0;x<240;x++) {
    float wave=1.9f*sinf(.059f*x+2*p)+1.1f*sinf(.138f*x-4*p);
    float glint=sinf(.31f*x+5*p+.8f*wave);
    float patch=.61f+.26f*sinf(.046f*x-3*p)+.13f*cosf(.103f*x+2*p);
    for(int k=0;k<5;k++) {
      float a=k*2.37f, ripple=sinf(x*(.089f+.017f*k)-3*p+a+glint*.42f);
      float sy=1+k*(2.3f+1.75f*patch)+wave*(.48f+.19f*k)+1.65f*ripple;
      float shine=seaClip(.51f+.49f*ripple+.31f*glint+.16f*wave,0,1);
      float strength=(1-k*.15f)*(.38f+.62f*patch)*shine;
      if(strength>.09f) {
        spot(x,sy,2.9f,19+85*strength);
        spot(x,sy,1.23f,22+138*strength);
      }
    }
  }
  seaBubbles(p);
}
inline void ocean() {
  openWater(seaPhase);
  for(int i=0;i<shoalCount;i++) {
    float vx=seaVX[i], vy=seaVY[i], speed=sqrtf(vx*vx+vy*vy+.0001f);
    float dx=vx/speed, dy=vy/speed, layer=seaZ[i];
    float scale=.46f+.24f*layer+.87f*layer*layer*layer+.14f*temper[i];
    float wag=sinf(flick[i])*(.39f+.009f*speed);
    float flash=sinf(seaX[i]*.055f+seaY[i]*.037f+seaPhase*6+dy*2);
    float shine=.75f*(98+111*layer+34*flash);
    ox=seaX[i]; oy=seaY[i]; co=dx*scale; si=dy*scale;
    for(int j=-3;j<=3;j++) {
      float t=j/3.f;
      float lean=j<0?wag*t*t*.48f:0;
      float w=(1.66f-.93f*t*t+.16f*t)*scale+.42f;
      spot(ox+j*co-lean*si,oy+j*si+lean*co,w,shine*(1-.25f*t*t));
    }
    for(int s=-1;s<=1;s+=2) {
      move(-2.4f,.34f*wag); trace(-4.3f,1.21f*s+wag,shine*.84f,.72f+.27f*scale);
    }
    spot(ox+1.5f*co+.6f*si,oy+1.5f*si-.6f*co,.84f+.46f*scale,seaClip(shine+25,0,191));
  }
  if(lureTime>0) {
    float age=4.8f-lureTime;
    for(int i=0;i<24;i++) {
      float a=.2617994f*i, r=5+4*fmodf(age,1.f);
      spot(lureX+r*cosf(a),lureY+r*sinf(a),1.4f,184*seaClip(lureTime,0,1));
    }
  }
  if(huntStage!=0) {
    ink=-2;
    if(visitingRay) {
      bank(3,0x072e78,0x12cffa,0xc4ffff);
      gliderShape(huntBeat,hunterX,hunterY,huntYaw,huntPitch,huntTail-huntYaw,1);
    } else {
      bank(3,0x192c57,0x77abdf,0xf4fcff);
      sharkShape(hunterX,hunterY,huntYaw,huntSpine,huntTail,huntPitch,huntArc,huntBeat,huntDrive);
    }
    ink=-1;
  }
}
}
