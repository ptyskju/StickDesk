// Het antwoord op een naamvraag op het eigen netwerk van StickDesk: elke naam leidt naar StickDesk, dan opent de telefoon vanzelf de pagina.
// De DNSServer uit de Arduino-bibliotheek zegt "bestaat niet" zodra een vraag extra gegevens heeft (EDNS), en stuurt een IPv4-adres op een vraag naar IPv6.
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
enum { APDNS_MAX = 288 };                                  // kop 12 + naam 255 + soort 4 + antwoord 16
// q: de vraag, o: ruimte voor APDNS_MAX bytes. Geeft de lengte van het antwoord, 0 = niet antwoorden.
static size_t apDns(const uint8_t* q, size_t n, const uint8_t ip[4], uint8_t* o) {
  if (n < 17 || (q[2] & 0xF8) || q[4] || q[5] != 1) return 0;   // alleen een gewone vraag, met één naam
  size_t e = 12; while (e < n && q[e]) { if (q[e] > 63) return 0; e += q[e] + 1; }
  if (e + 5 > n || e - 12 > 254) return 0; e += 5;
  memcpy(o, q, e); o[2] = 0x84 | (q[2] & 1); o[3] = 0x80; memset(o + 6, 0, 6);
  if (o[e-4] || o[e-3] != 1 || o[e-2] || o[e-1] != 1) return e;   // geen IPv4 gevraagd: de naam bestaat, maar zo'n adres is er niet
  static const uint8_t a[] = {0xC0, 12, 0, 1, 0, 1, 0, 0, 0, 60, 0, 4}; o[7] = 1; memcpy(o + e, a, 12); memcpy(o + e + 12, ip, 4); return e + 16;
}
