#pragma once
#include "src/astro/types.h"

// Derive vrat/festival flags from tithi (1..15 within paksha), paksha, and masa.
// Phalguna = masa index 11. sankranti is set by the snapshot assembler (needs
// the previous day's solar sign), so it is left false here.
Flags festivalFlags(int tithi, bool shukla, int masa);
