// Prototype of the weather app: four versions of the walking dog, each sideways and upright. Included after ui.cpp, so it uses the same fonts, themes and helpers.
#pragma once
#include "sprites.h"
#include <algorithm>
enum { WX_CLEAR, WX_PARTLY, WX_CLOUDY, WX_FOG, WX_DRIZZLE, WX_RAIN, WX_SNOW, WX_STORM };
struct Wx { int8_t t; uint8_t c; bool night; int8_t hi,lo; int8_t next[12]; };   // everything in degrees C; the screen converts. next: the temperature in 1, 2, 3... hours
static bool gF=false;                                                          // Fahrenheit
static int deg(int c){ return gF?(int)lroundf(c*1.8f+32):c; }
static const char* wxText(const Wx& x){ switch(x.c){ case WX_CLEAR: return x.night?TR("Helder","Clear","Bezchmurnie"):TR("Zonnig","Sunny","Słonecznie"); case WX_PARTLY: return TR("Half bewolkt","Partly cloudy","Trochę chmur"); case WX_CLOUDY: return TR("Bewolkt","Cloudy","Pochmurno"); case WX_FOG: return TR("Mist","Fog","Mgła"); case WX_DRIZZLE: return TR("Lichte regen","Light rain","Lekki deszcz"); case WX_RAIN: return TR("Regen","Rain","Deszcz"); case WX_SNOW: return TR("Sneeuw","Snow","Śnieg"); default: return TR("Onweer","Thunderstorm","Burza"); } }

// ---- Colours ---------------------------------------------------------------
// Eight bands. The first edges are the ones the dog dresses by: below 0 the jacket, 0 to 5 the sweater.
enum { BANDS=8 }; static int band(int t){ static const int8_t e[BANDS-1]={-10,0,6,12,18,24,30}; int i=0; while(i<BANDS-1&&t>=e[i]) i++; return i; }
static const uint32_t RAMP[THEME_COUNT][BANDS]={
 {0x4E3FA8,0x2C5FC4,0x7CC4F2,0x6CCDBE,0x9BD46A,0xF2C230,0xFF9140,0xC2301C},   // Original
 {0x5320D6,0x2B4DF0,0x2BB4FF,0x2BE4D4,0x5CF58F,0xF6F36B,0xFF9A3D,0xFF3D7A},   // Neon
 {0x2C3587,0x1A5C9E,0x63B8EA,0x35D6C4,0x86E0A8,0xD6EB9A,0xF4BE76,0xFF7D66},   // Ocean
 {0x47508A,0x33667F,0x93C6D2,0x7FC2A0,0xA4D65E,0xDCCB58,0xE3984A,0xA83F22},   // Forest
 {0x3E2C6B,0x5C3F8C,0xA395DA,0xCDA2C4,0xEDB592,0xFFC93C,0xFF7A1A,0xC22F0B},   // Fire
 {0xB9B2EE,0x9FBBF2,0xAEDAF3,0xA9DFD2,0xC6E3A2,0xF6E088,0xF8BE82,0xF19C8C},   // Paper
 {0x0C0000,0x140302,0x1C0403,0x240604,0x2D0705,0x370906,0x420B07,0x4E0E09},   // Night red: warmer is brighter, still dark enough for the night
 {0,0,0,0,0,0,0,0},                                                           // Mono: not adjusted
 {0x6A4A9C,0x5A74DC,0x99B4FF,0x9AD0D0,0xBBD996,0xFFCC66,0xFF9A2E,0xE8674A}};  // LCARS
static uint32_t tempCol(int t){ return RAMP[th-THEMES][band(t)]; }
static bool mono(){ return th==&THEMES[7]; }
static uint32_t chip(int t){ static const uint8_t g[BANDS]={18,24,30,38,46,56,68,82}; return mono()?mix(BG,FG,g[band(t)]):th->one?mix(BG,FG,g[band(t)]):tempCol(t); }   // for a scale of colours next to each other; Mono and Night red use brightness there
static double wlum(uint32_t v){ double o=0; static const double f[3]={.0722,.7152,.2126}; for(int k=0;k<3;k++){ double q=(v>>k*8&255)/255.; o+=f[k]*(q<=.04045?q/12.92:pow((q+.055)/1.055,2.4)); } return o; }
static double contrast(uint32_t a,uint32_t b){ double x=wlum(a)+.05,y=wlum(b)+.05; return x>y?x/y:y/x; }
static uint32_t wink(uint32_t v){ return contrast(v,BG)>=contrast(v,FG)?BG:FG; }
static uint32_t pxCol(char ch){ uint32_t v; switch(ch){
  case 'o': v=0x4A2E14; break; case 'b': v=0xE9C27C; break; case 'l': v=0xF8E4B8; break; case 's': v=0xC8944E; break; case 'e': v=0xCF9548; break; case 'E': v=0xA86F30; break; case 'n': v=0x1E1410; break; case 'w': v=0xFFFFFF; break; case 'c': v=0xC8372D; break; case 'y': v=0xFFD24A; break;
  case 'G': v=0x8F979F; break; case 'H': v=0xBAC1C7; break; case 'D': v=0x69717A; break; case 'O': v=0x30353B; break; case 'Y': v=0xD9291C; break; case 'Z': v=0xF2574A; break; case 'X': v=0xA5190F; break; case 'R': v=0xF2F6F8; break; case 'K': v=0x3E0B08; break; case 'm': v=0xF4F1EA; break; default: v=0xC9D6DE; }
  if(th->one){ int l=((v>>16)*30+(v>>8&255)*59+(v&255)*11)/255; v=mix(BG,FG,l<14&&mono()?14:l); } return v; }   // Mono and Night red: brightness only
static void spr(Cv& c,const Spr& s,int x,int y,int k,int32_t one=-1){ const char* p=s.px; for(int j=0;j<s.h;j++) for(int i=0;i<s.w;){ char ch=p[i+j*s.w]; int n=1; while(i+n<s.w&&p[i+n+j*s.w]==ch) n++; if(ch!='.') c.fillRect(x+i*k,y+j*k,n*k,k,K(c,one>=0?(uint32_t)one:pxCol(ch))); i+=n; } }

// ---- The dog -----------------------------------------------------------------
enum { NAKED, SWEATER, JACKET }; static int outfit(int t){ return t<0?JACKET:t<=5?SWEATER:NAKED; }
static void dogWalk(Cv& c,int x,int y,int k,const Wx& w,int f){ if(f) y+=k; spr(c,f?SP_WALK_B:SP_WALK_A,x,y,k); int o=outfit(w.t); if(o==SWEATER) spr(c,SP_WALK_SWEATER,x,y,k); else if(o==JACKET) spr(c,SP_WALK_JACKET,x,y,k); }
// ---- The big number ------------------------------------------------------------
// Minus and degree sign are drawn, because the number fonts have no degree sign and a tiny minus. Returns the width.
struct Num { Fnt* f; int h; }; static const Num N74={&D102,74}, N72={&Z0X,72}, N49={&Z0M,49}, N40={&D56,40}, N38={&Z0S,38};
static int num(Cv& c,int x,int y,int t,const Num& n,uint32_t ink,Al a=L,bool draw=true){
  int v=deg(t); char b[8]; sprintf(b,"%d",abs(v)); const int h=n.h,mw=v<0?h*26/100:0,mg=v<0?h*8/100+1:0,w=W(c,b,*n.f),r=(h*12+50)/100,rt=(h*5+50)/100,dg=h*4/100+1,W_=mw+mg+w+dg+2*r+1;
  if(!draw) return W_; if(a==C_) x-=(W_-(v<0?0:dg+r))/2; else if(a==R_) x-=W_;
  if(v<0) R(c,x,y-h/2-h*5/100,mw,h*11/100+1,ink); T(c,x+mw+mg,y,b,*n.f,ink); int cx=x+mw+mg+w+dg+r,cy=y-h+r; c.fillArc(cx,cy,r-rt,r,0,360,K(c,ink)); return W_; }
static const Num& numFit(Cv& c,int t,int w,std::initializer_list<const Num*> l){ const Num* q=nullptr; for(auto* n:l){ if(n==&N74&&abs(deg(t))>=100) continue; q=n; if(num(c,0,0,t,*n,0,L,false)<=w) break; } return *q; }
// ---- The bar -----------------------------------------------------------------
// The same bar as in every other app: 36 wide on the left when sideways, 30 high at the top when upright, with the clock. The icon is the weather outside now.
static void wxIco(Cv& c,float x,float y,float s,const Wx& w,uint32_t ink,uint32_t bg){ const uint32_t k=K(c,ink),b=K(c,bg); auto p=[&](float q){ return s*q/70; };
  auto sun=[&](float X,float Y,float r){ c.fillSmoothCircle(x+p(X),y+p(Y),p(r),k); for(int i=0;i<8;i++){ float a=i*.7854f,q=r*1.42f,e=r*1.85f; c.drawWideLine(x+p(X+cosf(a)*q),y+p(Y+sinf(a)*q),x+p(X+cosf(a)*e),y+p(Y+sinf(a)*e),p(2.6f),k); } };
  auto moon=[&](float X,float Y,float r){ c.fillSmoothCircle(x+p(X),y+p(Y),p(r),k); c.fillSmoothCircle(x+p(X+r*.52f),y+p(Y-r*.38f),p(r*.86f),b); };
  auto cloud=[&](float X,float Y,float g,uint32_t v){ c.fillSmoothCircle(x+p(X+15),y+p(Y+25),p(11+g),v); c.fillSmoothCircle(x+p(X+30),y+p(Y+17),p(15+g),v); c.fillSmoothCircle(x+p(X+45),y+p(Y+26),p(10+g),v); c.fillRect(x+p(X+15),y+p(Y+20),p(30),p(16+g),v); };
  if(w.c==WX_CLEAR){ if(w.night) moon(35,35,25); else sun(35,35,16); return; }
  if(w.c==WX_PARTLY){ if(w.night) moon(47,24,17); else sun(47,24,12); cloud(4,25,4,b); cloud(4,25,0,k); return; }
  if(w.c==WX_CLOUDY){ cloud(5,16,0,k); return; } cloud(5,4,0,k);
  if(w.c==WX_FOG){ for(int i=0;i<2;i++) c.drawWideLine(x+p(8+i*6),y+p(50+i*10),x+p(62-i*6),y+p(50+i*10),p(2.6f),k); return; }
  if(w.c==WX_STORM){ c.fillTriangle(x+p(38),y+p(44),x+p(24),y+p(58),x+p(36),y+p(58),k); c.fillTriangle(x+p(46),y+p(54),x+p(33),y+p(54),x+p(30),y+p(70),k); return; }
  for(int i=0;i<3;i++){ float X=19+i*16,Y=i==1?58:51; if(w.c==WX_SNOW) c.fillSmoothCircle(x+p(X),y+p(Y+2),p(4),k); else c.drawWideLine(x+p(X+2),y+p(Y-3),x+p(X-3),y+p(Y+(w.c==WX_RAIN?9:3)),p(2.8f),k); } }
static void degTxt(char* b,int t){ int v=deg(t); sprintf(b,"%s%d°",v<0?"−":"",abs(v)); }
static uint32_t barCol(){ return th->m[3]; }
static void frame(Cv& c,const Ui& u,const Wx& w,bool hl){ const uint32_t col=barCol(),k=on(col); char h[4],m[4],b[12]; hhmm(h,m,u);
  if(c.height()>c.width()){ R(c,0,0,PW,HD,col); R(c,0,HD,PW,2,mono()?BG:0x101418); wxIco(c,4,1,28,w,k,col); sprintf(b,"%s:%s",h,m); T(c,PR,22,b,F20,k,R_); return; }
  R(c,0,0,36,135,col); R(c,36,0,2,135,mono()?BG:0x101418); wxIco(c,4,5,28,w,k,col); T(c,18,106,h,D23,k,C_); T(c,18,127,m,D23,k,C_);
  if(hl){ degTxt(b,w.hi); T(c,18,54,b,F18,k,C_); R(c,9,59,18,1,k); degTxt(b,w.lo); T(c,18,76,b,F18,k,C_); } }

// ---- The landscape -------------------------------------------------------------
// In the colour of the temperature, with the real weather falling. Everything scrolls while the dog walks. x0,y0,x1,y1 is the free area, gy the ground.
struct Box { int x0,y0,x1,y1,gy; int w() const { return x1-x0; } };
static int skyLift(uint32_t bg){ return wlum(wink(bg))>.5?16:42; }
static uint32_t groundCol(const Wx& w){ const uint32_t bg=tempCol(w.t); return w.c==WX_SNOW?(th->one?mix(BG,FG,mono()?82:24):0xEEF4F8):th->one?mix(BG,FG,mono()?20:12):mix(bg,0x14181C,62); }
static uint32_t ginks(uint32_t v){ return th->one?wink(v):contrast(v,0xFFFFFF)>contrast(v,0x101418)?0xFFFFFF:0x101418; }   // the ground is dark in every theme, so its text does not follow the theme
static void scene(Cv& c,const Ui& u,const Wx& w,const Box& a){ const uint32_t bg=tempCol(w.t),hz=th->one?mix(bg,FG,mono()?0:6):mix(bg,0xFFFFFF,skyLift(bg)); const float t=u.ms/1000.f; const int H=a.gy-a.y0;
  for(int i=0;i<5;i++) R(c,a.x0,a.y0+H*i/5,a.w(),H/5+1,mix(bg,hz,i*25)); const uint32_t far=th->one?mix(BG,FG,9):mix(hz,bg,70),near=th->one?mix(BG,FG,14):mix(bg,0x101418,16);
  for(int x=a.x0;x<a.x1;x+=2){ int h=(int)(16+6*sinf((x+t*4)*.031f)+4*sinf((x+t*4)*.013f+2)),g=(int)(5+4*sinf((x+t*9)*.045f+1)+3*sinf((x+t*9)*.021f)); R(c,x,a.gy-h,2,h,far); R(c,x,a.gy-g,2,g,near); }
  R(c,a.x0,a.gy,a.w(),a.y1-a.gy,groundCol(w)); }
static void tufts(Cv& c,const Ui& u,const Wx& w,const Box& a){ const uint32_t bg=tempCol(w.t),gr=groundCol(w),v=mix(gr,th->one&&w.c!=WX_SNOW?FG:bg,45); const int W_=a.w()+20; for(int i=0;i<8;i++){ int x=a.x0-10+(int)fmodf(i*37+W_*2-fmodf(u.ms*.026f,W_),W_); if(x>=a.x0) R(c,x,a.gy+2+(i%2)*3,6,2,v); } }
static void fall(Cv& c,const Ui& u,const Wx& w,const Box& a){ const int WI=a.w(),H=a.gy-a.y0; const float t=u.ms/1000.f; const uint32_t bg=tempCol(w.t);
  if(w.c==WX_SNOW) for(int i=0;i<30;i++){ uint32_t q=rnd(i*131+9); int y=(int)fmodf((q>>8)%H+t*(14+i%3*7),H),x=(q%WI+(int)(sinf(t+i)*4)+WI)%WI,s=i%3?2:4; R(c,a.x0+(x&~1),a.y0+(y&~1),s,s,mix(bg,th->one?FG:0xFFFFFF,62)); }
  if(w.c==WX_DRIZZLE||w.c==WX_RAIN||w.c==WX_STORM){ int n=w.c==WX_DRIZZLE?16:34; uint32_t k=th->one?mix(BG,FG,60):mix(bg,contrast(bg,0x1B4F9C)>contrast(bg,0xDDF1FF)?0x1B4F9C:0xDDF1FF,75); for(int i=0;i<n;i++){ uint32_t q=rnd(i*77+5); int y=(int)fmodf((q>>8)%H+t*(90+i%3*20),H),x=(q%(WI+20)-y/4+WI*2)%WI; R(c,a.x0+(x&~1),a.y0+(y&~1),2,6,k); } } }
static void walk(Cv& c,int x,int gy,const Ui& u,const Wx& w){ dogWalk(c,x,gy-54,2,w,u.ms/220&1); }   // feet on gy
static int hourAt(const Ui& u,int i){ return H12(u,(u.now.tm_hour+i)%24); }
// One hour in its own colour: the hour above, its temperature below.
static void cell(Cv& c,const Ui& u,const Wx& w,int i,int x,int y,int wd,int h){ const int t=w.next[i]; const uint32_t v=chip(t),q=wink(v); char b[8]; R(c,x,y,wd,h,v); sprintf(b,"%d",hourAt(u,i+1)); T(c,x+wd/2,y+14,b,F16,q,C_); degTxt(b,t); Tfit(c,x+wd/2+1,y+h-3,b,wd-1,{&F20,&F18,&F16},q,C_); }
static void strip(Cv& c,const Ui& u,const Wx& w,int x0,int x1,int y,int h,int n){ const uint32_t e=mono()?BG:0x101418; R(c,x0,y-2,x1-x0,h+2,e); for(int i=0;i<n;i++){ int a=x0+(x1-x0)*i/n+(i?1:0),z=x0+(x1-x0)*(i+1)/n; cell(c,u,w,i,a,y,z-a,h); } }

static void sky(Cv& c,const Ui& u,const Wx& w,int x,int y){ const float t=u.ms/1000.f; const int dx=(int)(sinf(t*.3f)*4)&~1; const bool dark=w.c==WX_STORM||w.c==WX_RAIN||w.c==WX_DRIZZLE; const Spr& lum_=w.night?SP_MOON:SP_SUN;
  if(w.c==WX_CLEAR) spr(c,lum_,x+10,y,2,w.night||band(w.t)!=5||th->one?-1:0xFFF6D0); if(w.c==WX_PARTLY) spr(c,lum_,x+22,y-2,2);
  auto cloud=[&](int X,int Y){ if(dark&&!th->one){ spr(c,SP_CLOUD,X,Y,2,0x7D8893); } else if(th->one&&dark) spr(c,SP_CLOUD,X,Y,2,mix(BG,FG,45)); else spr(c,SP_CLOUD,X,Y,2); };
  if(w.c!=WX_CLEAR){ if(w.c!=WX_PARTLY) cloud(x+30-dx,y-2); cloud(x+dx,y+10); } if(w.c==WX_STORM) spr(c,SP_BOLT,x+20+dx,y+28,2); }

// ---- A. Strip --------------------------------------------------------------------
// The hours are a strip of colours, the dog walks on top of it.
static void a1(Cv& c,const Ui& u,const Wx& w){ const uint32_t ink=wink(tempCol(w.t)); const Box a{38,0,240,96,88}; scene(c,u,w,a); sky(c,u,w,44,5); tufts(c,u,w,a); fall(c,u,w,a);
  Tfit(c,234,21,wxText(w),134,{&F20,&F18},ink,R_); num(c,236,78,w.t,numFit(c,w.t,125,{&N49}),ink,R_); walk(c,42,91,u,w); strip(c,u,w,38,240,98,37,6); frame(c,u,w,true); }
static void p_a1(Cv& c,const Ui& u,const Wx& w){ const uint32_t ink=wink(tempCol(w.t)); const Box a{0,32,PW,200,191}; scene(c,u,w,a); tufts(c,u,w,a); fall(c,u,w,a);
  num(c,PC,112,w.t,numFit(c,w.t,131,{&N74,&N72,&N49}),ink,C_); Tfit(c,PC,133,wxText(w),PT,{&F20,&F18},ink,C_); walk(c,33,194,u,w); strip(c,u,w,0,PW,202,38,4); frame(c,u,w,false); }

// ---- B. Hills --------------------------------------------------------------------
// The ground is the temperature of the coming hours: downhill is colder.
struct Hill { const Wx& w; int n,step,top,low,lo,hi; float x0,cw,q; Hill(const Wx& w_,int a,int z,int n_,int s,int t,int l):w(w_),n(n_),step(s),top(t),low(l),lo(99),hi(-99),x0(a),cw((z-a)/(float)n_){ for(int i=0;i<n;i++){ lo=std::min(lo,at(i)); hi=std::max(hi,at(i)); } q=std::min(4.f,(low-top)/(float)std::max(1,hi-lo)); }
  int at(int i) const { return i?(int)w.next[i*step-1]:(int)w.t; }
  int y(float x) const { float f=(x-x0)/cw-.5f; if(f<0) f=0; if(f>n-1) f=n-1; const int i=(int)f; float p=f-i; p=p*p*(3-2*p); const float a=at(i),b=at(std::min(i+1,n-1)); return low-(int)((a+(b-a)*p-lo)*q+.5f); } };
static void hills(Cv& c,const Ui& u,const Hill& h,int y1){ const uint32_t bg=tempCol(h.w.t),gr=groundCol(h.w),g=ginks(gr),edge=mix(gr,th->one?g:bg,45); for(int x=(int)h.x0;x<c.width();x+=2){ const int y=h.y(x+1)&~1; R(c,x,y,2,y1-y,gr); R(c,x,y,2,2,edge); }
  for(int i=0;i<h.n;i++){ const int x=(int)(h.x0+h.cw*(i+.5f)); char b[8]; degTxt(b,h.at(i)); Tfit(c,x+1,y1-17,b,(int)h.cw-1,{&F20,&F18,&F16},g,C_); if(i) sprintf(b,"%d",hourAt(u,i*h.step)); else strcpy(b,TR("nu","now","teraz")); T(c,x,y1-3,b,F16,th->one?g:mix(gr,g,72),C_); } }
static void a2(Cv& c,const Ui& u,const Wx& w){ const uint32_t ink=wink(tempCol(w.t)); const Box a{38,0,240,135,96}; const Hill h(w,38,240,6,2,78,97); scene(c,u,w,a); sky(c,u,w,44,4); fall(c,u,w,a); hills(c,u,h,135);
  Tfit(c,234,20,wxText(w),134,{&F20,&F18},ink,R_); num(c,236,76,w.t,numFit(c,w.t,125,{&N49}),ink,R_); walk(c,40,h.y(74)+1,u,w); frame(c,u,w,true); }
static void p_a2(Cv& c,const Ui& u,const Wx& w){ const uint32_t ink=wink(tempCol(w.t)); const Box a{0,32,PW,240,196}; const Hill h(w,0,PW,4,2,185,201); scene(c,u,w,a); fall(c,u,w,a); hills(c,u,h,240);
  num(c,PC,112,w.t,numFit(c,w.t,131,{&N74,&N72,&N49}),ink,C_); Tfit(c,PC,133,wxText(w),PT,{&F20,&F18},ink,C_); walk(c,4,h.y(38)+2,u,w); frame(c,u,w,false); }

// ---- C. Column -------------------------------------------------------------------
// The hours are a second bar, opposite the first one.
static void column(Cv& c,const Ui& u,const Wx& w,int x0,int x1,int y0,int y1,int n){ const uint32_t e=mono()?BG:0x101418; R(c,x0-2,y0-(y0?2:0),x1-x0+2,y1-y0+2,e); for(int i=0;i<n;i++){ const int a=y0+(y1-y0)*i/n+(i?1:0),z=y0+(y1-y0)*(i+1)/n,b=(a+z)/2+7,t=w.next[i]; const uint32_t v=chip(t),q=wink(v); char s[8]; R(c,x0,a,x1-x0,z-a,v); sprintf(s,"%d",hourAt(u,i+1)); T(c,x0+3,b-1,s,F16,q); degTxt(s,t); Tfit(c,x1-2,b,s,x1-x0-20,{&F20,&F18,&F16},q,R_); } }
static void a3(Cv& c,const Ui& u,const Wx& w){ const uint32_t ink=wink(tempCol(w.t)); const Box a{38,0,186,135,107}; scene(c,u,w,a); tufts(c,u,w,a); fall(c,u,w,a);
  num(c,45,57,w.t,numFit(c,w.t,140,{&N49}),ink); walk(c,115,110,u,w); Tfit(c,112,131,wxText(w),142,{&F20,&F18},ginks(groundCol(w)),C_); column(c,u,w,188,240,0,135,5); frame(c,u,w,true); }
static void p_a3(Cv& c,const Ui& u,const Wx& w){ const uint32_t ink=wink(tempCol(w.t)); const Box a{0,32,PW,240,226}; scene(c,u,w,a); tufts(c,u,w,a); fall(c,u,w,a);
  num(c,PC,112,w.t,numFit(c,w.t,131,{&N74,&N72,&N49}),ink,C_); Tfit(c,PC,133,wxText(w),PT,{&F20,&F18},ink,C_); walk(c,6,230,u,w); column(c,u,w,83,PW,142,240,4); frame(c,u,w,false); }

// ---- D. Big number -----------------------------------------------------------------
// As much number as fits; dog and hours share the rest.
static void a4(Cv& c,const Ui& u,const Wx& w){ const uint32_t ink=wink(tempCol(w.t)); const Box a{38,0,240,135,127}; scene(c,u,w,a); tufts(c,u,w,a); fall(c,u,w,a);
  num(c,236,76,w.t,numFit(c,w.t,196,{&N74,&N72,&N49}),ink,R_); Tfit(c,236,93,wxText(w),122,{&F20,&F18,&F16},ink,R_); walk(c,41,131,u,w); strip(c,u,w,114,240,98,37,4); R(c,112,96,2,39,mono()?BG:0x101418); frame(c,u,w,true); }
static void p_a4(Cv& c,const Ui& u,const Wx& w){ const uint32_t ink=wink(tempCol(w.t)); const Box a{0,71,PW,240,209}; scene(c,u,w,a); tufts(c,u,w,a); fall(c,u,w,a);
  num(c,PC,148,w.t,numFit(c,w.t,131,{&N74,&N72,&N49}),ink,C_); walk(c,33,212,u,w); Tfit(c,PC,234,wxText(w),PT,{&F20,&F18},ginks(groundCol(w)),C_); strip(c,u,w,0,PW,32,37,4); R(c,0,69,PW,2,mono()?BG:0x101418); frame(c,u,w,false); }

enum { DESIGNS=4 };
static void wxDraw(Cv& c,int d,const Ui& u,const Wx& w){ setTheme(&THEMES[u.theme%THEME_COUNT]); zf=0; static void (*const f[DESIGNS][2])(Cv&,const Ui&,const Wx&)={{a1,p_a1},{a2,p_a2},{a3,p_a3},{a4,p_a4}}; f[d][c.height()>c.width()](c,u,w); }
