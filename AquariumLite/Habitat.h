#pragma once
#include "Light.h"
namespace tide {
// shared
inline void bank(int group,int low,int mid,int high) {
  for(int i=0;i<64;i++) {
    int a=i<20?0:i<47?low:mid, b=i<20?low:i<47?mid:high;
    int t=i<20?int(i*3.2f):i<47?int((i-20)*2.37f):(i-47)*4;
    int r=ramp(a>>16,b>>16,t), g=ramp((a>>8)&255,(b>>8)&255,t);
    int v=ramp(a&255,b&255,t);
    colors[group*64+i]=((r>>3)<<11)|((g>>2)<<5)|(v>>3);
  }
}
inline void fronds(float x,float y,float size,float phase) {
  pose(x,y,0);
  for(int i=-2;i<=2;i++) {
    float h=size*(1-.14f*fabsf(i)+.13f*sinf(4*i+x));
    float lean=i*size*.175f;
    move(i*1.6f,0);
    int steps=1+int(h*1.25f);
    for(int k=1;k<=steps;k++) {
      float t=float(k)/steps, curve=t*sinf(phase+x-t*5+i*.63f);
      float a=i*1.6f+lean*t*t+size*.113f*curve;
      float width=.72f+size*.036f*sinf(3.14159f*t);
      trace(a,-h*t,64+40*t+19*cosf(i*2+t*4),width);
      if(k<steps) spot(x+a-.45f*width,y-h*t,1.06f,103+42*t);
    }
  }
}
inline void habitat(float p) {
  bank(0,0x064346,0x1aded0,0xc2ffe8);
  bank(1,0x401674,0xff65c5,0xffeedf);
  bank(2,0x282470,0x9d84ff,0xffdfff);
  bank(3,0x072e78,0x12cffa,0xc4ffff);
  ink=3;
  plankton(p);
  for(int i=0;i<10;i++) {
    float t=fmodf(i*.327f+2*p/6.2831853f,1.f);
    float x=(i<5?42:207)+6*sinf(12*t+i)+4*cosf(3*i);
    float y=222-217*t, r=1.3f+.62f*(i%3);
    float v=108*sinf(t*3.14159f);
    pose(x,y,0); move(r,0);
    for(int j=1;j<=12;j++) trace(r*cosf(.523599f*j),r*sinf(.523599f*j),v,.85f);
    spot(x-.55f*r,y-.65f*r,1.03f,1.65f*v);
  }
  ink=0;
  fronds(18,226,55,2*p); fronds(52,231,26,2*p);
  fronds(217,228,65,2*p); fronds(191,230,29,2*p);
  fronds(143,234,15,2*p);
  for(int j=0;j<3;j++) {
    pose(0,0,0); move(0,226+6*j);
    for(int k=1;k<=48;k++) {
      float x=5*k,y=226+6*j+3*sinf(x*.049f+j*4)+2*sinf(x*.12f);
      trace(x,y,41-7*j,1.15f);
    }
  }
  for(int i=0;i<81;i++) {
    float x=(i*79)%241, y=228+(i*17)%11+3*sinf(x*.06f);
    ink=i%3==0?3:0;
    spot(x,y,1+(i%4)*.46f,60+(i*29)%62);
  }
}
}
