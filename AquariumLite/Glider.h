#pragma once
#include "Light.h"
namespace tide {
// shared
// Project length onto the glass and show the span as the ray banks.
inline void fin(float dir,float span,float beat,int side) {
  float gain=side==1?1.f:.67f;
  float a0=dir*16, b0=-dir*19;
  float front0=-3.8f*fabsf(span), back0=3.8f*fabsf(span);
  for(int k=1;k<=38;k++) {
    float u=k/38.f, w=1-u, wave=beat-2.2f*u;
    float height=21*u*sinf(wave)+side*u*(5+4*span);
    float sweep=-19*u*u+side*4*u;
    float across=side*42*u*span*(1-.14f*sinf(wave)*sinf(wave));
    float a=dir*(sweep+16*w*(1+u))+across;
    float b=dir*(sweep-19*w*w)+across;
    float depth=3.8f*fabsf(span)*w*(1+u);
    float front=height-depth, back=height+depth;
    move(a,front); trace(b,back,gain*(78+31*u),1.21f);
    move(a0,front0); trace(a,front,gain*(218+26*u),1.43f);
    move(b0,back0); trace(b,back,gain*163,1.23f);
    if(k%6==0 && k<32) bead(.71f*a+.29f*b,height-.42f*depth,1.12f,gain*209);
    a0=a; b0=b; front0=front; back0=back;
  }
}
inline void glider(float p) {
  float vx=cosf(p), vz=.38f*sinf(p);
  float norm=sqrtf(vx*vx+vz*vz), dir=vx/norm, span=vz/norm;
  float beat=4*p+2.9f;
  pose(120+66*sinf(p),151+11*sinf(2*p+.15f)+3*sinf(beat),.13f*cosf(2*p)*dir);
  move(-21*dir,1);
  for(int j=1;j<=28;j++) {
    float t=j/28.f, lag=p-.57f*t;
    float dx=cosf(lag), dz=.38f*sinf(lag);
    float tail=dx/sqrtf(dx*dx+dz*dz);
    trace(-21*dir-36*t*tail,1+t*(7+6*sinf(beat-5*t)),184-65*t,1.54f-.55f*t);
  }
  fin(dir,span,beat,-1);
  // Low domed back, narrow luminous belly and rolled cephalic fins.
  float half=sqrtf(23*23*dir*dir+11*11*span*span);
  for(int i=-26;i<=26;i++) {
    float t=i/26.f, r=sqrtf(1-t*t), x=half*t;
    float y=-6.6f*r*(1+.66f*t*dir), base=4.2f*r*(1+.7f*t*dir);
    move(x,y); trace(x,base,139+16*t*dir,1.2f);
    spot(ox+x*co-y*si,oy+x*si+y*co,1.24f,208);
    spot(ox+x*co-base*si,oy+x*si+base*co,1.37f,249);
  }
  fin(dir,span,beat,1);
  for(int i=-1;i<=1;i+=2) {
    float x=18*dir+i*7*span;
    move(x,-1+i*.8f); trace(x+7*dir+i*2*span,-2+i*1.7f,198,1.89f);
    trace(x+10*dir+i*span,-5+i*1.9f,229,1.36f);
    bead(x-2*dir,-4+i*.55f,1.95f,255);
  }
}
}
