#pragma once

// Apparent ecliptic longitude of the Sun (degrees, [0,360)).
// T = Julian centuries since J2000.0. Meeus ch.25 (low precision).
double sunApparentLongitude(double T);
