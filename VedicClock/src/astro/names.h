#pragma once
#include <stdint.h>

// Language selection for all name lookups. 0 = English/transliteration (Latin),
// 1 = Hindi (Devanagari, UTF-8 — requires a Devanagari-capable font to render).
void    setLanguage(uint8_t lang);
uint8_t currentLanguage();

// Name lookups shared by the UI and the snapshot (return the active language).
const char* tithiName(int tithi, bool shukla); // tithi 1..15 within paksha
const char* pakshaName(bool shukla);
const char* nakshatraName(int n);              // 1..27
const char* yogaName(int y);                   // 1..27
const char* karanaName(int k);                 // 0..10
const char* varaName(int weekday);             // 0=Sunday
const char* rashiName(int r);                  // 0..11 (Mesha..Meena)
int         rashiOf(double lonDeg);            // zodiac sign index for a longitude
