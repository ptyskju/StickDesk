#include "weather.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// ---- Uitlezen ------------------------------------------------------------------
static const char* after(const char* p,const char* key){ if(p) p=strstr(p,key); return p?p+strlen(key):nullptr; }
// n getallen vanaf p, met komma's ertussen. Een ontbrekende waarde staat er als null en telt als fout.
static bool nums(const char* p,int n,double lo,double hi,double* v){ if(!p) return false; for(int i=0;i<n;i++){ char* e; v[i]=strtod(p,&e); if(e==p||!(v[i]>=lo&&v[i]<=hi)) return false; p=e; if(i<n-1&&*p++!=',') return false; } return true; }
static uint8_t kind(int c,bool day){   // WMO-weercode
  const uint8_t k=c<=1?WX_CLEAR:c==2?WX_PARTLY:c==3?WX_CLOUDY:c<=48?WX_FOG:c<=57?WX_DRIZZLE:c<=67?WX_RAIN:c<=77?WX_SNOW:c<=82?WX_RAIN:c<=86?WX_SNOW:WX_STORM; return day?k:k|WX_NIGHT; }
bool wxParse(const char* json,Wx& w){
  const char *cur=after(json,"\"current\":{"),*hr=after(json,"\"hourly\":{"),*dy=after(json,"\"daily\":{"); double v[WX_HOURS],d[WX_HOURS]; auto ten=[](double x){ return (int16_t)lround(x*10); };
  if(!nums(after(cur,"\"time\":"),1,1,4e9,v)) return false; w.at=(uint32_t)v[0]; if(!nums(after(cur,"\"temperature_2m\":"),1,-90,60,v)) return false; w.t=ten(v[0]);
  if(!nums(after(cur,"\"weather_code\":"),1,0,99,v)||!nums(after(cur,"\"is_day\":"),1,0,1,d)) return false; w.c=kind((int)v[0],d[0]>0);
  if(!nums(after(hr,"\"time\":["),1,1,4e9,v)) return false; w.h0=(uint32_t)v[0]; if(!nums(after(hr,"\"temperature_2m\":["),WX_HOURS,-90,60,v)) return false; for(int i=0;i<WX_HOURS;i++) w.ht[i]=ten(v[i]);
  if(!nums(after(hr,"\"weather_code\":["),WX_HOURS,0,99,v)||!nums(after(hr,"\"is_day\":["),WX_HOURS,0,1,d)) return false; for(int i=0;i<WX_HOURS;i++) w.hc[i]=kind((int)v[i],d[i]>0);
  if(!nums(after(dy,"\"temperature_2m_max\":["),2,-90,60,v)||!nums(after(dy,"\"temperature_2m_min\":["),2,-90,60,d)) return false; for(int i=0;i<2;i++){ w.hi[i]=ten(v[i]); w.lo[i]=ten(d[i]); }
  return true; }

// ---- Omrekenen -----------------------------------------------------------------
// De verwachting loopt door zonder nieuwe gegevens: de strook schuift mee met de klok, en na drie kwartier geldt de verwachting voor dit uur in plaats van de laatste meting.
bool wxView(const Wx& w,uint32_t now,uint32_t oldAfter,WxNow& v){
  if(!w.at) return false; const int32_t s=(int32_t)(now-w.h0); if(s<-3600) return false; const int i=s<0?0:s/3600; if(i+WX_STRIP>=WX_HOURS) return false;
  const int32_t age=(int32_t)(now-w.at); const bool fresh=age<2700; const uint8_t c=fresh?w.c:w.hc[i]; v.t=fresh?w.t:w.ht[i]; v.c=c&~WX_NIGHT; v.night=c&WX_NIGHT; for(int k=0;k<WX_STRIP;k++) v.next[k]=w.ht[i+1+k];
  time_t a=w.at,n=now; tm x,y; localtime_r(&a,&x); localtime_r(&n,&y); const int d=age>0&&x.tm_yday!=y.tm_yday; v.hi=w.hi[d]>v.t?w.hi[d]:v.t; v.lo=w.lo[d]<v.t?w.lo[d]:v.t;
  v.old=age>(int32_t)oldAfter; v.atH=x.tm_hour; v.atM=x.tm_min; return true; }

#ifndef HOST_TEST
// ---- Ophalen -------------------------------------------------------------------
#include "radio.h"
#include <Arduino.h>
#include <WiFi.h>
#include <NetworkClientSecure.h>
static std::atomic<bool> quit,running; static bool shared_,ok_,fresh_,clock__; bool wxClock; static float la_,lo_; static Wx out;
static constexpr char HOST[]="api.open-meteo.com"; static constexpr size_t MAX_=6144;
bool wxFetch(float lat,float lon,Wx& w){
  const uint32_t mhz=getCpuFrequencyMhz(); setCpuFrequencyMhz(240); bool ok=false; char* b=(char*)malloc(MAX_);   /* de versleuteling is op 80 MHz traag */
  { NetworkClientSecure net; net.setInsecure(); net.setHandshakeTimeout(6);   // het certificaat wordt niet nagekeken: er gaat alleen een afgeronde plaats overheen
    if(b&&!quit&&net.connect(HOST,443,4000)&&!quit){   // HTTP/1.0, dan komt het antwoord in een stuk. Twee cijfers achter de komma is ongeveer een kilometer
      net.printf("GET /v1/forecast?latitude=%.2f&longitude=%.2f&current=temperature_2m,weather_code,is_day&hourly=temperature_2m,weather_code,is_day&daily=temperature_2m_max,temperature_2m_min&forecast_hours=%d&forecast_days=3&timeformat=unixtime&timezone=auto HTTP/1.0\r\nHost: %s\r\nUser-Agent: StickWatch\r\nConnection: close\r\n\r\n",lat,lon,(int)WX_HOURS,HOST);
      size_t n=0; const uint32_t t0=millis(); while(n<MAX_-1&&!quit&&millis()-t0<8000){ int r=net.read((uint8_t*)b+n,MAX_-1-n); if(r>0) n+=r; else if(!net.connected()) break; else delay(10); } b[n]=0;
      const char* body=strstr(b,"\r\n\r\n"); ok=!quit&&n>12&&!strncmp(b+9,"200",3)&&body&&wxParse(body,w); } }
  free(b); setCpuFrequencyMhz(mhz); return ok; }
static void task(void*){ bool up=(shared_||wifiConnectKnown(9000,nullptr))&&!quit; if(up&&clock__) wxClock=timeSync(5000); ok_=up&&!quit&&wxFetch(la_,lo_,out); running=false; vTaskDelete(nullptr); }
void wxStart(float lat,float lon,bool shared,bool clock){ wxStop(); clock__=clock; wxClock=false; la_=lat; lo_=lon; shared_=shared; ok_=false; quit=false; wifiStop=false; fresh_=true; running=true; if(xTaskCreatePinnedToCore(task,"weer",14*1024,nullptr,1,nullptr,0)!=pdPASS) running=false; }
uint8_t wxPoll(Wx& w){ if(running) return WXR_BUSY; if(!fresh_) return WXR_IDLE; fresh_=false; if(!shared_) radioOff(); if(!ok_) return WXR_FAIL; w=out; return WXR_OK; }
void wxStop(){ if(!fresh_) return; quit=true; if(!shared_) wifiStop=true; while(running) delay(5); quit=false; wifiStop=false; fresh_=false; if(!shared_) radioOff(); }
#endif
