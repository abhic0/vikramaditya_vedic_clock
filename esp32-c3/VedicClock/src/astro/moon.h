#pragma once

// Apparent ecliptic longitude of the Moon (degrees, [0,360)).
// T = Julian centuries since J2000.0. Meeus ch.47 (truncated series, ~0.02 deg).
double moonLongitude(double T);
