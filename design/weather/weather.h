// Prototype of the weather app: five designs, each sideways and upright. Included after ui.cpp, so it uses the same fonts, themes and helpers.
#pragma once
#include "sprites.h"
#include <algorithm>
enum { WX_CLEAR, WX_PARTLY, WX_CLOUDY, WX_FOG, WX_DRIZZLE, WX_RAIN, WX_SNOW, WX_STORM };
struct Wx { int8_t t; uint8_t c; bool night; int8_t hi,lo; int8_t next[8]; };   // everything in degrees C; the screen converts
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
  case 'o': v=0x4A2E14; break; case 'b': v=0xE9C27C; break; case 'l': v=0xF8E4B8; break; case 's': v=0xC8944E; break; case 'e': v=0xCF9548; break; case 'E': v=0xA86F30; break; case 'n': v=0x1E1410; break; case 'g': v=0x6B5A54; break; case 'w': v=0xFFFFFF; break; case 't': v=0xF07A8C; break; case 'c': v=0xC8372D; break; case 'y': v=0xFFD24A; break;
  case 'G': v=0x8F979F; break; case 'H': v=0xBAC1C7; break; case 'D': v=0x69717A; break; case 'O': v=0x30353B; break; case 'Y': v=0xFFD400; break; case 'Z': v=0xFFEC5C; break; case 'X': v=0xD69A00; break; case 'R': v=0xF2F6F8; break; case 'K': v=0x4A3200; break; case 'm': v=0xF4F1EA; break; default: v=0xC9D6DE; }
  if(th->one){ int l=((v>>16)*30+(v>>8&255)*59+(v&255)*11)/255; v=mix(BG,FG,l<14&&mono()?14:l); } return v; }   // Mono and Night red: brightness only
static void spr(Cv& c,const Spr& s,int x,int y,int k,int32_t one=-1){ const char* p=s.px; for(int j=0;j<s.h;j++) for(int i=0;i<s.w;){ char ch=p[i+j*s.w]; int n=1; while(i+n<s.w&&p[i+n+j*s.w]==ch) n++; if(ch!='.') c.fillRect(x+i*k,y+j*k,n*k,k,K(c,one>=0?(uint32_t)one:pxCol(ch))); i+=n; } }

// ---- The dog -----------------------------------------------------------------
enum { NAKED, SWEATER, JACKET }; static int outfit(int t){ return t<0?JACKET:t<=5?SWEATER:NAKED; }
static bool pant(const Wx& x){ return x.t>=18&&x.c!=WX_STORM; }                // tongue out when it is warm
static void dogSit(Cv& c,int x,int y,int k,const Wx& w){ spr(c,SP_SIT,x,y,k); int o=outfit(w.t); if(o==SWEATER) spr(c,SP_SIT_SWEATER,x,y,k); else if(o==JACKET) spr(c,SP_SIT_JACKET,x,y,k); else if(pant(w)) spr(c,SP_SIT_TONGUE,x,y,k); }
static void dogWalk(Cv& c,int x,int y,int k,const Wx& w,int f){ if(f) y+=k; spr(c,f?SP_WALK_B:SP_WALK_A,x,y,k); int o=outfit(w.t); if(o==SWEATER) spr(c,SP_WALK_SWEATER,x,y,k); else if(o==JACKET) spr(c,SP_WALK_JACKET,x,y,k); }
static void dogHead(Cv& c,int x,int y,int k,const Wx& w){ int o=outfit(w.t); spr(c,SP_CHEST,x,y+23*k,k); if(o==SWEATER) spr(c,SP_CHEST_SWEATER,x,y+23*k,k); if(o==JACKET) spr(c,SP_CHEST_JACKET,x,y+23*k,k); spr(c,SP_HEAD,x,y,k); if(o==NAKED&&pant(w)) spr(c,SP_HEAD_TONGUE,x,y,k); }

// ---- The big number ------------------------------------------------------------
// Minus and degree sign are drawn, because the number fonts have no degree sign and a tiny minus. Returns the width.
struct Num { Fnt* f; int h; }; static const Num N74={&D102,74}, N72={&Z0X,72}, N49={&Z0M,49}, N40={&D56,40}, N38={&Z0S,38};
static int num(Cv& c,int x,int y,int t,const Num& n,uint32_t ink,Al a=L,bool draw=true){
  int v=deg(t); char b[8]; sprintf(b,"%d",abs(v)); const int h=n.h,mw=v<0?h*26/100:0,mg=v<0?h*8/100+1:0,w=W(c,b,*n.f),r=(h*12+50)/100,rt=(h*5+50)/100,dg=h*4/100+1,W_=mw+mg+w+dg+2*r+1;
  if(!draw) return W_; if(a==C_) x-=(W_-(v<0?0:dg+r))/2; else if(a==R_) x-=W_;
  if(v<0) R(c,x,y-h/2-h*5/100,mw,h*11/100+1,ink); T(c,x+mw+mg,y,b,*n.f,ink); int cx=x+mw+mg+w+dg+r,cy=y-h+r; c.fillArc(cx,cy,r-rt,r,0,360,K(c,ink)); return W_; }
static const Num& numFit(Cv& c,int t,int w,std::initializer_list<const Num*> l){ const Num* q=nullptr; for(auto* n:l){ if(n==&N74&&abs(deg(t))>=100) continue; q=n; if(num(c,0,0,t,*n,0,L,false)<=w) break; } return *q; }
static void clockTxt(Cv& c,int x,int y,const Ui& u,uint32_t ink,Al a=R_){ char h[4],m[4],b[8]; hhmm(h,m,u); sprintf(b,"%s:%s",h,m); T(c,x,y,b,F20,ink,a); }
static void hilo(Cv& c,int x,int y,int lh,const Wx& w,uint32_t ink){ char b[12]; for(int i=0;i<2;i++){ int v=deg(i?w.lo:w.hi),Y=y+i*lh; if(i) c.fillTriangle(x,Y-10,x+8,Y-10,x+4,Y-3,K(c,ink)); else c.fillTriangle(x,Y-3,x+8,Y-3,x+4,Y-10,K(c,ink)); sprintf(b,"%s%d°",v<0?"−":"",abs(v)); T(c,x+12,Y,b,F20,ink); } }

// ---- 1. Plain ------------------------------------------------------------------
static void d1(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg),fl=mix(bg,ink,mono()?16:14); c.fillScreen(K(c,bg)); R(c,0,111,240,24,fl);
  num(c,8,92,w.t,numFit(c,w.t,146,{&N74,&N72,&N49}),ink); T(c,10,129,wxText(w),F25,ink); clockTxt(c,232,24,u,ink); dogSit(c,150,33,3,w); }
static void p_d1(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg),fl=mix(bg,ink,mono()?16:14); c.fillScreen(K(c,bg)); R(c,0,216,PW,24,fl);
  clockTxt(c,PC,22,u,ink,C_); num(c,PC,106,w.t,numFit(c,w.t,131,{&N74,&N72,&N49}),ink,C_); Tfit(c,PC,133,wxText(w),PT,{&F25,&F20},ink,C_); dogSit(c,24,144,3,w); }

// ---- 2. Walk -------------------------------------------------------------------
// A small landscape in the colour of the temperature, with the real weather falling on it. Everything scrolls while the dog walks.
static int skyLift(uint32_t bg){ return wlum(wink(bg))>.5?16:42; }
static uint32_t groundCol(const Wx& w){ const uint32_t bg=tempCol(w.t); return w.c==WX_SNOW?(th->one?mix(BG,FG,mono()?82:24):0xEEF4F8):th->one?mix(BG,FG,mono()?20:12):mix(bg,0x14181C,62); }
static uint32_t ginks(uint32_t v){ return th->one?wink(v):contrast(v,0xFFFFFF)>contrast(v,0x101418)?0xFFFFFF:0x101418; }   // the ground is dark in every theme, so its text does not follow the theme
static void scene(Cv& c,const Ui& u,const Wx& w,int gy,bool snowy){ const int WI=c.width(),H=c.height(); const uint32_t bg=tempCol(w.t),ink=wink(bg),hz=th->one?mix(bg,FG,mono()?0:6):mix(bg,0xFFFFFF,skyLift(bg)); const float t=u.ms/1000.f;
  for(int i=0;i<5;i++) R(c,0,gy*i/5,WI,gy/5+1,mix(bg,hz,i*25)); const bool wet=w.c==WX_DRIZZLE||w.c==WX_RAIN||w.c==WX_STORM; (void)ink;
  const uint32_t far=mix(hz,th->one?BG:bg,th->one?0:70),far2=th->one?mix(BG,FG,14):mix(bg,0x101418,16); for(int x=0;x<WI;x+=2){ int h=(int)(10+6*sinf((x+t*4)*.031f)+4*sinf((x+t*4)*.013f+2)); R(c,x,gy-h-6,2,h+6,th->one?mix(BG,FG,9):far); int g=(int)(5+4*sinf((x+t*9)*.045f+1)+3*sinf((x+t*9)*.021f)); R(c,x,gy-g,2,g,far2); }
  const uint32_t gr=groundCol(w); R(c,0,gy,WI,H-gy,gr); const uint32_t tuft=snowy?mix(gr,bg,45):mix(gr,th->one?FG:bg,45); for(int i=0;i<9;i++){ int x=(int)fmodf(i*37+WI*4-fmodf(t*26,WI+20),WI+20)-10; R(c,x,gy+2+(i%2)*4,6,2,tuft); }
  (void)wet; }
static void fall(Cv& c,const Ui& u,const Wx& w,int gy){ const int WI=c.width(); const float t=u.ms/1000.f; const uint32_t bg=tempCol(w.t);
  if(w.c==WX_SNOW) for(int i=0;i<34;i++){ uint32_t q=rnd(i*131+9); int y=(int)fmodf((q>>8)%gy+t*(14+i%3*7),gy),x=(q%WI+(int)(sinf(t+i)*4)+WI)%WI,s=i%3?2:4; R(c,x&~1,y&~1,s,s,th->one?FG:0xFFFFFF); }
  if(w.c==WX_DRIZZLE||w.c==WX_RAIN||w.c==WX_STORM){ int n=w.c==WX_DRIZZLE?16:34; uint32_t k=th->one?mix(BG,FG,60):mix(bg,contrast(bg,0x1B4F9C)>contrast(bg,0xDDF1FF)?0x1B4F9C:0xDDF1FF,75); for(int i=0;i<n;i++){ uint32_t q=rnd(i*77+5); int y=(int)fmodf((q>>8)%gy+t*(90+i%3*20),gy),x=(q%(WI+20)-y/4+WI*2)%WI; R(c,x&~1,y&~1,2,6,k); } } }
static void sky(Cv& c,const Ui& u,const Wx& w,int x,int y){ const float t=u.ms/1000.f; const int dx=(int)(sinf(t*.3f)*4)&~1; const bool dark=w.c==WX_STORM||w.c==WX_RAIN||w.c==WX_DRIZZLE; const Spr& lum_=w.night?SP_MOON:SP_SUN;
  if(w.c==WX_CLEAR) spr(c,lum_,x+10,y,2,w.night||band(w.t)!=5||th->one?-1:0xFFF6D0); if(w.c==WX_PARTLY) spr(c,lum_,x+22,y-2,2);
  auto cloud=[&](int X,int Y){ if(dark&&!th->one){ spr(c,SP_CLOUD,X,Y,2,0x7D8893); } else if(th->one&&dark) spr(c,SP_CLOUD,X,Y,2,mix(BG,FG,45)); else spr(c,SP_CLOUD,X,Y,2); };
  if(w.c!=WX_CLEAR){ if(w.c!=WX_PARTLY) cloud(x+30-dx,y-2); cloud(x+dx,y+10); } if(w.c==WX_STORM) spr(c,SP_BOLT,x+20+dx,y+28,2); }
static void d2(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg); const bool snowy=w.c==WX_SNOW; const int gy=110; scene(c,u,w,gy,snowy); sky(c,u,w,10,10); fall(c,u,w,gy);
  num(c,234,84,w.t,numFit(c,w.t,150,{&N74,&N72,&N49}),ink,R_); dogWalk(c,12,gy+4-58,2,w,u.ms/220&1); const uint32_t gr=groundCol(w),gi=ginks(gr); T(c,232,130,wxText(w),F20,gi,R_); clockTxt(c,8,130,u,gi,L); }
static void p_d2(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg); const bool snowy=w.c==WX_SNOW; const int gy=208; scene(c,u,w,gy,snowy); sky(c,u,w,8,8); fall(c,u,w,gy);
  clockTxt(c,PR,22,u,ink); num(c,PC,122,w.t,numFit(c,w.t,131,{&N74,&N72,&N49}),ink,C_); dogWalk(c,33,gy+4-58,2,w,u.ms/220&1); const uint32_t gr=groundCol(w); Tfit(c,PC,231,wxText(w),PT,{&F25,&F20},ginks(gr),C_); }

// ---- 3. Tower ------------------------------------------------------------------
// One block per band of temperature, so the warmer it is the higher the dog sits.
static void tower(Cv& c,const Wx& w,int x,int wd,int base,int bh,int k){ const int n=band(w.t)+1; const uint32_t bg=tempCol(w.t),edge=wink(bg); static const int8_t mid[BANDS]={-14,-5,3,9,15,21,27,34};
  R(c,x-2,base-n*bh-2,wd+4,n*bh+2,edge); for(int i=0;i<n;i++){ int y=base-(i+1)*bh; R(c,x,y,wd,bh-1,chip(mid[i])); R(c,x,y,wd,2,mix(chip(mid[i]),0xFFFFFF,th->one?0:35)); } dogSit(c,x+(wd-23*k)/2-k/2,base-n*bh-2-30*k+k,k,w); }
static void d3(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg); c.fillScreen(K(c,bg)); num(c,8,84,w.t,numFit(c,w.t,150,{&N74,&N72,&N49}),ink); Tfit(c,10,123,wxText(w),116,{&F25,&F20},ink); tower(c,w,178,48,135,8,2); clockTxt(c,170,123,u,ink); }
static void p_d3(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg); c.fillScreen(K(c,bg)); const Num& n=numFit(c,w.t,131,{&N74,&N72,&N49}); num(c,std::min<int>(PX,PW-2-num(c,0,0,w.t,n,0,L,false)),95,w.t,n,ink,L); clockTxt(c,PX,18,u,ink,L); R(c,0,212,PW,28,ink); Tfit(c,PC,233,wxText(w),PT,{&F25,&F20},wink(ink)==ink?bg:bg,C_); tower(c,w,72,48,212,7,2); hilo(c,PX,184,20,w,ink); }

// ---- 4. Close-up -----------------------------------------------------------------
static void d4(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg),disc=mix(bg,ink,mono()?12:10); const Num& n=numFit(c,w.t,154,{&N74,&N72,&N49}); const int x=std::max(120,8+num(c,0,0,w.t,n,0,L,false)); c.fillScreen(K(c,bg)); R(c,x+62,0,240,135,disc); c.fillSmoothCircle(x+64,76,74,K(c,disc)); dogHead(c,x,11,4,w);
  num(c,6,86,w.t,n,ink); Tfit(c,9,119,wxText(w),x-14,{&F25,&F20,&F18},ink); }
static void p_d4(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg); c.fillScreen(K(c,bg)); c.fillSmoothCircle(PC,196,80,K(c,mix(bg,ink,mono()?12:10))); dogHead(c,4,118,4,w); num(c,PC,82,w.t,numFit(c,w.t,131,{&N74,&N72,&N49}),ink,C_); Tfit(c,PC,108,wxText(w),PT,{&F25,&F20},ink,C_); }

// ---- 5. Next hours ---------------------------------------------------------------
static void hours(Cv& c,const Ui& u,const Wx& w,int y,int h,int n){ const int WI=c.width(); const uint32_t bg=tempCol(w.t),ink=wink(bg); R(c,0,y-2,WI,h+2,ink); for(int i=0;i<n;i++){ int x=WI*i/n,x2=WI*(i+1)/n,t=w.next[i]; uint32_t k=chip(t),q=wink(k); R(c,x+(i?1:0),y,x2-x-(i?1:0),h,k); char b[8]; int v=deg(t); sprintf(b,"%s%d°",v<0?"−":"",abs(v)); Tfit(c,(x+x2)/2+1,y+h-5,b,x2-x-1,{&F20,&F18,&F16},q,C_); sprintf(b,"%d",H12(u,(u.now.tm_hour+1+i)%24)); T(c,(x+x2)/2,y+13,b,F16,q,C_); } }
static const Num& h5(Cv& c,const Wx& w){ return numFit(c,w.t,abs(deg(w.t))>=100?110:150,{&N74,&N72,&N49}); }   // leaves room for the text next to it
static void d5(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg); c.fillScreen(K(c,bg)); hours(c,u,w,99,36,8); num(c,7,86,w.t,h5(c,w),ink); { const int e=12+num(c,0,0,w.t,h5(c,w),0,L,false); Tfit(c,233,24,wxText(w),233-e,{&F25,&F20,&F18,&F16},ink,R_); } dogSit(c,172,39,2,w); }
static void p_d5(Cv& c,const Ui& u,const Wx& w){ const uint32_t bg=tempCol(w.t),ink=wink(bg); c.fillScreen(K(c,bg)); hours(c,u,w,202,38,4); Tfit(c,PC,24,wxText(w),PT,{&F25,&F20},ink,C_); num(c,PC,108,w.t,numFit(c,w.t,131,{&N74,&N72,&N49}),ink,C_); hilo(c,PX,170,22,w,ink); dogSit(c,60,142,2,w); }

static void wxDraw(Cv& c,int d,const Ui& u,const Wx& w){ const bool tall=c.height()>c.width(); setTheme(&THEMES[u.theme%THEME_COUNT]); zf=0;
  switch(d){ case 0: tall?p_d1(c,u,w):d1(c,u,w); break; case 1: tall?p_d2(c,u,w):d2(c,u,w); break; case 2: tall?p_d3(c,u,w):d3(c,u,w); break; case 3: tall?p_d4(c,u,w):d4(c,u,w); break; default: tall?p_d5(c,u,w):d5(c,u,w); } }
