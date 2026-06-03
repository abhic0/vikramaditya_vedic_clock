#pragma once

// Vikram Samvat year for a Gregorian date (Chaitra new year ~ Mar 22 approx).
int vikramSamvatYear(int y, int m, int d);

// Sun moving north (Uttarayana) vs south (Dakshinayana).
bool isUttarayana(double sunLon);

// Approximate lunar month index 0..11 (0=Chaitra) from the Sun's longitude.
int masaFromSun(double sunLon);

// Season index 0..5 from the lunar-month index.
int rituFromMasa(int masa);

const char* rituName(int ritu);
const char* masaName(int masa);
