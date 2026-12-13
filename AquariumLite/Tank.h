#pragma once
#include "Habitat.h"
#include "Glider.h"
namespace tide {
// shared
inline void moon(float x,float y,float s,float beat,float drift) {
  float w=s*(18+2.6f*cosf(beat)), h=s*(15-1.6f*cosf(beat));
  pose(x,y-3*sinf(beat),.17f*cosf(drift));
  for(int j=-3;j<=3;j++) {
    float root=w*j*.26f, len=s*(38+6*cosf(j*2.4f)-j*j);
    move(root,0);
    for(int k=1;k<=18;k++) {
      float t=k/18.f, wave=beat-5*t+j*1.4f;
      float dx=4*sinf(wave)-8*cosf(drift-1.8f*t)+2*sinf(beat-13*t+j);
      float v=163+37*cosf(wave)-37*t;
      trace(root+s*t*dx,len*t+1.6f*t*sinf(wave),v,j%2==0?1.07f:1.39f);
    }
  }
  for(int i=-18;i<=18;i++) {
    float u=i/18.f, r=sqrtf(1-u*u);
    move(w*u,-h*r); trace(w*u,2*r,57+36*u*u,1.27f);
  }
  for(int j=-2;j<=2;j++) {
    move(0,-h);
    for(int k=1;k<=15;k++) {
      float a=k*.10471976f;
      trace(.5f*j*w*sinf(a),-h*cosf(a)+(4-j*j)*.62f*sinf(a),j*j==4?238:150,j*j==4?1.55f:1.06f);
    }
  }
  move(-w,0);
  for(int i=1;i<=36;i++) {
    float a=i*.08726646f;
    trace(-w*cosf(a),(2.8f+cosf(12*a))*sinf(a),245,1.32f);
    if(i%6==3) bead(-w*cosf(a),-3*sinf(a),1.28f,225);
  }
}
inline void tank(float p) {
  habitat(p);
  ink=2; moon(172+28*sinf(p+.9f),72+12*sinf(2*p+1),.79f,5*p+1,2*p+.9f);
  ink=1; moon(68+30*sinf(p-.35f),51+13*sinf(2*p),1.06f,4*p,2*p-.35f);
  ink=3; glider(p);
}
}
