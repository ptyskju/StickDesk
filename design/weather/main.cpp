// render LANG THEME W H [f] [ms]: 5 designs x 8 temperatures, raw RGB, design by design. "check": contrast table.
#include "ui.cpp"
#include "weather.h"
#include <stdlib.h>
#include <zlib.h>
uint8_t* unpack(const uint8_t* z,size_t zn,size_t n){ uint8_t* out=(uint8_t*)malloc(n); z_stream s={}; inflateInit2(&s,-15); s.next_in=(Bytef*)z; s.avail_in=zn; s.next_out=out; s.avail_out=n; int r=inflate(&s,Z_FINISH); inflateEnd(&s); if(r!=Z_STREAM_END) exit(1); return out; }
static const Wx DEMO[8]={{-14,WX_CLEAR,false,-9,-19,{-15,-16,-17,-17,-18,-18,-19,-19}},{-3,WX_SNOW,false,-1,-8,{-3,-4,-4,-5,-6,-6,-7,-8}},{4,WX_DRIZZLE,false,6,-1,{4,3,3,2,1,1,0,-1}},{9,WX_CLOUDY,false,11,5,{9,9,8,8,7,6,6,5}},{15,WX_PARTLY,false,17,8,{15,14,13,12,11,10,9,8}},{21,WX_CLEAR,false,23,13,{22,21,20,18,17,16,15,14}},{27,WX_STORM,false,30,18,{26,24,22,21,20,19,19,18}},{34,WX_CLEAR,false,36,22,{34,33,31,29,27,25,24,23}}};
int main(int n,char** a){ if(n==2){ static const int8_t t[8]={-14,-3,4,9,15,21,27,34}; for(int i=0;i<THEME_COUNT;i++){ setTheme(&THEMES[i]); printf("%-10s",THEMES[i].en); for(int k=0;k<8;k++){ uint32_t b=tempCol(t[k]); printf(" %06X %s%4.1f",b,wink(b)==BG?"b":"f",contrast(b,wink(b))); } puts(""); } return 0; }
  if(n==3){ static const int8_t t[8]={-14,-3,4,9,15,21,27,34}; putchar('['); for(int i=0;i<THEME_COUNT;i++){ setTheme(&THEMES[i]); printf("%s{\"n\":\"%s\",\"c\":[",i?",\n":"",THEMES[i].en); for(int k=0;k<8;k++) printf("%s[\"#%06X\",\"#%06X\"]",k?",":"",tempCol(t[k]),wink(tempCol(t[k]))); printf("]}"); } puts("]"); return 0; }
  static Ui u; u.now.tm_hour=16; u.now.tm_min=51; u.now.tm_sec=36; u.timeOk=true; u.bat=82; gLang=atoi(a[1]); u.theme=atoi(a[2]); int w=atoi(a[3]),h=atoi(a[4]); gF=n>5&&atoi(a[5]); u.ms=n>6?atoi(a[6]):1; Cv c; c.setColorDepth(16); c.createSprite(w,h); uiInit(); static lgfx::rgb888_t row[240];
  for(int d=0;d<5;d++) for(auto& x:DEMO){ wxDraw(c,d,u,x); for(int y=0;y<h;y++){ c.readRect(0,y,w,1,row); for(int i=0;i<w;i++){ putchar(row[i].r); putchar(row[i].g); putchar(row[i].b); } } } }
