// Het weer, liggend en staand. Hoort bij ui.cpp en wordt alleen daar ingevoegd.
// Een hond loopt door een landschap in de kleur van de temperatuur, boven een strook met de komende uren. Zijn kleren volgen de afgeronde temperatuur in °C.
#pragma once

// ---- Plaatjes ------------------------------------------------------------------
// Een teken is een beeldpunt, zie pxCol(). Vacht: o rand, b basis, l licht, s schaduw, e oor, E schaduw van het oor, n zwart, w glans, c halsband, y penning.
// Trui: G basis, H licht, D donker, O rand. Jas: Y basis, Z licht, X donker, R reflecterend, K rand. De kleren gaan over de hond heen.
struct Spr { uint8_t w,h; const char* px; };
static const Spr SP_WALK_A={34,29,
  "......................ooooo......."
  "....................oobbbbbo......"
  "...................obbbbbbbbo....."
  "...................obbbbbbbbbo...."
  "..................ooobbbbbwnbo...."
  ".................oeeeobbbbnnbooo.."
  "oo...............oeeeobbbbbbbllnn."
  "obo.............oeeeEobbbbbllllnno"
  "obbo............oeeeEobbbblllllllo"
  ".obbo...........oeeEEobbbbllooooo."
  ".obbbo..........oeEEobbbbbllllo..."
  "..obbbo..........ooobcbbbboooo...."
  "...obbbboooooooooobbbcccbbo......."
  "....obbbbbbbbbbbbbbbbbccyco......."
  ".....obbbbbbbbbbbbbbbbbbbbbo......"
  ".....obbbbbbbbbbbbbbbbbbbbbo......"
  ".....obbbbbbbbbbbbbbbbbbllbo......"
  ".....obbbbbbbbbbbbbbbbbbllbo......"
  ".....obbbbbbbbbbbbbbbbbbllbo......"
  ".....obbbbbbbbbbbbbbsbbblbbo......"
  ".....obbbbbbsssssssssbbbbbo......."
  ".....obbbbbsoooooooosbbbbbo......."
  "....obbbbbsso......obbbbbso......."
  "....obbbbosso......obbbbosso......"
  "...obbbbo.osso....obbbbo.osso....."
  "...obbbo...osso...obbbo...osso...."
  "...obbbo...osso...obbbo...osso...."
  "...ollbbo..olsso..ollbbo..olsso..."
  "...oooooo..ooooo..oooooo..ooooo..."};
static const Spr SP_WALK_B={34,29,
  "......................ooooo......."
  "....................oobbbbbo......"
  "...................obbbbbbbbo....."
  "...................obbbbbbbbbo...."
  "..................ooobbbbbwnbo...."
  ".................oeeeobbbbnnbooo.."
  "oo...............oeeeobbbbbbbllnn."
  "obo.............oeeeEobbbbbllllnno"
  "obbo............oeeeEobbbblllllllo"
  ".obbo...........oeeEEobbbbllooooo."
  ".obbbo..........oeEEobbbbbllllo..."
  "..obbbo..........ooobcbbbboooo...."
  "...obbbboooooooooobbbcccbbo......."
  "....obbbbbbbbbbbbbbbbbccyco......."
  ".....obbbbbbbbbbbbbbbbbbbbbo......"
  ".....obbbbbbbbbbbbbbbbbbbbbo......"
  ".....obbbbbbbbbbbbbbbbbbllbo......"
  ".....obbbbbbbbbbbbbbbbbbllbo......"
  ".....obbbbbbbbbbbbbbbbbbllbo......"
  ".....obbbbbbbbbbbbbbsbbblbbo......"
  ".....obbbbbbsssssssssbbbbbo......."
  ".....obbbbbsoooooooosbbbbbo......."
  ".....osbbbso.......osbbbbo........"
  "......obbbso.......osbbbo........."
  "......obbbso........obbbo........."
  "......osbbo.........obbbo........."
  "......osbbo.........obbbo........."
  "......ollbbo........ollbbo........"
  "......oooooo........oooooo........"};
static const Spr SP_WALK_SWEATER={34,29,
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".........OOOOOOOOOOO.............."
  "........OHDGGGGGGGGGHOO..........."
  "........ODHGGDGGGDGGGHDHDHO......."
  "........OHDGGGGGGGGGGGHHHGO......."
  "........ODHGDGGGDGGGDGGGDGO......."
  "........OHDGGGGGGGGGGGGGGGO......."
  "........ODHGGDGGGDGGGDGGGDO......."
  "........OHDGGGGGGGGGGGGGGGO......."
  "........OODDDDDDDDDDDGGGGO........"
  "..........OOOOOOOOOODGGGGO........"
  "...................OHDHDHO........"
  "...................OOOOOOO........"
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."};
static const Spr SP_WALK_JACKET={34,29,
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".................................."
  ".........KKKKKKKKKKKK............."
  "........KZZZXZZZXZZZXHHKy........."
  ".......KYYYYXYYYXYYYXYHHHHK......."
  ".......KYYYYXYYYXYYYXYYYXYK......."
  ".......KYYYYXYYYXYYYXYYYXYK......."
  ".......KYYYYXYYYXYYYXYYYXYK......."
  ".......KYYYYXYYYXYYYXYYYXYK......."
  ".......KRRRRRRRRRRRRYYYYXYK......."
  ".......KXXXXXXXXXXXXYYYYXXK......."
  "........KKKKKKKKKKKKYYYYXK........"
  "...................KRRRRRK........"
  "...................KXXXXXK........"
  "...................KKKKKKK........"
  ".................................."
  ".................................."
  ".................................."
  ".................................."};
static const Spr SP_SUN={14,15,
  "......yy......"
  "......yy......"
  ".y....yy....y."
  "..y........y.."
  "....yyyyyy...."
  "...yywwyyyy..."
  "...ywyyyyyy..."
  "yy.ywyyyyyy.yy"
  "yy.yyyyyyyy.yy"
  "...yyyyyyyy..."
  "....yyyyyy...."
  "..y........y.."
  ".y....yy....y."
  "......yy......"
  "......yy......"};
static const Spr SP_MOON={10,11,
  "....mmmm.."
  "..mmm....."
  ".mmm......"
  ".mmm......"
  "mmm......."
  "mmm......."
  "mmmm......"
  ".mmmm...m."
  ".mmmmmmmm."
  "..mmmmmm.."
  "....mm...."};
static const Spr SP_CLOUD={22,9,
  "........wwww.........."
  ".......wwwwwwww......."
  "...www.wwwwwwwww......"
  "..wwwwwwwwwwwwwwwww..."
  ".wwwwwwwwwwwwwwwwwwww."
  "wwwwwwwwwwwwwwwwwwwwww"
  "wwwwwwwwwwwwwwwwwwwwww"
  ".vvvvvvvvvvvvvvvvvvvv."
  "..vvvvvvvvvvvvvvvvvv.."};
static const Spr SP_BOLT={6,9,
  "...yyy"
  "..yyy."
  ".yyy.."
  "yyyyyy"
  "..yyy."
  ".yyy.."
  ".yy..."
  "yy...."
  "y....."};

// ---- Kleuren -------------------------------------------------------------------
// Acht stappen, van onder de -10 tot vanaf 30 °C, voor elk thema apart gemengd.
enum { BANDS=8 }; static int band(int t){ static const int8_t e[BANDS-1]={-10,0,6,12,18,24,30}; int i=0; while(i<BANDS-1&&t>=e[i]) i++; return i; }
static const uint32_t RAMP[THEME_COUNT][BANDS]={
 {0x4E3FA8,0x2C5FC4,0x7CC4F2,0x6CCDBE,0x9BD46A,0xF2C230,0xFF9140,0xC2301C},   // Origineel
 {0x5320D6,0x2B4DF0,0x2BB4FF,0x2BE4D4,0x5CF58F,0xF6F36B,0xFF9A3D,0xFF3D7A},   // Neon
 {0x2C3587,0x1A5C9E,0x63B8EA,0x35D6C4,0x86E0A8,0xD6EB9A,0xF4BE76,0xFF7D66},   // Zee
 {0x47508A,0x33667F,0x93C6D2,0x7FC2A0,0xA4D65E,0xDCCB58,0xE3984A,0xA83F22},   // Bos
 {0x3E2C6B,0x5C3F8C,0xA395DA,0xCDA2C4,0xEDB592,0xFFC93C,0xFF7A1A,0xC22F0B},   // Vuur
 {0xB9B2EE,0x9FBBF2,0xAEDAF3,0xA9DFD2,0xC6E3A2,0xF6E088,0xF8BE82,0xF19C8C},   // Papier
 {0x0C0000,0x140302,0x1C0403,0x240604,0x2D0705,0x370906,0x420B07,0x4E0E09},   // Nachtrood: warmer is iets lichter, maar donker genoeg voor de nacht
 {0,0,0,0,0,0,0,0},                                                           // Zwart-wit: blijft zwart
 {0x6A4A9C,0x5A74DC,0x99B4FF,0x9AD0D0,0xBBD996,0xFFCC66,0xFF9A2E,0xE8674A}};  // LCARS
static int cel(int t){ return (int)lroundf(t/10.f); }   // tienden naar hele graden, zoals op het scherm
static bool mono(){ return th==&THEMES[7]; }
static uint32_t tempCol(int t){ return RAMP[th-THEMES][band(cel(t))]; }
static uint32_t chip(int t){ static const uint8_t g[BANDS]={18,24,30,38,46,56,68,82}; return th->one?mix(BG,FG,g[band(cel(t))]):tempCol(t); }   // voor kleuren naast elkaar; Zwart-wit en Nachtrood verschillen daar in helderheid
static float wlum(uint32_t v){ float o=0; static const float f[3]={.0722f,.7152f,.2126f}; for(int k=0;k<3;k++){ float q=(v>>k*8&255)/255.f; o+=f[k]*(q<=.04045f?q/12.92f:powf((q+.055f)/1.055f,2.4f)); } return o; }
static float contrast(uint32_t a,uint32_t b){ float x=wlum(a)+.05f,y=wlum(b)+.05f; return x>y?x/y:y/x; }
static uint32_t wink(uint32_t v){ return contrast(v,BG)>=contrast(v,FG)?BG:FG; }   // nauwkeuriger dan on(): deze vlakken liggen dichter bij de grens
static uint32_t seam(){ return mono()?BG:0x101418; }   // naad tussen balk, landschap en uren, want de balk kan dezelfde kleur hebben als het weer
static uint32_t pxCol(char ch){ uint32_t v; switch(ch){
  case 'o': v=0x4A2E14; break; case 'b': v=0xE9C27C; break; case 'l': v=0xF8E4B8; break; case 's': v=0xC8944E; break; case 'e': v=0xCF9548; break; case 'E': v=0xA86F30; break; case 'n': v=0x1E1410; break; case 'w': v=0xFFFFFF; break; case 'c': v=0xC8372D; break; case 'y': v=0xFFD24A; break;
  case 'G': v=0x8F979F; break; case 'H': v=0xBAC1C7; break; case 'D': v=0x69717A; break; case 'O': v=0x30353B; break; case 'Y': v=0xD9291C; break; case 'Z': v=0xF2574A; break; case 'X': v=0xA5190F; break; case 'R': v=0xF2F6F8; break; case 'K': v=0x3E0B08; break; case 'm': v=0xF4F1EA; break; default: v=0xC9D6DE; }
  if(th->one){ int l=((v>>16)*30+(v>>8&255)*59+(v&255)*11)/255; v=mix(BG,FG,l<14&&mono()?14:l); } return v; }
static void spr(Cv& c,const Spr& s,int x,int y,int32_t one=-1){ const char* p=s.px; for(int j=0;j<s.h;j++) for(int i=0;i<s.w;){ const char ch=p[i+j*s.w]; int n=1; while(i+n<s.w&&p[i+n+j*s.w]==ch) n++; if(ch!='.') R(c,x+i*2,y+j*2,n*2,2,one>=0?(uint32_t)one:pxCol(ch)); i+=n; } }   // twee keer vergroot
static void walk(Cv& c,int x,int gy,const Ui& u){ const bool f=u.ms/220&1; const int t=cel(u.wx.t),y=gy-54+2*f; spr(c,f?SP_WALK_B:SP_WALK_A,x,y); if(t<0) spr(c,SP_WALK_JACKET,x,y); else if(t<=5) spr(c,SP_WALK_SWEATER,x,y); }   // poten op gy

// Tekstwolkje van de hond na een verzoek om nieuw weer: puntjes zolang het ophalen loopt, dan een vinkje of kruisje. x en gy als bij walk(); de punt wijst naar zijn bek, met wat lucht ertussen, en gaat met zijn stappen mee. Rechts van x is 119 pixels nodig.
static void say(Cv& c,int x,int gy,const Ui& u){ if(!u.wxMark) return; const int bx=x+83,by=gy-64,tx=x+77,ty=gy-54+2*(u.ms/220&1)+20; const uint32_t wit=mono()?FG:0xFFFFFF,ink=mono()?BG:0x101418;
  c.fillTriangle(bx+4,by+15,bx+16,by+22,tx,ty,K(c,wit)); c.fillSmoothRoundRect(bx,by,36,25,9,K(c,wit)); const int m=bx+18,n=by+12;
  if(u.wxMark==WXM_BUSY){ const int at=u.ms?u.ms/250%3:1; for(int i=0;i<3;i++) c.fillSmoothCircle(m-9+i*9,n,i==at?4:3,K(c,i==at?ink:mix(wit,ink,45))); return; }
  const uint32_t k=th->one?ink:u.wxMark==WXM_OK?0x1C7340:0xC22733;
  if(u.wxMark==WXM_OK){ seg(c,m-7,n,m-2,n+5,1.6f,k); seg(c,m-2,n+5,m+7,n-5,1.6f,k); } else { seg(c,m-5,n-5,m+5,n+5,1.6f,k); seg(c,m+5,n-5,m-5,n+5,1.6f,k); } }

// ---- Getallen ------------------------------------------------------------------
static int deg(const Ui& u,int t){ return u.fahr?(int)lroundf(t*.18f+32):cel(t); }
static void degTxt(char* b,const Ui& u,int t){ const int v=deg(u,t); sprintf(b,"%s%d°",v<0?"−":"",abs(v)); }
// De temperatuur in het groot. Minteken en gradenteken zijn getekend, want de cijferletters hebben geen gradenteken en maar een klein minteken. Geeft de breedte.
static int num(Cv& c,int x,int y,int v,Fnt& f,int h,uint32_t ink,Al a=L,bool draw=true){
  char b[8]; sprintf(b,"%d",abs(v)); const int mw=v<0?h*26/100:0,mg=v<0?h*8/100+1:0,w=W(c,b,f),r=(h*12+50)/100,rt=(h*5+50)/100,dg=h*4/100+1,all=mw+mg+w+dg+2*r+1;
  if(!draw) return all; if(a==C_) x-=(all-(v<0?0:dg+r))/2; else if(a==R_) x-=all;
  if(v<0) R(c,x,y-h/2-h*5/100,mw,h*11/100+1,ink); T(c,x+mw+mg,y,b,f,ink); c.fillArc(x+mw+mg+w+dg+r,y-h+r,r-rt,r,0,360,K(c,ink)); return all; }

// ---- Balk en landschap ------------------------------------------------------------
// Dezelfde balk als in de andere apps, met het weer van nu als icoon en daaronder, of staand ernaast, de hoogste en laagste temperatuur van vandaag.
static void wxBar(Cv& c,const Ui& u){ const uint32_t col=th->m[3],k=on(col); char h[4],m[4],b[12]; hhmm(h,m,u); const WxNow& w=u.wx;
  if(c.height()>c.width()){ R(c,0,0,PW,HD,col); R(c,0,HD,PW,2,seam()); wxIcon(c,2,2,26,w.c,w.night,k,col); sprintf(b,"%s:%s",h,m); char d[20],lo[8]; degTxt(d,u,w.hi); degTxt(lo,u,w.lo); strcpy(strstr(d,"°"),"/"); strcat(d,lo);   // 17/8°, naast elkaar tussen icoon en klok
    const int x0=30; Fnt *f=&F18,*q=&F20; auto room=[&]{ return PR-W(c,b,*q)-4-x0; }; if(W(c,d,*f)>room()) f=&F16; if(W(c,d,*f)>room()) q=&F18; T(c,PR,22,b,*q,k,R_); T(c,x0+room()/2,21,d,*f,k,C_); return; }
  R(c,0,0,36,135,col); R(c,36,0,2,135,seam()); wxIcon(c,4,5,28,w.c,w.night,k,col); T(c,18,106,h,D23,k,C_); T(c,18,127,m,D23,k,C_); degTxt(b,u,w.hi); T(c,18,54,b,F18,k,C_); R(c,9,59,18,1,k); degTxt(b,u,w.lo); T(c,18,76,b,F18,k,C_); }
struct Box { int x0,y0,x1,y1,gy; int w() const { return x1-x0; } };   // het landschap, met de grond op gy
// Lucht, heuvels, grond en wat er valt. u.ms is 0 als Beweging uit staat: dan staat alles stil.
static void scene(Cv& c,const Ui& u,const Box& a){ const WxNow& w=u.wx; const uint32_t bg=tempCol(w.t),hz=th->one?mix(bg,FG,mono()?0:6):mix(bg,0xFFFFFF,wlum(wink(bg))>.5f?16:42); const float t=u.ms/1000.f; const int H=a.gy-a.y0,WI=a.w();
  for(int i=0;i<5;i++) R(c,a.x0,a.y0+H*i/5,WI,H/5+1,mix(bg,hz,i*25)); const uint32_t far=th->one?mix(BG,FG,9):mix(hz,bg,70),near=th->one?mix(BG,FG,14):mix(bg,0x101418,16);
  for(int x=a.x0;x<a.x1;x+=2){ int h=(int)(16+6*sinf((x+t*4)*.031f)+4*sinf((x+t*4)*.013f+2)),g=(int)(5+4*sinf((x+t*9)*.045f+1)+3*sinf((x+t*9)*.021f)); R(c,x,a.gy-h,2,h,far); R(c,x,a.gy-g,2,g,near); }
  const bool snow=w.c==WX_SNOW; const uint32_t gr=snow?(th->one?mix(BG,FG,mono()?82:24):0xEEF4F8):th->one?mix(BG,FG,mono()?20:12):mix(bg,0x14181C,62),tuft=mix(gr,th->one&&!snow?FG:bg,45); R(c,a.x0,a.gy,WI,a.y1-a.gy,gr);
  for(int i=0;i<8;i++){ const int S=WI+20,x=a.x0-10+(int)fmodf(i*37+S*2-fmodf(u.ms*.026f,S),S); if(x>=a.x0) R(c,x,a.gy+2+(i%2)*3,6,2,tuft); }
  if(snow) for(int i=0;i<30;i++){ const uint32_t q=rnd(i*131+9); const int y=(int)fmodf((q>>8)%H+t*(14+i%3*7),H),x=(q%WI+(int)(sinf(t+i)*4)+WI)%WI,s=i%3?2:4; R(c,a.x0+(x&~1),a.y0+(y&~1),s,s,mix(bg,th->one?FG:0xFFFFFF,62)); }
  if(w.c==WX_DRIZZLE||w.c==WX_RAIN||w.c==WX_STORM){ const uint32_t k=th->one?mix(BG,FG,60):mix(bg,contrast(bg,0x1B4F9C)>contrast(bg,0xDDF1FF)?0x1B4F9C:0xDDF1FF,75); for(int i=0;i<(w.c==WX_DRIZZLE?16:34);i++){ const uint32_t q=rnd(i*77+5); const int y=(int)fmodf((q>>8)%H+t*(90+i%3*20),H),x=(q%(WI+20)-y/4+WI*2)%WI; R(c,a.x0+(x&~1),a.y0+(y&~1),2,6,k); } } }
static void sky(Cv& c,const Ui& u,int x,int y){ const WxNow& w=u.wx; const int dx=(int)(sinf(u.ms/1000.f*.3f)*4)&~1; const bool dark=w.c==WX_STORM||w.c==WX_RAIN||w.c==WX_DRIZZLE; const Spr& orb=w.night?SP_MOON:SP_SUN; const int32_t grey=!dark?-1:th->one?(int32_t)mix(BG,FG,45):0x7D8893;
  if(w.c==WX_CLEAR){ spr(c,orb,x+10,y,w.night||band(cel(w.t))!=5||th->one?-1:0xFFF6D0); return; }   // lichter op het gele vlak
  if(w.c==WX_PARTLY) spr(c,orb,x+22,y-2); else spr(c,SP_CLOUD,x+30-dx,y-2,grey); spr(c,SP_CLOUD,x+dx,y+10,grey); if(w.c==WX_STORM) spr(c,SP_BOLT,x+20+dx,y+28); }
static void strip(Cv& c,const Ui& u,int x0,int x1,int y,int h,int n){ R(c,x0,y-2,x1-x0,h+2,seam()); Fnt* f=&F20; for(int i=0;i<n;i++){ char b[8]; degTxt(b,u,u.wx.next[i]); while(f!=&F16&&W(c,b,*f)>(x1-x0)/n-4) f=f==&F20?&F18:&F16; }   // een lettergrootte voor alle uren, en elk uur in zijn eigen kleur: boven het uur, onder de temperatuur
  for(int i=0;i<n;i++){ const int a=x0+(x1-x0)*i/n+(i?1:0),z=x0+(x1-x0)*(i+1)/n,m=(a+z)/2; const uint32_t v=chip(u.wx.next[i]),q=wink(v); char b[8]; R(c,a,y,z-a,h,v); sprintf(b,"%d",H12(u,(u.now.tm_hour+1+i)%24)); T(c,m,y+14,b,F16,q,C_); degTxt(b,u,u.wx.next[i]); T(c,m+1,y+h-3,b,*f,q,C_); } }

// ---- De schermen -----------------------------------------------------------------
static void wxText(char* b,size_t n,const Ui& u){ const WxNow& w=u.wx; const char* s; switch(w.c){ case WX_CLEAR: s=w.night?TR("Helder","Clear","Bezchmurnie"):TR("Zonnig","Sunny","Słonecznie"); break; case WX_PARTLY: s=TR("Half bewolkt","Partly cloudy","Trochę chmur"); break; case WX_CLOUDY: s=TR("Bewolkt","Cloudy","Pochmurno"); break; case WX_FOG: s=TR("Mist","Fog","Mgła"); break; case WX_DRIZZLE: s=TR("Lichte regen","Light rain","Lekki deszcz"); break; case WX_RAIN: s=TR("Regen","Rain","Deszcz"); break; case WX_SNOW: s=TR("Sneeuw","Snow","Śnieg"); break; default: s=TR("Onweer","Thunderstorm","Burza"); }
  if(u.wxBusy&&!u.wxMark) snprintf(b,n,"%s…",s); else if(w.old) snprintf(b,n,"%s · %d:%02d",s,H12(u,w.atH),w.atM); else snprintf(b,n,"%s",s); }   // met de tijd erbij: zo oud zijn de gegevens
static bool wxNone(const Ui& u,const char*& a,const char*& b){ switch(u.wxState){   // nog geen weer om te laten zien
    case WXS_PLACE: a=TR("Waar ben je?","Where are you?","Gdzie jesteś?"); b=TR("Vul je plaats in op de webpagina, via Web","Enter your location on the web page, via Web","Wpisz położenie na stronie, przez Web"); return true;
    case WXS_PAIR: a=TR("Geen wifi","No Wi-Fi","Brak Wi-Fi"); b=TR("Kies Wifi koppelen in de instellingen","Choose Pair Wi-Fi in the settings","Wybierz Połącz z Wi-Fi w ustawieniach"); return true;
    case WXS_WAIT: a=TR("Weer ophalen…","Getting weather…","Pobieram…"); b=TR("een paar seconden","a few seconds","kilka sekund"); return true;
    case WXS_FAIL: a=TR("Niet gelukt","Didn't work","Nie udało się"); b=TR("Druk op KEY1 om het opnieuw te proberen","Press KEY1 to try again","Naciśnij KEY1, aby spróbować ponownie"); return true; default: return false; } }
static void weather(Cv& c,const Ui& u){ const char *a,*b; char s[40]; if(wxNone(u,a,b)){ rail(c,u,I_WEATHER,th->m[3]); T(c,138,56,a,F25,FG,C_); wrap(c,138,82,b,F18,MUT,187,20,C_,3); return; }
  const uint32_t ink=wink(tempCol(u.wx.t)); scene(c,u,{38,0,240,96,88}); wxText(s,sizeof s,u); if(W(c,s,F18)<=108) sky(c,u,44,5);   /* geen wolken onder een lange tekst */ Tfit(c,234,21,s,134,{&F20,&F18,&F16},ink,R_); num(c,236,78,deg(u,u.wx.t),Z0M,49,ink,R_); walk(c,42,91,u); say(c,42,91,u); strip(c,u,38,240,98,37,6); wxBar(c,u); }
static void p_weather(Cv& c,const Ui& u){ const char *a,*b; char s[40]; if(wxNone(u,a,b)){ hdr(c,u,I_WEATHER,th->m[3]); pwait(c,a,b,110); return; }
  const uint32_t ink=wink(tempCol(u.wx.t)); const int v=deg(u,u.wx.t); scene(c,u,{0,32,PW,200,191}); wxText(s,sizeof s,u); Tfit(c,PC,53,s,PT,{&F25,&F20,&F18,&F16},ink,C_);
  if(abs(v)<100&&num(c,0,0,v,D102,74,0,L,false)<=131) num(c,PC,134,v,D102,74,ink,C_); else num(c,PC,122,v,Z0M,49,ink,C_);
  static int dx=33; const int to=u.wxMark?14:33; dx=!u.ms||abs(to-dx)<=5?to:dx<to?dx+5:dx-5;   // rechts van hem is te weinig plaats voor het wolkje: hij stapt eerst opzij en praat dan
  walk(c,dx,194,u); if(dx==14) say(c,dx,194,u); strip(c,u,0,PW,202,38,4); wxBar(c,u); }
