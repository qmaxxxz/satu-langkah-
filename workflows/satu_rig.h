float ss(float a,float b,float x){float t=clp((x-a)/(b-a));return t*t*(3-2*t);}
V sc_(V a,float s){return a*V(s);}
V bez(V a,V b,float t){return mix(a,b,t);}
V ik(V s,V e,float l1,float l2,V pole,V&end){V d=e-s;float L=min(max(len(d),.05f),(l1+l2)*.999f);V u=nz(d);end=s+u*V(L);
 float a=(l1*l1-l2*l2+L*L)/(2*L),h=sqrtf(max(0.f,l1*l1-a*a));V p=nz(pole-u*V(dt(pole,u)));return s+u*V(a)+p*V(h);}
V rootP;
void build(){ch.clear();
 float br=sinf(T*1.9f)*.012f,sway=sinf(T*.8f)*.025f;
 V o(0,0,0);float lean=0,hdown=0,hyaw=sinf(T*.6f)*.12f,smile=0,worry=.6f,gx=sinf(T*.7f)*.6f,gy=0,eyeOpen=1,walk=SC==1||SC==4;
 float toHead=0,lift=0;
 if(SC==0){float up=ACT==1?ss(.35f,.7f,K):0;hdown=.22f*(1-up);lean=.13f*(1-up);toHead=ACT==2?ss(.1f,.35f,K)*(1-ss(.7f,.95f,K)):0;gy=-.7f*(1-up)+.5f*up;worry=1-.4f*up;eyeOpen=.6f+.4f*up;hyaw*=up+.3f;}
 if(SC==1){o.z=.62f*TS;lean=.09f;hdown=.05f+(ACT==2?.14f*ss(.2f,.5f,K):0);hyaw=ACT==1?.6f*sinf(K*6.283f):.12f*sinf(T*.7f);gx=hyaw*1.6f;worry=1;}
 if(SC==4){o.z=.62f*TS;hdown=-.04f;hyaw=ACT==1?.5f*sinf(K*6.283f):.1f*sinf(T*.6f);gx=hyaw*1.5f;worry=.05f;smile=.75f;gy=.2f;}
 if(SC==5){bool a1=ACT==1;hdown=a1?.05f:.18f;lean=a1?.02f:.1f;toHead=ACT==2?ss(.1f,.35f,K)*(1-ss(.7f,.95f,K)):0;gy=a1?.3f:-.6f;worry=.8f;eyeOpen=.75f;}
 if(SC==2){o=V(sinf(T*.5f)*.12f,.5f+sinf(T*.9f)*.09f-.3f*ss(0,1,K),0);eyeOpen=1-.92f*ss(.35f,.6f,K)+.92f*ss(.82f,.97f,K);worry=.8f;hdown=-.1f;gy=.6f;}
 if(SC==3){lift=ACT==0?ss(.05f,.6f,K):1;smile=ACT==0?ss(.4f,.75f,K):1;worry=.5f*(1-ss(.2f,.6f,K));hdown=.2f*(1-lift)-.05f*ss(.6f,.9f,K);lean=.08f*(1-lift);gy=-.5f+.9f*ss(.55f,.8f,K);gx*=.3f;hyaw*=.4f;}
 rootP=o;
 float bob=walk?-.035f*cosf(T*1.3f*12.566f):br;
 auto W=[&](V p){if(SC==2){float a=.42f+sinf(T*.8f)*.07f,c=cosf(a),s=sinf(a),yy=p.y-1;p=V(c*p.x-s*yy,1+s*p.x+c*yy,p.z);}return p+o;};
 auto C2=[&](V a,V b,float ra,float rb,int m){cap(W(a),W(b),ra,rb,m);};
 auto U=[&](V p){float h=max(0.f,p.y-.95f);return V(p.x+sway*h*(walk?0:1),p.y+bob-lean*h*.25f,p.z+lean*h*1.3f);};
 for(int s=-1;s<=1;s+=2){
  V hip(s*.12f+sway*.3f,.95f+bob,0),foot(s*.15f,.09f,.02f);
  if(walk){float p=T*1.3f+(s<0?.5f:0);p-=floorf(p);const float S=.62f*.6f/1.3f;
    if(p<.6f){foot.z=S*(.5f-p/.6f);}else{float q=(p-.6f)/.4f;foot.z=S*(-.5f+q*q*(3-2*q));foot.y+=.13f*sinf(q*3.14159f);}foot.x=s*.11f;}
  if(SC==2){float w=T*2.1f+s*1.4f;foot=V(s*(.2f+.05f*sinf(w)),.2f+.09f*sinf(w*.8f),.14f*sinf(w));}
  V an,kn=ik(hip,foot,.45f,.44f,V(s*.15f,0,1),an);
  C2(hip,kn,.105f,.078f,2);C2(kn,an,.078f,.062f,2);
  C2(an+V(0,.02f,-.02f),an+V(s*.015f,-.015f,.15f),.082f,.07f,3);C2(an+V(0,-.052f,-.04f),an+V(s*.015f,-.058f,.155f),.045f,.045f,10);
  V sh=U(V(s*.235f,1.40f,0));
  V ha(s*.36f,.86f+br,.04f);
  if(walk){float a=sinf(T*1.3f*6.283f+(s<0?3.14159f:0));ha=V(s*.33f,.90f+.04f*fabsf(a),-.22f*a);ha=ha+V(0,0,o.z*0);}
  if((SC==0||SC==5)&&s>0)ha=mix(ha,V(.2f,1.72f,.22f),toHead);
  if(SC==2){float w=T*1.6f+s*2.1f;ha=V(s*(.66f+.07f*sinf(w)),1.38f+.22f*sinf(w*.9f),.06f+.12f*sinf(w*.7f));}
  if(SC==3)ha=mix(ha,V(s*.09f,1.20f+.02f*sinf(T*2),.40f),lift);
  V wr,el=ik(sh,SC==0||SC==3||SC==5?U(ha):ha+V(0,bob,0),.31f,.29f,V(s,-.4f,-.6f),wr);
  C2(sh,el,.085f,.062f,1);C2(el,wr,.062f,.047f,1);
  V d=nz(wr-el);C2(wr,wr+d*V(.085f),.047f,.04f,0);C2(wr+d*V(.02f),wr+d*V(.06f)+V(-s*.05f,.015f,.025f),.021f,.017f,0);}
 C2(V(sway*.3f,.99f+bob,0),V(sway*.3f,1.08f+bob,0),.15f,.14f,2);
 C2(U(V(0,1.08f,0)),U(V(0,1.34f,.01f)),.17f,.21f+br,1);
 C2(U(V(-.12f,1.37f,0)),U(V(.12f,1.37f,0)),.12f,.12f,1);
 C2(U(V(-.11f,1.47f,-.09f)),U(V(.11f,1.47f,-.09f)),.075f,.075f,1);
 C2(U(V(0,1.44f,0)),U(V(0,1.58f,.02f)),.062f,.058f,0);
 V hc=U(V(0,1.76f,.03f));hc.y-=hdown*.14f;hc.z+=hdown*.22f;
 float cy=cosf(hyaw),sy=sinf(hyaw),cx=cosf(hdown*1.6f),sx=sinf(hdown*1.6f);
 auto H=[&](float x,float y,float z){float y2=y*cx-z*sx,z2=y*sx+z*cx;return hc+V(x*cy+z2*sy,y2,-x*sy+z2*cy);};
 auto HC=[&](V a,V b,float ra,float rb,int m){C2(a,b,ra,rb,m);};
 HC(H(0,.02f,0),H(0,-.075f,.035f),.215f,.155f,0);
 HC(H(0,-.015f,.212f),H(0,-.06f,.232f),.017f,.027f,0);
 bool blink=fmodf(T,3.1f)<.13f;float op=blink?0:eyeOpen;
 for(int s=-1;s<=1;s+=2){
  HC(H(s*.21f,-.02f,-.01f),H(s*.228f,-.04f,-.01f),.045f,.032f,0);
  if(op>.3f){HC(H(s*.082f,.005f,.172f),H(s*.082f,-.005f+.012f*op,.172f),.043f,.043f,9);
   HC(H(s*.082f+gx*.018f,.002f+gy*.016f,.213f),H(s*.082f+gx*.018f,.006f+gy*.016f,.213f),.024f,.024f,6);
   HC(H(s*.075f+gx*.018f,.018f+gy*.016f,.236f),H(s*.075f+gx*.018f,.018f+gy*.016f,.236f),.007f,.007f,10);}
  else{HC(H(s*.12f,-.002f,.196f),H(s*.082f,-.018f,.215f),.008f,.008f,6);HC(H(s*.082f,-.018f,.215f),H(s*.044f,-.002f,.208f),.008f,.008f,6);}
  HC(H(s*.035f,.074f+worry*.028f,.212f),H(s*.132f,.082f-worry*.012f,.182f),.015f,.01f,5);}
 float my=-.128f,c=smile*.024f-(1-smile)*worry*.018f;
 HC(H(-.055f,my+c,.182f),H(0,my-c*.3f,.198f),.01f,.012f,11);HC(H(0,my-c*.3f,.198f),H(.055f,my+c,.182f),.012f,.01f,11);
 HC(H(0,.092f,-.052f),H(0,.055f,-.09f),.228f,.215f,5);
 float sw=sinf(T*2.3f)*.018f+(walk?sinf(T*8.17f)*.018f:0)+(SC==2?sinf(T*1.4f)*.06f:0);
 for(int i=-2;i<=2;i++){float x=i*.062f;HC(H(x-.03f,.235f-fabsf(x)*.2f,.07f),H(x+.05f+sw,.168f+(SC==2?.06f:0)-fabsf(x)*.25f,.19f-fabsf(x)*.25f),.058f,.026f,5);}
 HC(H(.02f,.27f,-.02f),H(.09f+sw*2,.35f,0),.05f,.008f,5);
 if(SC==3){V g=U(mix(V(0,1.12f,.3f),V(0,1.30f,.46f),lift));C2(g,g,.062f,.062f,4);}
 bc=W(V(0,1.05f,0));}
