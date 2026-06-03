#pragma once
#include <TFT_eSPI.h>

// Boot sequence: "APRT Chopras present" -> title + emblem/Ganesha -> returns.
// cosmic = true draws a cosmic (starfield + nebula) background behind the intros.
namespace splash {
void show(TFT_eSPI& tft, bool cosmic);
}
