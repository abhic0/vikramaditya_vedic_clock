#pragma once
#include "src/ui/events.h"

// Pin assignments for the ESP32-C3 Super Mini (see docs/wiring).
// The module exposes the encoder (a/b/push) and a single button (K0):
//   encoder 'a'    = CLK
//   encoder 'b'    = DT
//   encoder 'push' = SW  -> Enter
//   'K0' button    -> Back (short press) / Home (long press)
#define PIN_ENC_CLK 0    // module 'a'
#define PIN_ENC_DT  1    // module 'b'
#define PIN_ENC_SW  20   // module 'push' (C3 GPIO20 / RX)
#define PIN_BTN_K0  21   // module 'K0'   (C3 GPIO21 / TX)

class Input {
public:
    void begin();
    // Returns at most one event per call (rotation has priority, then buttons).
    Ev poll();
};
