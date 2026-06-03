#include "src/content/guide.h"
#include <stddef.h>

const GuideEntry MUHURTA_GUIDE[] = {
    { "Brahma Muhurta", "Auspicious",
      "Wake before sunrise; meditate, do pranayama, yoga, study scripture. The mind is calm and sattvic.",
      "Don't keep sleeping through it; avoid heavy food or arguments.",
      "Roughly the 96 minutes before sunrise; the best window for spiritual practice." },

    { "Abhijit Muhurta", "Auspicious",
      "Begin important work, sign, purchase, or start a journey. Considered victorious and defect-removing.",
      "Avoid travel toward the south; some traditions skip it on Wednesday.",
      "About 48 minutes centered on local solar noon." },

    { "Rahu Kaal", "Inauspicious",
      "Continue routine work, chanting and prayer are fine.",
      "Avoid starting new ventures, travel, marriage talks, large transactions or signing deals.",
      "One eighth of daytime; its slot shifts by weekday." },

    { "Yamaganda", "Inauspicious",
      "Ordinary daily tasks are acceptable.",
      "Avoid beginning auspicious activities, journeys or new undertakings.",
      "A daytime eighth ruled by Yama; timing varies by weekday." },

    { "Gulika Kaal", "Inauspicious",
      "Routine and maintenance work only.",
      "Avoid important beginnings; results started now are said to recur.",
      "A daytime eighth ruled by Gulika (son of Saturn)." },

    { "Durmuhurtam", "Inauspicious",
      "Keep to neutral, non-critical activity.",
      "Avoid important or auspicious work and decisions.",
      "Short inauspicious muhurta(s) of the day; varies by weekday." },

    { "Pradosh Kaal", "Devotional",
      "Worship Lord Shiva at twilight; light a lamp. Especially powerful on Trayodashi.",
      "Avoid neglecting evening sandhya / prayer.",
      "The roughly 2-hour twilight window straddling sunset." },

    { "Choghadiya", "Mixed",
      "Use Amrit, Shubh, Labh and Char segments for travel and good work.",
      "Avoid Rog, Kaal and Udveg segments for important starts.",
      "Day and night are each split into auspicious/inauspicious segments." },
};

const int MUHURTA_GUIDE_COUNT = sizeof(MUHURTA_GUIDE) / sizeof(MUHURTA_GUIDE[0]);

static const GuideEntry kTithiGeneric = {
    "Tithi", "Neutral",
    "Follow your regular practice and duties.",
    "No special restriction noted.",
    "Most tithis carry no special vrat; see specific tithis for observances."
};

static const GuideEntry kEkadashi = {
    "Ekadashi", "Vrat (Vishnu)",
    "Fast, do japa and charity, read scripture, stay awake in devotion.",
    "Avoid grains, rice and beans; avoid daytime sleep and quarrels.",
    "Occurs in both pakshas; break the fast on Dwadashi within the proper window."
};
static const GuideEntry kDwadashi = {
    "Dwadashi", "Paran",
    "Break the Ekadashi fast (paran) within the correct window; give charity.",
    "Don't delay paran past its end time.",
    "The twelfth tithi, following Ekadashi."
};
static const GuideEntry kTrayodashi = {
    "Trayodashi", "Pradosh (Shiva)",
    "Observe Pradosh Vrat; worship Shiva at twilight, light a lamp.",
    "Avoid neglecting the twilight worship.",
    "Especially auspicious for Shiva devotees."
};
static const GuideEntry kChaturdashi = {
    "Chaturdashi", "Shiva / Rikta",
    "Krishna paksha: observe Masik Shivratri.",
    "Avoid starting new ventures (a rikta tithi).",
    "Maha Shivratri falls on Phalguna Krishna Chaturdashi."
};
static const GuideEntry kPurnima = {
    "Purnima", "Full Moon",
    "Satyanarayan puja, charity, fasting, festivals.",
    "Avoid overexertion; emotions run high on full moon.",
    "The fifteenth tithi of the bright (Shukla) paksha."
};
static const GuideEntry kAmavasya = {
    "Amavasya", "New Moon",
    "Perform ancestor rites (tarpan / shraddha), quiet reflection.",
    "Avoid starting new or auspicious ventures.",
    "The fifteenth tithi of the dark (Krishna) paksha."
};

const GuideEntry* tithiObservance(int tithi, bool shukla) {
    if (tithi == 11) return &kEkadashi;
    if (tithi == 12) return &kDwadashi;
    if (tithi == 13) return &kTrayodashi;
    if (tithi == 14) return &kChaturdashi;
    if (tithi == 15) return shukla ? &kPurnima : &kAmavasya;
    return &kTithiGeneric;
}
