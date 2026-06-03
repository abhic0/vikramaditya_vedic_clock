#pragma once
#include "src/ui/events.h"

// Pin assignments for the 2.4" ST7789 + EC11 combo module (see docs/wiring).
// The module exposes the encoder (a/b/push) and a single button (K0):
//   encoder 'a'    = CLK
//   encoder 'b'    = DT
//   encoder 'push' = SW  -> Enter
//   'K0' button    -> Back (short press) / Home (long press)
#define PIN_ENC_CLK 25   // module 'a'
#define PIN_ENC_DT  26   // module 'b'
#define PIN_ENC_SW  27   // module 'push'
#define PIN_BTN_K0  33   // module 'K0'

class Input {
public:
    void begin();
    // Returns at most one event per call (rotation has priority, then buttons).
    Ev poll();
};
