#include "src/astro/festivals.h"

Flags festivalFlags(int tithi, bool shukla, int masa) {
    Flags f = {false, false, false, false, false, false};
    f.ekadashi      = (tithi == 11);
    f.pradosh       = (tithi == 13);
    f.purnima       = (shukla && tithi == 15);
    f.amavasya      = (!shukla && tithi == 15);
    f.mahaShivratri = (masa == 11 && !shukla && tithi == 14); // Phalguna Krishna Chaturdashi
    return f;
}
