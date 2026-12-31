#include "cast.h"
#if DESK_CAST
#include "radio.h"
#include "hw.h"
#include <Arduino.h>
#include <WiFi.h>
#include <NetworkClientSecure.h>
#include <Preferences.h>
#include <mdns.h>
#include <atomic>

struct Found { char id[40], name[32]; IPAddress ip; uint16_t port; };
static Found found[CAST_LIST]; static int foundN; static std::atomic<bool> quit,running,rest; static bool warm_; static char onNet[33];   // onNet: het netwerk waar we nu op zitten
struct Shared { uint8_t state, nets; char net[33]; char list[CAST_LIST+1][32]; uint8_t count; char dev[32]; CastInfo info; };
static Shared sh; static bool shNew; static SemaphoreHandle_t lock_; static QueueHandle_t keys;   // sh en shNew alleen met lock_
static constexpr uint8_t PICK=0x80;

template<class F> static void share(F f){ xSemaphoreTake(lock_,portMAX_DELAY); f(sh); shNew=true; xSemaphoreGive(lock_); }
static void state(uint8_t s){ share([&](Shared& q){ q.state=s; }); }

// ---- Zoeken (mDNS) -------------------------------------------------------------
static const char* txt(const mdns_result_t* r,const char* k){ for(size_t i=0;i<r->txt_count;i++) if(r->txt[i].key&&r->txt[i].value&&!strcmp(r->txt[i].key,k)) return r->txt[i].value; return ""; }
static void add(mdns_result_t* all){
  for(auto* r=all;r;r=r->next){ const mdns_ip_addr_t* a=r->addr; while(a&&a->addr.type!=ESP_IPADDR_TYPE_V4) a=a->next; if(!a||!r->port||!r->instance_name) continue;
    Found d; const char *id=txt(r,"id"),*fn=txt(r,"fn"); strlcpy(d.id,id[0]?id:r->instance_name,sizeof d.id); castFold(d.name,sizeof d.name,fn[0]?fn:r->instance_name); d.ip=IPAddress(a->addr.u_addr.ip4.addr); d.port=r->port;
    int i=0; while(i<foundN&&strcmp(found[i].id,d.id)) i++; if(i<CAST_LIST){ found[i]=d; if(i==foundN) foundN++; } }
  mdns_query_results_free(all); }
static void search(uint32_t ms){ mdns_result_t* all=nullptr; if(mdns_query_ptr("_googlecast","_tcp",ms,CAST_LIST,&all)==ESP_OK) add(all); }
// Verbinden met het onthouden adres wacht niet op het zoeken. Dat loopt ernaast, want de router kan dat adres intussen aan een andere Chromecast gegeven hebben.
static mdns_search_once_t* chk;
static bool checked(){ mdns_result_t* all=nullptr; uint8_t n=0; if(!chk||!mdns_query_async_get_results(chk,0,&all,&n)) return false; add(all); mdns_query_async_delete(chk); chk=nullptr; return true; }
static bool moved(const Found& d){ bool other=false; for(int i=0;i<foundN;i++){ bool at=found[i].ip==d.ip&&found[i].port==d.port; if(!strcmp(found[i].id,d.id)) return !at; other|=at; } return other; }

static Found lastLoad(char* net=nullptr){ Found d={}; Preferences p; p.begin("cast",true); strlcpy(d.id,p.getString("id","").c_str(),sizeof d.id); strlcpy(d.name,p.getString("name","").c_str(),sizeof d.name); d.ip=IPAddress((uint32_t)p.getUInt("ip",0)); d.port=p.getUShort("port",0); if(net) strlcpy(net,p.getString("net","").c_str(),33); p.end(); return d; }
static void lastSave(const Found& d){ char net[33]; Found o=lastLoad(net); if(!strcmp(net,onNet)&&!strcmp(o.id,d.id)&&!strcmp(o.name,d.name)&&o.ip==d.ip&&o.port==d.port) return;
  Preferences p; p.begin("cast",false); p.putString("id",d.id); p.putString("name",d.name); p.putUInt("ip",(uint32_t)d.ip); p.putUShort("port",d.port); p.putString("net",onNet); p.end(); }

static bool take(uint8_t& k,uint32_t ms){ return xQueueReceive(keys,&k,pdMS_TO_TICKS(ms))==pdTRUE; }
// Geeft het gekozen apparaat, NONE of OTHER: hier is niets (of niet wat je zoekt), maar er is nog een ander netwerk. last: het vorige apparaat, daar gaat het vanzelf naartoe. ask: altijd laten kiezen.
enum { NONE=-1, OTHER=-2 };
static int choose(const char* last,bool ask,WifiHop& h){
  state(CS_SEARCH); foundN=0; auto known=[&]{ for(int i=0;i<foundN;i++) if(!strcmp(found[i].id,last)) return i; return -1; }; bool look=h.count>1;
  for(uint32_t t0=millis(),t=0;!quit&&t<7500&&!(foundN&&t>=2800);t=millis()-t0){ search(700); checked(); int k=known(); if(!ask&&k>=0) return k;
    if(look&&!foundN&&t>=3500){ look=false; const uint32_t s=millis(); if(wifiMore(h)) return OTHER; t0+=millis()-s; } }   // op een leeg netwerk niet lang blijven hangen als er nog een is
  if(quit) return NONE; if(!foundN) return wifiMore(h)?OTHER:NONE; if(!ask&&foundN==1&&!last[0]) return 0;
  for(;;){ const bool more=h.count>1&&(!h.scanned||wifiMore(h));
    share([&](Shared& q){ q.state=CS_LIST; q.count=foundN+more; for(int i=0;i<foundN;i++) strcpy(q.list[i],found[i].name); if(more) strcpy(q.list[foundN],TR("Andere wifi","Other Wi-Fi","Inna sieć")); });
    uint8_t k=0; for(;;){ if(quit) return NONE; if(take(k,100)&&(k&PICK)&&(k&~PICK)<foundN+more) break; } k&=~PICK; if(k<foundN) return k;
    state(CS_SEARCH); if(wifiMore(h)) return OTHER; } }

// ---- Verbinding ------------------------------------------------------------------
static bool sendTo(void* c,const uint8_t* d,size_t n){ return ((NetworkClientSecure*)c)->write(d,n)==n; }
enum End { END_FAIL, END_LOST, END_MOVED, END_DEVICE };   // niet gelukt, weggevallen, apparaat zit op een ander adres, ander apparaat gekozen
static End control(const Found d,uint8_t* buf,int ms){     // d is een kopie: checked() kan found veranderen
  NetworkClientSecure net; net.setInsecure();   // een Chromecast heeft een eigen certificaat; er gaat niets geheims overheen
  net.setHandshakeTimeout(warm_?5:10); if(!net.connect(d.ip,d.port,ms)||quit) return END_FAIL;
  CastLink link; link.begin(sendTo,&net,millis()); uint32_t have=0,need=4,shown=0; bool body=false,on=false,low=false; auto lost=[&]{ return on?END_LOST:END_FAIL; };
  while(!quit){
    if(checked()&&moved(d)) return END_MOVED; if(on&&low!=rest){ low=rest; WiFi.setSleep(low); }
    bool draw=false; int n;
    while(!quit&&(n=net.read(buf+have,need-have))>0){ have+=n; if(have<need) continue; have=0;
      if(!body){ need=(uint32_t)buf[0]<<24|(uint32_t)buf[1]<<16|(uint32_t)buf[2]<<8|buf[3]; if(!need||need>CAST_MAX) return lost(); body=true; }
      else { draw|=link.message(buf,need,millis()); need=4; body=false; } }
    if(!link.tick(millis())||!net.connected()) return lost();
    uint8_t k; if(take(k,20)&&!(k&PICK)){ if(k==CAST_DEVICE) return END_DEVICE; link.command(k,millis()); draw=true; }
    CastInfo i=link.info(millis()); if(i.ready&&!on){ on=draw=true; cpuFast(FAST_CAST,false); lastSave(d); }
    if(on&&(draw||millis()-shown>=500)){ shown=millis(); share([&](Shared& q){ q.info=i; q.state=CS_ON; }); } }
  return lost(); }

// De tv zit niet altijd op het sterkste netwerk. Eerst dus het netwerk waar hij de vorige keer op zat, en is hij daar niet, dan de andere bewaarde netwerken langs.
static void run(){
  char net[33]; const Found last=lastLoad(net); const bool know=last.id[0]&&last.port&&(uint32_t)last.ip; if(warm_&&!know){ state(CS_LOST); return; }
  static WifiHop h; wifiHop(h,net,HOP_CAST,warm_); uint8_t* buf=(uint8_t*)ps_malloc(CAST_MAX); int nets=0; End e=END_FAIL; uint8_t end=0;   // end: de stand waarmee het ophoudt
  auto open=[&](const Found& d,int ms){ share([&](Shared& q){ q.state=CS_CONNECT; strcpy(q.dev,d.name); }); xQueueReset(keys); cpuFast(FAST_CAST,true); e=control(d,buf,ms); };
  while(buf&&!quit&&!end){
    if(!wifiNext(h,9000,onNet)||quit) break; nets++; share([&](Shared& q){ q.nets=nets; strcpy(q.net,onNet); });
    WiFi.setSleep(false); if(mdns_init()!=ESP_OK){ end=CS_NONE; break; } foundN=0;
    if(know&&(net[0]?!strcmp(net,onNet):nets==1)){ chk=mdns_query_async_new(nullptr,"_googlecast","_tcp",MDNS_TYPE_PTR,1500,CAST_LIST,nullptr); open(last,1500); }   // op een ander netwerk is dat adres van iets anders
    if(!quit&&(e==END_LOST||warm_)) end=CS_LOST;
    while(!quit&&!end){ const int i=choose(last.id,e==END_DEVICE,h); if(i==OTHER) break; if(i<0){ end=CS_NONE; break; } open(found[i],4000); if(e==END_FAIL||e==END_LOST) end=CS_LOST; }
    checked(); chk=nullptr; mdns_free(); if(!quit&&!end) state(CS_WIFI); }
  if(!quit) state(end?end:nets?CS_NONE:CS_NOWIFI); free(buf); memset(&h,0,sizeof h); WiFi.setSleep(true); }
static void task(void*){ cpuFast(FAST_CAST,true); run(); cpuFast(FAST_CAST,false); running=false;   /* de versleuteling is op 80 MHz traag */ vTaskDelete(nullptr); }

void castStart(bool warm){
  castStop(); warm_=warm; rest=false; if(!lock_){ lock_=xSemaphoreCreateMutex(); keys=xQueueCreate(8,1); } xQueueReset(keys); sh=Shared{}; shNew=true; quit=false; wifiStop=false;
  running=true; if(xTaskCreatePinnedToCore(task,"cast",14*1024,nullptr,1,nullptr,0)!=pdPASS){ running=false; sh.state=CS_LOST; } }
bool castTick(Ui& u){
  xSemaphoreTake(lock_,portMAX_DELAY); bool ch=shNew; shNew=false; if(ch){ const CastInfo& i=sh.info; if(sh.state==CS_LIST&&u.castState!=CS_LIST) u.castSel=0;
    u.castState=sh.state; u.castCount=sh.count; u.castNets=sh.nets; strcpy(u.castNet,sh.net); memcpy(u.castList,sh.list,sizeof u.castList); strcpy(u.castDev,sh.dev); strcpy(u.castApp,i.appName); strcpy(u.castTitle,i.title);
    u.castCan=i.can; u.castMedia=i.media; u.castPlaying=i.playing; u.castPos=(uint32_t)i.pos; u.castDur=(uint32_t)i.dur; }
  xSemaphoreGive(lock_); return ch; }
bool castKey(uint8_t fn){ return running&&xQueueSend(keys,&fn,0)==pdTRUE; }
void castRest(bool on){ rest=on; }
void castPick(uint8_t i){ castKey(PICK|i); }
bool castHalt(){ quit=true; wifiStop=true; return !running; }
void castStop(){ quit=true; wifiStop=true; while(running) delay(5); wifiStop=false; radioOff(); }
#endif
