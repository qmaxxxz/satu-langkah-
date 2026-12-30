#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <vector>
using namespace std;
struct V{float x,y,z;V(float a=0):x(a),y(a),z(a){}V(float a,float b,float c):x(a),y(b),z(c){}};
V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};}
V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
V operator*(V a,V b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
float dt(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
float len(V a){return sqrtf(dt(a,a));}
V nz(V a){return a*V(1/len(a));}
float clp(float x){return x<0?0:x>1?1:x;}
V mix(V a,V b,float t){return a+(b-a)*V(t);}
float hs(float x,float y){float s=sinf(x*127.1f+y*311.7f)*43758.55f;return s-floorf(s);}
float noise(float x,float y){float ix=floorf(x),iy=floorf(y),fx=x-ix,fy=y-iy;fx=fx*fx*(3-2*fx);fy=fy*fy*(3-2*fy);
 float a=hs(ix,iy),b=hs(ix+1,iy),c=hs(ix,iy+1),d=hs(ix+1,iy+1);return a+(b-a)*fx+(c-a)*fy+(a-b-c+d)*fx*fy;}
float fbm(float x,float y){return .57f*noise(x,y)+.29f*noise(x*2.1f,y*2.1f)+.14f*noise(x*4.3f,y*4.3f);}
int SC,CAM,ACT;float T,K,TS;
float ws(){float x=K*1.4f;return SC==3&&ACT==0?(x<0?0:x>1?1:x):1;}
struct C{V a,b;float ra,rb;int m;};
vector<C> ch;V bc;
void cap(V a,V b,float ra,float rb,int m){ch.push_back({a,b,ra,rb,m});}
#include "satu_rig.h"
V lampP(1.25f,2.85f,.1f);
float seg(V p,V a,V b,float ra,float rb){V pa=p-a,ba=b-a;float l=dt(ba,ba),h=l>0?clp(dt(pa,ba)/l):0;return len(pa-ba*V(h))-(ra+(rb-ra)*h);}
float box(V p,V c,V h,float r){V q(fabsf(p.x-c.x)-h.x,fabsf(p.y-c.y)-h.y,fabsf(p.z-c.z)-h.z);return len(V(max(q.x,0.f),max(q.y,0.f),max(q.z,0.f)))+min(max(q.x,max(q.y,q.z)),0.f)-r;}
bool jalan(){return SC==1||SC==4;}
float dunia(V p,int&m,float d){
 float ci=floorf(p.z/4),z=p.z-ci*4-2,ax=fabsf(p.x),side=p.x<0?0:1;V q(ax,p.y,z);
 float h=hs(ci,side*7+3);
 float e=box(q,V(4.6f,1.2f+h*1.1f,0),V(.85f,1.2f+h*1.1f,1.55f),.04f);if(e<d){d=e;m=12;}
 e=box(q,V(4.5f,2.45f+h*2.2f,0),V(1.05f,.09f,1.7f),.03f);if(e<d){d=e;m=13;}
 if(ax<3){e=seg(q,V(2.3f,0,1.2f),V(2.3f,2.9f,1.2f),.055f,.04f);e=min(e,seg(q,V(2.3f,2.9f,1.2f),V(1.75f,2.95f,1.2f),.035f,.035f));if(e<d){d=e;m=7;}
  e=len(q-V(1.75f,2.86f,1.2f))-.11f;if(e<d){d=e;m=SC==1?4:10;}
  e=seg(q,V(2.6f,0,-.7f),V(2.6f,1.2f,-.7f),.11f,.07f);if(e<d){d=e;m=14;}
  e=len(q-V(2.6f,1.75f,-.7f))-.62f;if(e<.3f)e+=(noise(p.x*7+p.y*5,p.z*7)-.5f)*.22f;if(e<d){d=e;m=15;}
  e=seg(q,V(1.85f,.05f,-1.6f),V(1.85f,.3f,-1.6f),.12f,.18f);if(e<d){d=e;m=16;}
  e=len(q-V(1.85f,.5f,-1.6f))-.22f;if(e<d){d=e;m=15;}}
 else{e=ax<1.6f?d:2.6f-ax+.3f;d=min(d,max(e,.3f));}
 return min(d,max(.25f,2.f-fabsf(z)+.2f));}
float kamar(V p,int&m,float d){
 float e=box(p,V(0,2,-1.6f),V(3,2,.1f),.01f);if(e<d){d=e;m=12;}
 e=box(p,V(-1.15f,1.9f,-1.48f),V(.55f,.65f,.02f),.01f);if(e<d){d=e;m=17;}
 e=min(box(p,V(-1.15f,1.9f,-1.45f),V(.02f,.65f,.02f),.005f),box(p,V(-1.15f,1.9f,-1.45f),V(.55f,.02f,.02f),.005f));if(e<d){d=e;m=10;}
 e=box(p,V(1.25f,.45f,-.7f),V(.6f,.45f,.4f),.03f);if(e<d){d=e;m=14;}
 e=box(p,V(1.05f,1.0f,-.6f),V(.12f,.015f,.2f),.01f);if(e<d){d=e;m=4;}
 e=len(p-V(1.55f,1.25f,-.8f))-.2f;if(e<d){d=e;m=15;}
 e=box(p,V(-1.5f,.3f,-.5f),V(.65f,.28f,.9f),.08f);if(e<d){d=e;m=16;}
 return d;}
float mapf(V p,int&m){float d=9;m=0;
 float b=len(p-bc)-1.3f;if(b>.2f)d=b;else{float cd=9,near=9;int cm=0;for(auto&c:ch){float e=seg(p,c.a,c.b,c.ra,c.rb);if(e<near){near=e;cm=c.m;}
   float k=(c.m<3||c.m==5)?.045f:.004f,h=max(k-fabsf(cd-e),0.f)/k;cd=min(cd,e)-h*h*k*.25f;}if(cd<d){d=cd;m=cm;}}
 if(jalan())return dunia(p,m,d);
 if(SC==5)return kamar(p,m,d);
 if(SC<2){float e=seg(p,V(1.7f,0,-.6f),V(1.7f,3,-.6f),.06f,.045f);e=min(e,seg(p,V(1.7f,3,-.6f),lampP+V(0,.1f,0),.04f,.04f));if(e<d){d=e;m=7;}
  e=seg(p,lampP,lampP,.13f,.13f);if(e<d){d=e;m=4;}}
 static const float R[5][3]={{-1.5f,-.9f,.42f},{1.3f,-1.7f,.55f},{-2.3f,-2.6f,.8f},{2.4f,.3f,.35f},{-1.1f,.9f,.2f}};
 for(int i=0;i<5;i++){V c(R[i][0],R[i][2]*.25f,R[i][1]);float e=len(p-c)-R[i][2];
  if(e<.25f)e+=(fbm(p.x*5+p.y*3,p.z*5-p.y*4)-.5f)*.22f; else e-=.12f;
  if(e<d){d=e;m=8;}}
 return d;}
V lampu(V p){if(SC==5)return V(1.05f,1.25f,-.45f);if(!jalan())return V(1.25f,2.85f,.1f);
 float c=floorf((p.z-1.2f)/4);return V(p.x<0?-1.75f:1.75f,2.72f,c*4+2+1.2f);}
bool march(V ro,V rd,float tmax,float&t,int&m){t=.02f;for(int i=0;i<(SC==1||SC==4?130:80)&&t<tmax;i++){float d=mapf(ro+rd*V(t),m);if(d<.002f*(1+t*.3f))return true;t+=d*.75f;}return false;}
float shadow(V p,V l,float maxd){float s=1,t=.03f;int m;t+=.02f*hs(p.x*91.f,p.y*57.f+p.z*33.f);for(int i=0;i<42&&t<maxd;i++){float d=mapf(p+l*V(t),m);if(m==4&&d<.05f)break;s=min(s,7*d/t);if(s<.02f)return 0;t+=min(max(d,.018f),.12f);}return clp(s);}
V sunD=nz(V(-.15f,.16f,-1));
V sky(V d){
 if(SC==2){float u=clp(d.y*.9f+.4f);return mix(V(.003f,.022f,.04f),V(.05f,.32f,.4f),u*u);}
 float u=clp(d.y*2.2f);
 if(SC==4){V c=mix(V(.75f,.62f,.5f),V(.14f,.33f,.66f),sqrtf(u));float cl=clp((fbm(d.x*3+T*.01f,d.y*7)-.48f)*3)*clp(d.y*6);return mix(c,V(.95f,.9f,.85f),cl);}
 if(SC==3){float w=ws();V c=mix(mix(V(.45f,.16f,.09f),V(1.1f,.55f,.2f),w),mix(V(.04f,.06f,.16f),V(.16f,.3f,.55f),w),sqrtf(u));
  float s=max(0.f,dt(d,sunD));c=c+V(9,4.5f,1.6f)*V(powf(s,1500))+V(1.1f,.45f,.12f)*V(powf(s,18)*.6f);
  float cl=clp((fbm(d.x*5+T*.02f,d.y*18)-.5f)*3)*clp(d.y*8);c=mix(c,V(.8f,.3f,.2f),cl*.55f);
  float mt=.03f+.09f*fbm(d.x*4+7,3);if(d.y<mt&&d.z<0)c=mix(V(.05f,.035f,.07f),c,.18f);return c;}
 V c=mix(V(.025f,.04f,.075f),V(.004f,.007f,.02f),sqrtf(u));
 c=c+V(.02f,.025f,.04f)*V(clp((fbm(d.x*3+T*.03f,d.y*6)-.45f)*3));
 float az=atan2f(d.x,-d.z),bx=floorf(az*22),hh=.03f+.14f*hs(bx,1);
 if(d.y<hh&&d.z<0){c=V(.008f,.012f,.022f);float wx=az*110,wy=d.y*170;if(hs(floorf(wx),floorf(wy))>.85f&&fabsf(wx-floorf(wx)-.5f)<.3f&&fabsf(wy-floorf(wy)-.5f)<.3f)c=V(1.4f,.8f,.3f)*V(.6f);}
 return c;}
V sunD2=nz(V(.35f,.65f,.55f));

V brdf(V n,V v,V l,V alb,float rough,float metal){
 float nl=max(0.f,dt(n,l)),nv=max(.001f,dt(n,v));if(nl<=0)return V(0);
 V h=nz(v+l);float nh=max(0.f,dt(n,h)),vh=max(0.f,dt(v,h)),a=rough*rough,a2=a*a,dn=nh*nh*(a2-1)+1,D=a2/(3.14159f*dn*dn),k=a*.5f;
 float G=nl/(nl*(1-k)+k)*nv/(nv*(1-k)+k);V F0=mix(V(.04f),alb,metal),F=F0+(V(1)-F0)*V(powf(1-vh,5));
 V spec=F*V(D*G/(4*nl*nv+.001f));V diff=alb*(V(1)-F)*V((1-metal)/3.14159f);return (diff+spec)*V(nl);}
float caustic(float x,float z){float s=0;for(int i=0;i<2;i++){float a=noise(x*2.4f+T*.5f*(i?-1:1),z*2.4f+i*9),b=noise(x*2.4f+i*5,z*2.4f-T*.4f);s+=powf(1-fabsf(a-b),9);}return s*.5f;}
V shade(V ro,V rd,int depth);
V surface(V p,V n,V rd,int m,int depth){
 V lampP=lampu(p);
 V v=rd*V(-1),alb;float rough=.6f,metal=0;float tx=fbm(p.x*14+p.y*9,p.z*14-p.y*7);
 if(m==0){alb=V(.82f,.62f,.46f);rough=.55f;}
 else if(m==1){alb=V(.75f,.33f,.03f)*V(.93f+.14f*fbm(p.x*18,p.y*18+p.z*9));rough=.82f;}
 else if(m==2){alb=V(.03f,.05f,.1f)*V(.7f+.6f*tx);rough=.75f;}
 else if(m==3){alb=V(.5f,.04f,.03f);rough=.35f;}
 else if(m==4)return SC==3?V(7,4,1.3f):V(9,5.5f,2.2f);
 else if(m==5){alb=V(.025f,.017f,.014f);rough=.45f;}
 else if(m==12){float wy=p.y*1.7f,wz=p.z*1.6f;bool w=jalan()&&fabsf(wy-floorf(wy)-.5f)<.28f&&fabsf(wz-floorf(wz)-.5f)<.27f&&p.y>.5f;
   if(w&&SC==1&&hs(floorf(wy),floorf(wz)+(p.x>0))>.62f)return V(2.2f,1.25f,.5f);
   alb=SC==5?V(.16f,.2f,.28f):w?V(.08f,.14f,.22f):hs(floorf(p.z/4),p.x>0)>.5f?V(.55f,.38f,.24f):V(.2f,.34f,.36f);rough=w?.2f:.85f;}
 else if(m==13){alb=V(.3f,.07f,.04f);rough=.6f;}
 else if(m==14){alb=V(.2f,.11f,.05f);rough=.8f;}
 else if(m==15){alb=V(.04f,.2f,.05f)*V(.7f+.6f*tx);rough=.8f;}
 else if(m==16){alb=V(.4f,.14f,.07f);rough=.7f;}
 else if(m==17)return V(.05f,.09f,.2f)*V(.6f+fbm(p.x*3+T*.05f,p.y*3));
 else if(m==6)return V(.006f,.004f,.004f);
 else if(m==9){alb=V(.75f,.75f,.78f);rough=.25f;}
 else if(m==10){alb=V(.7f,.68f,.64f);rough=.4f;}
 else if(m==11){alb=V(.32f,.05f,.05f);rough=.35f;}
 else if(m==7){alb=V(.3f,.32f,.35f);rough=.35f;metal=.9f;}
 else{alb=mix(V(.05f,.055f,.065f),V(.17f,.15f,.13f),tx);rough=SC<2?.3f+.5f*tx:.85f;}
 V c(0);
 if(SC<2||SC==5){V L=lampP-p;float dist=len(L);V l=L*V(1/dist);float cone=.25f+.75f*clp((l.y-.45f)*2.5f);
  float sh=shadow(p+n*V(.028f),l,dist-.16f);c=brdf(n,v,l,alb,rough,metal)*V(55,34,16)*V(cone*sh/(dist*dist));
  c=c+brdf(n,v,nz(V(-.7f,.4f,.3f)),alb,rough,metal)*V(.25f,.5f,.9f)+alb*V(.02f,.03f,.055f);
  c=c+V(.05f,.12f,.25f)*V(powf(1-max(0.f,dt(n,v)),3));}
 else if(SC==2){V l=nz(V(.2f,1,.3f));float sh=shadow(p+n*V(.028f),l,3);
  c=brdf(n,v,l,alb,rough,metal)*V(1.2f,2.8f,3)*V(sh*(.5f+2.2f*caustic(p.x+p.y*.4f,p.z)))+alb*V(.02f,.12f,.17f)+V(.02f,.2f,.25f)*V(powf(1-max(0.f,dt(n,v)),3));}
 else if(SC==4){float sh=shadow(p+n*V(.028f),sunD2,5);
  c=brdf(n,v,sunD2,alb,rough,metal)*V(7,5.6f,4)*V(sh)+alb*V(.3f,.36f,.5f)+V(.6f,.4f,.2f)*V(powf(1-max(0.f,dt(n,v)),3)*.3f);}
 else{float w=ws();float sh=shadow(p+n*V(.028f),sunD,4);
  c=brdf(n,v,sunD,alb,rough,metal)*V(9,4.5f,1.8f)*V(sh*w)+alb*mix(V(.09f,.08f,.16f),V(.3f,.24f,.3f),w)+brdf(n,v,nz(V(.4f,.5f,1)),alb,rough,0)*V(.9f,.6f,.5f)
    +V(1,.4f,.1f)*V(powf(1-max(0.f,dt(n,v)),3)*.8f*w);
  V lp;for(auto&q:ch)if(q.m==4)lp=q.a;V L=lp-p;float dd=len(L);c=c+brdf(n,v,L*V(1/dd),alb,rough,0)*V(2.5f,1.3f,.4f)*V(1/(dd*dd+.1f));}
 return c;}
V shade(V ro,V rd,int depth){
 float t;int m;bool hit=march(ro,rd,jalan()?28:12,t,m);
 float tg=rd.y<-1e-4f?-ro.y/rd.y:1e9f;
 if(hit&&t<tg){V p=ro+rd*V(t);const float e=.002f;int q;
  V n=nz(V(mapf(p+V(e,0,0),q)-mapf(p-V(e,0,0),q),mapf(p+V(0,e,0),q)-mapf(p-V(0,e,0),q),mapf(p+V(0,0,e),q)-mapf(p-V(0,0,e),q)));
  V c=surface(p,n,rd,m,depth);if(SC==2)c=mix(sky(rd),c,expf(-t*.13f));return c;}
 if(tg>60)return sky(rd);
 V p=ro+rd*V(tg);
 if(SC==2){float h=fbm(p.x*1.3f,p.z*1.3f);float dx=cosf(p.x*9+h*6)*.3f;V n=nz(V(dx,1,cosf(p.z*3+h*9)*.12f));
  V alb=mix(V(.2f,.17f,.1f),V(.45f,.38f,.24f),h);float sh=shadow(p+V(0,.01f,0),nz(V(.2f,1,.3f)),3);
  V c=alb*V(.3f,.9f,1)*V((.25f+1.9f*caustic(p.x,p.z))*(.35f+.65f*sh)*max(.3f,n.y));return mix(sky(rd),c,expf(-tg*.14f));}
 // air & lantai basah: pantulan planar + riak
 V lampP=lampu(p);
 float wet=SC==4?.0f:SC==5?0:SC==3?1:clp((fbm(p.x*.9f+3,p.z*.9f)-.38f)*4);
 float a=SC==3?.035f:.018f*wet;
 V n=nz(V((noise(p.x*5+T*1.3f,p.z*5)-.5f)*a*4,1,(noise(p.x*5,p.z*5-T*1.1f)-.5f)*a*4));
 V c(0);
 if(depth<1&&SC<4){V r=rd-n*V(2*dt(rd,n));if(r.y<.01f)r.y=.01f;r=nz(r);
  float F=.04f+.96f*powf(1-max(0.f,dt(n,rd*V(-1))),5);
  V rc=shade(p+V(0,.004f,0),r,depth+1);
  c=rc*V(SC==3?min(1.f,F+.25f):(F+.12f)*(.15f+.85f*wet));}
 if(SC==3){return c+V(.012f,.016f,.03f);}
 float tx=fbm(p.x*9,p.z*9);V alb=V(.035f,.037f,.045f)*V(.5f+tx);
 if(SC==4){alb=(fabsf(p.x)<1.5f?V(.26f,.23f,.2f):V(.09f,.2f,.06f))*V(.7f+.6f*tx);if(fmodf(p.z+400,1.f)<.025f&&fabsf(p.x)<1.5f)alb=alb*V(.5f);
  V g=alb*V(V(.3f,.36f,.5f)+V(7,5.6f,4)*V(.32f*sunD2.y*shadow(p+V(0,.01f,0),sunD2,5)));return mix(g,sky(rd),1-expf(-max(0.f,tg-9)*.07f));}
 if(SC==5){alb=V(.2f,.11f,.05f)*V(.6f+tx);if(fmodf(p.x+40,.4f)<.015f)alb=alb*V(.4f);}
 if(fmodf(p.x+40,1.2f)<.02f||fmodf(p.z+40,1.2f)<.02f)alb=alb*V(.4f);
 V L=lampP-p;float dist=len(L);V l=L*V(1/dist);float cone=clp((l.y-.6f)*3);
 float sh=shadow(p+V(0,.01f,0),l,dist-.16f);
 c=c+brdf(V(0,1,0),rd*V(-1),l,alb,.9f-.6f*wet,0)*V(70,44,20)*V((.15f+cone)*sh/(dist*dist))+alb*V(.15f,.25f,.5f);
 return mix(c,V(.015f,.025f,.05f),1-expf(-max(0.f,tg-6)*.08f));}
int main(int argc,char**argv){
 const int W=atoi(argv[1]),H=atoi(argv[2]);vector<float> img(W*H*3);
 while(scanf("%d %f %f %f %d %d",&SC,&T,&K,&TS,&CAM,&ACT)==6){build();
  V ro,ta;
  float z=rootP.z,e=ss(0,1,K),hy=SC==2?rootP.y+1.35f:1.66f;
  if(SC==2){V P[4]={V(.5f,2.2f,4.6f),V(-1.6f,1.8f,3.4f),V(.3f,1.3f,3.0f),V(1.4f,2.6f,4.0f)};ro=P[CAM%4]+V(-.2f*e,-.15f*e,-.3f*e);ta=V(CAM%4==2?-.35f:0,CAM%4==2?1.9f:1.4f,0);}
  else if(jalan()){
   if(CAM==0){ro=V(.5f,1.45f,z+4.6f);ta=V(0,1.2f,z);}
   else if(CAM==1){ro=V(1.95f,1.35f,z+2.3f-.8f*e);ta=V(-.3f,1.3f,z+.1f);}
   else if(CAM==2){ro=V(.25f*e,1.62f,z+1.9f-.2f*e);ta=V(0,1.6f,z);}
   else{ro=V(-.7f+.3f*e,1.9f,z-3.6f);ta=V(0,1.3f,z+1.5f);}}
  else{float close=CAM==2?1:0;
   if(CAM==0){ro=V(-1.1f+.6f*e,1.5f,5.2f-.7f*e);ta=V(.1f,1.3f,0);}
   else if(CAM==1){ro=V(1.9f-.4f*e,1.5f,3.0f);ta=V(0,1.35f,0);}
   else if(CAM==2){ro=V(.35f-.3f*e,hy,2.3f-.25f*e);ta=V(0,hy-.08f,0);}
   else{ro=V(-2.0f+.5f*e,1.2f,3.2f);ta=V(0,1.3f,0);}
   if(SC==3&&CAM==0){ro.z-=.6f;}}
  V fw=nz(ta-ro),rt=nz(V(-fw.z,0,fw.x)),up(rt.y*fw.z-rt.z*fw.y,rt.z*fw.x-rt.x*fw.z,rt.x*fw.y-rt.y*fw.x);
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   float u=(x-W/2.f)/H,v=(H/2.f-y)/H;V rd=nz(fw*V(1.45f)+rt*V(u)+up*V(v));
   V c=shade(ro,rd,0);
   // cahaya volumetrik
   float j=hs(x*.37f,y*.91f+T);
   if(SC<2){V acc(0);for(int i=0;i<18;i++){float s=(i+j)*.42f;V p=ro+rd*V(s);if(p.y<0)break;V L=lampu(p)-p;float d2=dt(L,L),cn=clp((L.y/sqrtf(d2)-.78f)*7);
      acc=acc+V(cn*(.6f+.8f*noise(p.x*2,p.y*2-T*3))/(d2+.3f));}c=c+acc*V(.085f,.054f,.026f);}
   else if(SC<4){float s=0;for(int i=0;i<12;i++){V p=ro+rd*V((i+j)*.55f);if(p.y<0)break;
      if(SC==2)s+=powf(noise((p.x-p.y*.25f)*2.2f+T*.3f,p.z*1.4f),5)*clp(p.y*.5f);
      else s+=powf(noise((p.x-sunD.x*p.z/sunD.z)*2.5f,(p.y-sunD.y*p.z/sunD.z)*2.5f+T*.1f),4)*.5f;}
     if(SC==2)c=c+V(.03f,.2f,.24f)*V(s*.55f);else c=c+V(.22f,.1f,.03f)*V(s*powf(max(0.f,dt(rd,sunD)),4)*clp(K*1.6f));}
   if(SC==1&&CAM!=2){static const float E[6][3]={{-.8f,2.3f,-.3f},{.75f,2.0f,.2f},{-.95f,1.3f,.3f},{.9f,1.1f,-.4f},{-.35f,2.75f,.1f},{.5f,2.6f,-.5f}};
     for(int i=0;i<6;i++){V q(E[i][0],E[i][1]+sinf(T*1.5f+i*2)*.08f,E[i][2]);float s=max(0.f,dt(q-ro,rd));q.z+=rootP.z;s=max(0.f,dt(q-ro,rd));float d=len(ro+rd*V(s)-q);if(d<.5f)c=c+V(1,.08f,.05f)*V(.0005f/(d*d+.00012f));}}
   img[(y*W+x)*3]=c.x;img[(y*W+x)*3+1]=c.y;img[(y*W+x)*3+2]=c.z;}
  // emissive bloom
  const int w=W/4,h=H/4;vector<float>b(w*h*3,0),tmp(b.size(),0);
  for(int y=0;y<h*4;y++)for(int x=0;x<w*4;x++)for(int k=0;k<3;k++)b[((y/4)*w+x/4)*3+k]+=max(0.f,min(img[(y*W+x)*3+k],12.f)-1.f)/16;
  vector<float>glow(b.size(),0);
  for(int sg=2;sg<=8;sg*=2){for(int pass=0;pass<2;pass++){vector<float>&src=b,&dst=tmp;
      for(int y=0;y<h;y++)for(int x=0;x<w;x++)for(int k=0;k<3;k++){float s=0,ws=0;for(int i=-6;i<=6;i++){float o=i*sg/4.f*(H/640.f);int xx=x+(pass?0:(int)lroundf(o)),yy=y+(pass?(int)lroundf(o):0);xx=min(w-1,max(0,xx));yy=min(h-1,max(0,yy));float g=expf(-i*i/14.f);s+=src[(yy*w+xx)*3+k]*g;ws+=g;}dst[(y*w+x)*3+k]=s/ws;}
      b.swap(tmp);}
    for(size_t i=0;i<b.size();i++)glow[i]+=b[i]*.3f;}
  vector<unsigned char>out(W*H*3);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   float gx=min(w-1.001f,max(0.f,x/4.f-.5f)),gy=min(h-1.001f,max(0.f,y/4.f-.5f));int ix=gx,iy=gy;float fx=gx-ix,fy=gy-iy;
   float c[3];for(int k=0;k<3;k++){float g=(glow[(iy*w+ix)*3+k]*(1-fx)+glow[(iy*w+ix+1)*3+k]*fx)*(1-fy)+(glow[((iy+1)*w+ix)*3+k]*(1-fx)+glow[((iy+1)*w+ix+1)*3+k]*fx)*fy;c[k]=img[(y*W+x)*3+k]+g;}
   float dx=(x-W/2.f)/H,dy=(y-H/2.f)/H,vg=1-.85f*(dx*dx+dy*dy);
   float ex=SC==2?1.15f:SC==3?.9f:SC==4?.85f:1.2f;
   for(int k=0;k<3;k++){float a=c[k]*ex*vg;a=(a*(2.51f*a+.03f))/(a*(2.43f*a+.59f)+.14f);c[k]=powf(clp(a),1/2.2f);} // ACES
   float lu=.3f*c[0]+.6f*c[1]+.1f*c[2],gr=(hs(x+T*13,y)-.5f)*.028f; // color grading teal-orange
   c[0]+=.06f*(lu-.4f)+gr;c[1]+=.006f+gr;c[2]+=-.07f*(lu-.45f)+gr;
   for(int k=0;k<3;k++)out[(y*W+x)*3+k]=255*clp((c[k]-.5f)*1.06f+.5f);}
  fwrite(out.data(),1,out.size(),stdout);fflush(stdout);}
}
