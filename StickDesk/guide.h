// Knoppenset guide: StickDesk legt zijn eigen knoppen uit. Hoort bij ui.cpp en wordt alleen daar ingevoegd.
// Een druk is een dicht label, vasthouden een open label dat volloopt. Wat elke knop doet staat per scherm op een plek, in view() in desk.cpp: de labels, het infoscherm en de actie zelf lezen dat allemaal.
// Ook hier geen hardware: de tijd komt mee en desk.cpp geeft de knoppen door, zodat alles op een pc na te spelen is.
#pragma once

GuideSaved guideKept; static View (*gView)(); static void (*gPlay)(int);
enum { G_SHOW=400, G_SEEN=2500, G_HOLD=900, G_LEN=7000, G_WAIT=600 };   // korter dan G_SHOW is een druk, daarna zie je wat vasthouden doet; een uitleg geldt na G_SEEN als gezien en duurt G_LEN, met het tweede label na G_HOLD
static struct { int k; uint32_t t; bool dead,done,both; } gDn; static struct { int k; uint32_t t; } gLet; static Act gTap,gHold; static View gV; static const char* gBoth(bool open);   // gDn: de knop die nu omlaag is, gLet: de laatste die losgelaten is; gTap en gHold: wat hij deed toen hij omlaag ging, want dat stond op het scherm
static struct { int k; bool hold,off,drain,hint; char w[48]; float p; uint32_t t; int ms; } gNote;   // een label dat even blijft staan: Herstel, waarom iets niet kan, of vasthouden dat wegloopt
static bool gInfo; static struct { int k; bool hold; uint32_t t; } gLit; static uint32_t gNow,gInfoT,gArrive,gTipT,gTipEnd,gTipWas,gRuleT,gLastUp; static uint32_t gLen=G_LEN; static int gLast=-1; static bool gMove,gDirty,gOn;   // gRuleT: vasthouden van KEY1 wordt nu uitgelegd, gMove: labels mogen bewegen (Beweging)
static Cv gBase,gTmp; static uint32_t gBusyT;

static const char* gKey(int k){ return k==3?TR("Aan/uit","Power","Zasilanie"):k==2?"KEY2":"KEY1"; }
static Act gOff(){ return {TR("Uit","Off","Wyłącz"),nullptr,3000,nullptr}; }   // 3000: gelijk aan PWR_HOLD_MS in hw.h
static void gLabel(int k,bool hold,const char* w,int ms,float p=0,bool drain=false,bool off=false,bool hint=false){ gNote={k,hold,off,drain,hint,"",p,gNow,ms}; snprintf(gNote.w,sizeof gNote.w,"%s",w); gDirty=true; }
static void gHoldTxt(char* b,size_t n,const char* w){ snprintf(b,n,TR("Lang: %s","Hold: %s","Dłużej: %s"),w); }
void guideUndo(const char* w,int ms){ gLabel(2,false,w,ms); }
bool guideUndoOn(){ return gNote.ms&&gNote.k==2&&!gNote.hold&&!gNote.off&&gNow-gNote.t<(uint32_t)gNote.ms; }
void guideInit(View (*v)(),void (*play)(int)){ gView=v; gPlay=play; }
void guideReset(){ gDn.k=gLet.k=gNote.ms=0; gInfo=false; gInfoT=gTipT=gTipEnd=gRuleT=gLastUp=0; gLast=-1; gDirty=true; }
bool guideInfo(){ return gInfo; }
bool guideDown(){ return gDn.k; }
bool guideBusy(){ return gDn.k||gTipT||gRuleT||gNote.ms; }   // dan niet dimmen of slapen
static void gFire(int k,bool hold){ gV=gView(); const Act a=hold?gHold:gTap;
  if(gInfo){ gLit={k,hold,gNow}; if(hold){ gPlay(GS_LAND); if(k==2){ gInfo=false; gInfoT=gNow; } } return; }   // KEY1 en KEY2 oefenen hier alleen; lang KEY2 sluit
  if(!a.word||a.no){ gPlay(GS_NO); if(a.no) gLabel(k,false,a.no,1200,0,false,true); else if(gV.hold[1].word){ char b[48]; gHoldTxt(b,sizeof b,gV.hold[1].word); gLabel(2,true,b,1500,0,false,false,true); } return; }   // hier niets te doen: wijs de weg terug
  if(hold){ gPlay(GS_LAND); if(k==2) guideKept.back=true; else guideKept.seenHold|=1u<<gLast; } a.run(); gV=gView(); }
void guidePress(int k,uint32_t t){ gNow=t; gDirty=true;
  if(gDn.k){ if(gDn.k<3&&k<3&&k!=gDn.k&&!gDn.dead&&!gDn.done&&!gDn.both&&t-gDn.t<G_SHOW){ gDn.both=true; gNote.ms=0; gInfo=!gInfo; gInfoT=t; gLit.k=0; if(gTipT){ gTipT=0; gTipEnd=t; } } return; }
  gV=gView(); gDn={k,t,false,false,false}; gNote.ms=0; gLet.k=0; gPlay(GS_TICK); if(gTipT){ gTipT=0; gTipEnd=t; } gRuleT=0; gHold=k==3?gOff():gV.hold[k-1]; gTap=k<3?gV.tap[k-1]:Act{}; if(gInfo&&k==2&&!gHold.word) gHold={gBoth(false),nullptr,1000}; }   // lang KEY2 sluit het infoscherm ook waar geen Terug is, op de klok
static bool gCan(){ return gHold.word&&!gHold.no; }
bool guideRelease(int k,uint32_t t){ gNow=t; if(gDn.k!=k) return false; const uint32_t ms=t-gDn.t; const auto q=gDn; gDn.k=0; gDirty=true; if(q.dead||q.both) return false; gLet={k,t}; gLastUp=t; if(q.done) return false;
  if(gHold.word&&gHold.no&&ms>=G_SHOW) return false;
  if(gCan()&&ms>=G_SHOW){ if(!gInfo||k==3) gLabel(k,true,gHold.word,150,std::min(1.f,(ms-G_SHOW)/(float)(gHold.ms-G_SHOW)),true); return false; }   // op tijd losgelaten: er gebeurt niets
  if(k==3){ gInfo=false; return true; } gFire(k,false); return false; }

// ---- Tekenen ----------------------------------------------------------------
struct GBox { int x,y,w,h; }; enum { GH=26 }; enum { GP_TAP, GP_HOLD, GP_OFF, GP_YES }; enum : uint8_t { GE_R=1, GE_B=2, GE_T=4, GE_L=8 };   // GE_: de rand van het beeld waar een knop zit
static float gOut(float x){ x=x<0?0:x>1?1:x; return 1-(1-x)*(1-x)*(1-x); }
static struct { int w,h; bool tall,flip; } gS;             // flip: een halve slag gedraaid ten opzichte van rechtop met KEY1 onder, of liggend met KEY1 rechts
static GBox gFlip(GBox b){ return gS.flip?GBox{gS.w-b.x-b.w,gS.h-b.y-b.h,b.w,b.h}:b; }
static GBox gEdge(int k){ return gFlip(gS.tall?k==1?GBox{16,240,103,0}:k==2?GBox{135,149,0,68}:GBox{0,213,0,27}:k==1?GBox{240,16,0,103}:k==2?GBox{149,0,68,0}:GBox{196,135,44,0}); }   // waar de knop langs het beeld zit; de aan/uit-knop zit er net naast
static uint8_t gSide(int k){ const uint8_t s=gS.tall?k==1?GE_B:k==2?GE_R:GE_L:k==1?GE_R:k==2?GE_T:GE_B; return !gS.flip?s:s==GE_B?GE_T:s==GE_T?GE_B:s==GE_R?GE_L:GE_R; }
static Fnt& gFit(Cv& c,const char* s,int w){ return fit(c,s,w,{&F20,&F18,&F16}); }
static int gPw(const char* s,int max=131){ return std::min(max,W(gTmp,s,gFit(gTmp,s,max-20))+20); }
static void gPill(Cv& c,GBox b,const char* s,int st,float p=0,int over=0){   // over: de randen waar het label buiten beeld doorloopt
  int X=b.x,Y=b.y,W_=b.w,H_=b.h; if(over&GE_R) W_+=12; if(over&GE_B) H_+=12; if(over&GE_T){ Y-=12; H_+=12; } if(over&GE_L){ X-=12; W_+=12; } const int r=9; Fnt& f=gFit(c,s,b.w-14);
  auto body=[&](uint32_t fill,uint32_t line,uint32_t ink){ c.fillSmoothRoundRect(X,Y,W_,H_,r,K(c,line)); if(fill!=line) c.fillSmoothRoundRect(X+2,Y+2,W_-4,H_-4,r-2,K(c,fill)); T(c,b.x+b.w/2,b.y+b.h/2+(&f==&F20?7:6),s,f,ink,C_); };
  c.fillSmoothRoundRect(X-2,Y-2,W_+4,H_+4,r+2,K(c,BG)); if(st==GP_TAP){ body(FG,FG,BG); return; } if(st==GP_YES){ body(OK,OK,on(OK)); return; } if(st==GP_OFF){ body(BTN,BTN,mix(BG,FG,62)); return; }
  body(BG,FG,FG); const int n=(int)(b.w*p+.5f); if(n>0){ c.setClipRect(b.x,b.y-1,n,b.h+2); body(mix(BG,FG,36),FG,FG); c.clearClipRect(); } }
// Waar een label komt: midden op zijn knop, eerst drukken en dan vasthouden. Houd je KEY1 rechtop echt vast, dan staat het label boven je duim uit. In het menu blijft de naam van de app vrij.
static GBox gPlace(int k,bool hold,int w,int other,bool raised){ enum { G=4 }; const GBox e=gEdge(k); const uint8_t s=gSide(k); const bool side=s&(GE_L|GE_R); const int SW=gS.w,SH=gS.h,x0=s==GE_L?0:SW-w;
  if(k==3) return side?GBox{x0,gS.flip?1:SH-GH-1,w,GH}:GBox{gS.flip?0:SW-w,s==GE_T?0:SH-GH,w,GH};
  if(gLast==S_MENU&&!raised&&side) return {x0,!gS.tall?gS.flip?19:90:hold?188:126,w,GH};
  if(side){ const int m=e.y+e.h/2; return {x0,other?hold?m+G/2:m-GH-G/2:m-GH/2,w,GH}; }
  if(raised&&gS.tall) return {e.x+e.w/2-w/2,s==GE_T?44:SH-44-GH,w,GH}; const int all=other?w+G+other:w,x=std::max(2,std::min(e.x+e.w/2-all/2,SW-2-all)); return {hold&&other?x+other+G:x,s==GE_T?0:SH-GH,w,GH}; }
static float gMul=1; static int gCut;   // gCut: rechtop passen twee lange woorden naast elkaar net niet; dan worden beide labels zoveel smaller
static void gFade(Cv& c,GBox b,float a){ const int x=std::max(0,b.x-3),y=std::max(0,b.y-3); blend(c,c,gTmp,{x,y,std::min(b.x+b.w+3,gS.w)-x,std::min(b.y+b.h+3,gS.h)-y,0},a); }
static void gShow(Cv& c,int k,bool hold,const char* s,int st,float p,float a,int other=0,bool raised=false,bool slide=false){ if(!gMove) a=a>0?1:0; a*=gMul; if(a<=.03f) return; GBox b=gPlace(k,hold,gPw(s)-gCut,other?other-gCut:0,raised); const uint8_t e=gSide(k);
  if(slide){ const int o=(int)((1-a)*10+.5f); if(e==GE_L) b.x-=o; else if(e==GE_R) b.x+=o; else b.y+=e==GE_B?o:-o; } const int over=raised&&k==1&&gS.tall?0:e; if(a>=1){ gPill(c,b,s,st,p,over); return; } keep(gTmp,c); gPill(gTmp,b,s,st,p,over); gFade(c,b,a); }
// Het antwoord op een druk: een dunne lijn licht bij de knop, meteen aan en meteen uit. Het beeld zelf beweegt niet.
static void gMark(Cv& c,int k,float len,float a){ if(a<=.03f) return; const GBox e=gEdge(k); const uint8_t s=gSide(k); const bool side=s&(GE_L|GE_R); const int L_=side?e.h:e.w,n=(int)(L_*len+.5f); const GBox b=side?GBox{s==GE_R?gS.w-3:0,e.y+(L_-n)/2,3,n}:GBox{e.x+(L_-n)/2,s==GE_B?gS.h-3:0,n,3};
  int l=0; for(int i=0;i<8;i++){ const auto q=gBase.readPixelRGB(b.x+(b.w-1)*i/7,b.y+(b.h-1)*i/7); l+=q.r*3+q.g*6+q.b; } const bool lit=l/80>120,dark=lum(BG)<lum(FG); const uint16_t ink=c5(lit==dark?BG:FG);
  for(int y=b.y;y<b.y+b.h;y++) for(int x=b.x;x<b.x+b.w;x++){ uint16_t& v=pix(c)[y*gS.w+x]; v=mix5(v,ink,(int)(a*32+.5f)); } }
static const char* gBoth(bool open){ return open?TR("Druk beide knoppen samen in om te zien wat ze doen","Press both keys together to see what they do","Naciśnij oba przyciski naraz, aby zobaczyć, co robią"):TR("Beide knoppen: sluiten","Both keys: close","Oba przyciski: zamknij"); }
static void gTips(Cv& c,uint32_t t){ const float a=gOut(t/200.f),b=t<G_HOLD?0:gOut((t-G_HOLD)/200.f); for(int k=2;k>=1;k--){ const Act q=gV.tap[k-1],h=gV.hold[k-1]; const bool A=q.word&&!q.no,B=h.word&&!h.no&&(guideKept.tips==1||(k==2&&!guideKept.back)); char w[48]=""; if(B){ if(k==2) gHoldTxt(w,sizeof w,h.word); else snprintf(w,sizeof w,"%s",h.word); }
    const int wa=A?gPw(q.word):0,wb=B?gPw(w):0; gCut=gS.tall&&k==1&&wa&&wb?std::max(0,(wa+wb+4-130)/2):0; if(A) gShow(c,k,false,q.word,GP_TAP,0,a,wb); if(B){ const int s=(int)t-G_HOLD-500; const float p=s<0?0:s<h.ms?s/(float)h.ms:std::max(0.f,1-(s-h.ms-120)/150.f); gShow(c,k,true,w,GP_HOLD,std::min(1.f,p),b,wa); } }
  gCut=0;
  if(gLast==S_FACE&&b>0){ const char* s=gBoth(true); enum { PAD=10, GAP=44, READ=1200, PX=48 };   // de hele zin loopt door het vak: eerst READ ms stil, dan PX punten per seconde, twee keer rond
    const int w=gS.tall?127:172,full=W(gTmp,s,F20)+GAP; const GBox r=gFlip({4,gS.tall?4:105,w,GH}); const uint32_t go=G_HOLD+READ; gLen=go+2000*full/PX; const int x=t<go?0:(int)((t-go)*PX/1000)%full;
    keep(gTmp,c); gPill(gTmp,r,"",GP_OFF); gTmp.setClipRect(r.x+PAD-2,r.y,r.w-2*PAD+4,r.h); T(gTmp,r.x+PAD-x,r.y+20,s,F20,FG); T(gTmp,r.x+PAD-x+full,r.y+20,s,F20,FG); gTmp.clearClipRect(); gFade(c,r,(gMove?b:1)*gMul); } }
// Het infoscherm: een rij per knop, een kolom voor drukken en een voor vasthouden, met dezelfde labels. De rijen staan in de volgorde van de knoppen, met een streep aan hun kant.
static void gInfoDraw(Cv& c){ const bool tall=gS.tall; c.fillScreen(K(c,BG)); const uint32_t soft=mix(BG,FG,68); const int xa=tall?6:70,xb=tall?70:158,h0=tall?46:21,rh=tall?64:32; const char *pr=TR("druk","press","naciśnij"),*ho=TR("lang","hold","dłużej");
  if(tall){ R(c,0,0,135,24,BTN); T(c,67,17,gBoth(false),F16,FG,C_); T(c,xa+2,41,pr,F16,soft); T(c,xb+2,41,ho,F16,soft); } else { T(c,xa+2,17,pr,F16,soft); T(c,xb+2,17,ho,F16,soft); T(c,gS.flip?110:xa+2,131,gBoth(false),F16,soft); }
  static const uint8_t ROW[2][3]={{2,1,3},{3,2,1}};
  for(int i=0;i<3;i++){ const int k=ROW[tall][gS.flip?2-i:i],y=h0+i*rh,py=tall?y+21:y+3; const Act a=k==3?Act{TR("Slaap","Sleep","Uśpij")}:gV.tap[k-1],h=k==3?gOff():gV.hold[k-1]; const bool held=gDn.k==k&&!gDn.done&&!gDn.both&&!gDn.dead,lit=gLit.k==k&&gNow-gLit.t<650; const uint32_t ms=gNow-gDn.t;
    R(c,tall?8:0,y,tall?119:240,1,LINE); T(c,8,tall?y+17:y+22,gKey(k),fit(c,gKey(k),tall?119:58,{&F18,&F16}),held||lit?FG:soft); const uint8_t s=gSide(k); GBox e=gEdge(k); if(s&(GE_L|GE_R)){ e.h=tall?40:rh-4; e.y=tall?y+12:y+2; e.w=4; e.x=s==GE_L?0:gS.w-4; } else { e.h=4; e.y=s==GE_T?0:gS.h-4; } R(c,e.x,e.y,e.w,e.h,held||lit?OK:FG);
    if(a.word){ const bool why=a.no&&lit&&!gLit.hold; const char* w=why?a.no:a.word; gPill(c,{xa,py,gPw(w,why?121:tall?62:84),GH},w,a.no?GP_OFF:(held&&ms<G_SHOW)||(lit&&!gLit.hold)?GP_YES:GP_TAP); if(why) continue; }
    if(h.word){ const float p=held&&!h.no&&ms>=G_SHOW?std::min(1.f,(ms-G_SHOW)/(float)(h.ms-G_SHOW)):0; gPill(c,{xb,py,gPw(h.word,tall?61:76),GH},h.word,h.no?GP_OFF:lit&&gLit.hold?GP_YES:GP_HOLD,p); } } }

// Houdt de tijd bij. true: er is iets te tekenen, ook als het scherm eronder stilstaat. rest: er beweegt niets en het scherm is van deze stand af klaar.
bool guideTick(Screen s,uint32_t t,bool rest,bool quiet){ gNow=t; gV=gView(); if((int)s!=gLast){ if(gLast>=0&&gDn.k&&!gDn.done) gDn.dead=true; gLast=s; gArrive=t; gTipT=gTipEnd=gTipWas=gRuleT=0; }
  auto& q=guideKept; const bool any=gV.tap[0].word||gV.tap[1].word||gV.hold[0].word||gV.hold[1].word,ok=any&&!quiet&&!gInfo; if(quiet&&gInfo){ gInfo=false; gInfoT=0; }
  if(ok&&(q.tips==1||(!q.tips&&!(q.seen>>s&1)))&&rest&&!gDn.k&&!gTipT&&!gTipEnd&&!gNote.ms&&t-gArrive>G_WAIT) { gTipT=t; gLen=G_LEN; } if(gTipT&&!ok){ gTipT=0; gTipEnd=t; }
  if(gTipT&&t-gTipT>G_SEEN) q.seen|=1u<<s; if(gTipT&&t-gTipT>(s==S_FACE?gLen:G_LEN)){ gTipT=0; gTipEnd=t; } if(gNote.ms&&t-gNote.t>=(uint32_t)gNote.ms){ gNote.ms=0; gDirty=true; }
  if(gDn.k&&gDn.k<3&&!gDn.dead&&!gDn.done&&!gDn.both&&gCan()&&t-gDn.t>=gHold.ms){ gDn.done=true; if(!gInfo) gLabel(gDn.k,true,gHold.word,200,1); gFire(gDn.k,true); }
  { const Act h=gV.hold[0]; const bool can=ok&&q.tips!=2&&!gTipT&&!gDn.k&&!gNote.ms&&h.word&&!h.no&&(q.tips==1||!(q.seenHold>>s&1)); if(can&&!gRuleT&&t-gLastUp>1000&&t-gArrive>1000&&(int32_t)(gLastUp-gArrive)>0) gRuleT=t; if(!can) gRuleT=0; if(gRuleT&&t-gRuleT>3000){ q.seenHold|=1u<<s; gRuleT=0; gLastUp=0; } }   // de eerste keer dat vasthouden van KEY1 iets kan, in zijn eentje
  const bool now=gDn.k||gTipT||gRuleT||gNote.ms||(gTipEnd&&t-gTipEnd<160)||(gLet.k&&t-gLet.t<160)||(gInfoT&&t-gInfoT<240)||(gInfo&&gLit.k&&t-gLit.t<700); const bool was=gOn; gOn=now||gInfo; const bool idle=gTipT&&s!=S_FACE&&t-gTipT>G_HOLD+500+1500&&!gDn.k&&!gDirty; if(now&&idle&&t-gBusyT<200) return false; if(now) gBusyT=t; const bool r=now||gDirty||was!=gOn; gDirty=false; return r; }   // een uitleg die stilstaat hoeft niet elke lus opnieuw; op de klok loopt er tekst
static bool gReady(Cv& c){ gS={(int)c.width(),(int)c.height(),c.height()>c.width(),false}; for(Cv* m:{&gBase,&gTmp}) if(!m->getBuffer()||m->width()!=c.width()){ m->deleteSprite(); m->setColorDepth(16); m->setPsram(true); if(!m->createSprite(c.width(),c.height())) return false; } return true; }
static bool gDrawn; void guideClean(Cv& c){ if(gDrawn&&gBase.getBuffer()) memcpy(c.getBuffer(),gBase.getBuffer(),c.width()*c.height()*2); gDrawn=false; }   // het scherm zonder labels terug, voordat uiShow() daar de beweging uit begint; na het draaien staan de punten nog in de oude maten, en dat hoort zo
void guideDraw(Cv& c,const Ui& u,bool move){ const uint32_t t=gNow; gMove=move; if(!gOn||!gReady(c)) return; gS.flip=u.rot==1||u.rot==2; keep(gBase,c); gDrawn=true;
  if(gTipT){ gTipWas=t-gTipT+1; gTips(c,gTipWas); } else if(gTipEnd&&t-gTipEnd<120&&gTipWas&&!gInfo&&move){ gMul=1-(t-gTipEnd)/120.f; gTips(c,gTipWas); gMul=1; }
  if(gRuleT){ const Act h=gV.hold[0]; const uint32_t q=t-gRuleT; const int s=(int)q-400; char b[48]; if(h.word){ gHoldTxt(b,sizeof b,h.word); gShow(c,1,true,b,GP_HOLD,s<0?0:std::min(1.f,s/(float)h.ms)*(1-ramp(1700,1850,s)),std::min(gOut(q/180.f),1-ramp(2850,3000,q)),0,true); } }
  const uint32_t dt=t-gDn.t; const bool down=gDn.k&&!gDn.dead&&!gDn.both&&!gDn.done; auto other=[&](int k,bool hold){ if(k==3) return 0; const Act& o=hold?gV.tap[k-1]:gV.hold[k-1]; return o.word?gPw(o.word):0; };
  if(!gInfo){ if(down) gMark(c,gDn.k,move?.7f+.3f*gOut(dt/80.f):1,1); else if(gLet.k&&t-gLet.t<120) gMark(c,gLet.k,1,move?1-(t-gLet.t)/120.f:1); }
  if(gInfo||(gInfoT&&t-gInfoT<180)){ if(gInfo&&(!move||t-gInfoT>=180)) gInfoDraw(c); else if(move){ gInfoDraw(gTmp); const float p=ease((t-gInfoT)/180.f); blend(c,c,gTmp,{0,0,gS.w,gS.h,0},gInfo?p:1-p); } }
  if(down&&dt>=G_SHOW&&gHold.word&&(!gInfo||gDn.k==3)){ const float a=gOut((dt-G_SHOW)/180.f); if(gHold.no) gShow(c,gDn.k,true,gHold.no,GP_OFF,0,a,0,true,true); else gShow(c,gDn.k,true,gHold.word,GP_HOLD,std::min(1.f,(dt-G_SHOW)/(float)(gHold.ms-G_SHOW)),a,other(gDn.k,true),true,true); }
  else if(gNote.ms){ const float q=std::min(1.f,(t-gNote.t)/(float)gNote.ms),in=gOut((t-gNote.t+16)/150.f); if(gNote.hint) gShow(c,gNote.k,true,gNote.w,GP_HOLD,0,std::min(in,1-ramp(.9f,1,q))); else if(gNote.hold) gShow(c,gNote.k,true,gNote.w,gNote.drain?GP_HOLD:GP_TAP,gNote.drain?gNote.p*(1-gOut(q)):1,1-ramp(.5f,1,q),other(gNote.k,true),true); else gShow(c,gNote.k,false,gNote.w,gNote.off?GP_OFF:GP_TAP,0,std::min(in,1-ramp(.92f,1,q))); } }
