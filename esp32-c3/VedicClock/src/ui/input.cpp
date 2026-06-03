#include "src/ui/input.h"
#include <Arduino.h>
#include <AiEsp32RotaryEncoder.h>

// Single file-static encoder instance (the library is ISR/global oriented).
static AiEsp32RotaryEncoder encoder(PIN_ENC_CLK, PIN_ENC_DT, PIN_ENC_SW, -1, 4);

static void IRAM_ATTR readEncoderISR() { encoder.readEncoder_ISR(); }

// K0 button state with short/long-press detection (active-low, internal pull-up).
static int      lastK0 = HIGH;
static uint32_t k0DownAt = 0;
static bool     k0LongFired = false;

void Input::begin() {
    encoder.begin();
    encoder.setup(readEncoderISR);
    encoder.setBoundaries(-100000, 100000, false);
    encoder.setAcceleration(120);

    pinMode(PIN_BTN_K0, INPUT_PULLUP);
}

Ev Input::poll() {
    // 1) Rotation
    if (encoder.encoderChanged()) {
        // readEncoder() accumulates; compare against a static baseline.
        static long base = 0;
        long now = encoder.readEncoder();
        long d = now - base;
        base = now;
        if (d > 0) return Ev::RotCW;
        if (d < 0) return Ev::RotCCW;
    }

    // 2) Encoder button -> Enter
    if (encoder.isEncoderButtonClicked()) {
        return Ev::Enter;
    }

    // 3) K0 button: short press = Back, long press (>700ms) = Home
    int k = digitalRead(PIN_BTN_K0);
    if (lastK0 == HIGH && k == LOW) {            // pressed
        k0DownAt = millis();
        k0LongFired = false;
        lastK0 = k;
    } else if (lastK0 == LOW && k == LOW) {      // held
        if (!k0LongFired && millis() - k0DownAt > 700) {
            k0LongFired = true;
            lastK0 = k;
            return Ev::Home;
        }
    } else if (lastK0 == LOW && k == HIGH) {     // released
        lastK0 = k;
        if (!k0LongFired) return Ev::Back;
    }

    return Ev::None;
}
