// Draws the designs on a PC.
#include "ui.cpp"
#include "weather.h"
#include <stdlib.h>
#include <zlib.h>
uint8_t* unpack(const uint8_t* z,size_t zn,size_t n){ uint8_t* out=(uint8_t*)malloc(n); z_stream s={}; inflateInit2(&s,-15); s.next_in=(Bytef*)z; s.avail_in=zn; s.next_out=out; s.avail_out=n; int r=inflate(&s,Z_FINISH); inflateEnd(&s); if(r!=Z_STREAM_END) exit(1); return out; }
// One kind of weather for all designs; the others are for checking.
static const Wx DEMO[]={{-3,WX_SNOW,false,-1,-8,{-3,-4,-4,-5,-6,-6,-7,-7,-8,-8,-8,-7}},{-14,WX_CLEAR,true,-9,-19,{-15,-16,-17,-17,-18,-18,-19,-19,-19,-18,-17,-16}},{4,WX_DRIZZLE,false,6,-1,{4,3,3,2,1,1,0,-1,-1,-1,0,0}},{9,WX_CLOUDY,false,11,5,{9,9,8,8,7,6,6,5,5,5,6,7}},{15,WX_PARTLY,false,17,8,{15,14,13,12,11,10,9,8,8,8,9,11}},{21,WX_CLEAR,false,23,13,{22,21,20,18,17,16,15,14,13,13,14,16}},{27,WX_STORM,false,30,18,{26,24,22,21,20,19,19,18,18,19,20,22}},{38,WX_CLEAR,false,39,22,{38,37,35,33,31,29,28,26,25,24,23,25}},{-1,WX_FOG,false,14,-2,{0,2,4,6,8,10,11,12,13,14,14,13}}};
// render LANG THEME W H F WEATHER MS...: raw RGB, design by design, every MS in turn. "check": contrast table.
int main(int n,char** a){ if(n==2){ static const int8_t t[8]={-14,-3,4,9,15,21,27,34}; for(int i=0;i<THEME_COUNT;i++){ setTheme(&THEMES[i]); printf("%-10s",THEMES[i].en); for(int k=0;k<8;k++){ uint32_t b=tempCol(t[k]); printf(" %06X %s%4.1f",b,wink(b)==BG?"b":"f",contrast(b,wink(b))); } puts(""); } return 0; }
  static Ui u; u.now.tm_hour=16; u.now.tm_min=51; u.now.tm_sec=36; u.timeOk=true; u.bat=82; gLang=atoi(a[1]); u.theme=atoi(a[2]); int w=atoi(a[3]),h=atoi(a[4]); gF=atoi(a[5]); const Wx& x=DEMO[atoi(a[6])]; Cv c; c.setColorDepth(16); c.createSprite(w,h); uiInit(); static lgfx::rgb888_t row[240];
  for(int d=0;d<DESIGNS;d++) for(int k=7;k<n;k++){ u.ms=atoi(a[k]); wxDraw(c,d,u,x); for(int y=0;y<h;y++){ c.readRect(0,y,w,1,row); for(int i=0;i<w;i++){ putchar(row[i].r); putchar(row[i].g); putchar(row[i].b); } } } }
