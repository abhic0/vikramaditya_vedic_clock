#pragma once
#include "src/astro/types.h"

// Build a full PanchangSnapshot for a UTC epoch (seconds) at a location.
// tzOffsetHr is the location's UTC offset in hours at that instant (incl. DST);
// the caller (timekeeper) supplies it so this stays free of platform time APIs.
PanchangSnapshot buildSnapshot(long long utcEpoch, double tzOffsetHr, GeoLoc loc);

// Format the full traditional date line into buf.
// e.g. "VS 2083 Uttarayana Grishma Jyeshtha Shukla Tritiya Mangalavara Punarvasu"
void sankalpaString(const PanchangSnapshot& s, char* buf, int len);
