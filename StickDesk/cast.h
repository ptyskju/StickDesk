// Chromecast via het eigen wifi-netwerk: zoeken, verbinden en bedienen in een eigen taak, zodat het scherm doorloopt.
#pragma once
#include "ui.h"
#if DESK_CAST
void castStart(bool warm=false);          // warm: alvast verbinden met het vorige apparaat, en ophouden als dat niet lukt
void castRest(bool on);                   // zuiniger verbonden blijven zolang niemand kijkt
bool castTick(Ui& u);                     // neemt de toestand over; true als er iets te tekenen valt
bool castKey(uint8_t fn);                 // CAST_PLAY t/m CAST_DEVICE
void castPick(uint8_t i);                 // keuze uit u.castList
bool castHalt();                          // vraagt de taak op te houden, zonder te wachten; true: hij is klaar. Daarna castStop()
void castStop();                          // wacht tot de taak klaar is en zet wifi uit
#else
inline void castStart(bool=false){} inline void castRest(bool){} inline bool castTick(Ui&){ return false; } inline bool castKey(uint8_t){ return false; } inline void castPick(uint8_t){} inline bool castHalt(){ return true; } inline void castStop(){}
#endif
