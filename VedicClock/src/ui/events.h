#pragma once

// User input events produced by the Input layer and consumed by the UiManager.
enum class Ev {
    None,
    RotCW,     // encoder clockwise
    RotCCW,    // encoder counter-clockwise
    Enter,     // encoder push
    Back,      // button 1
    Home,      // button 2 (short press)
    HomeLong   // button 2 (long press) -> open menu
};
