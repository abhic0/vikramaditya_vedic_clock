#pragma once

// One guide topic: a window or observance with do/don't and a precaution.
struct GuideEntry {
    const char* title;
    const char* nature;       // "Auspicious" / "Inauspicious" / "Devotional" / ...
    const char* doText;
    const char* dontText;
    const char* precaution;
};

// Special muhurtas / day windows (Brahma, Abhijit, Rahu Kaal, ...).
// MUHURTA_GUIDE_MAX is a compile-time upper bound for fixed-size arrays;
// MUHURTA_GUIDE_COUNT is the actual runtime entry count.
#define MUHURTA_GUIDE_MAX 16
extern const GuideEntry MUHURTA_GUIDE[];
extern const int MUHURTA_GUIDE_COUNT;

// Observance text for the current tithi (1..15 within the paksha).
const GuideEntry* tithiObservance(int tithi, bool shukla);
