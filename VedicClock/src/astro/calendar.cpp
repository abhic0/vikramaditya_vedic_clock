#include "src/astro/calendar.h"
#include "src/astro/angles.h"
#include "src/astro/names.h"   // currentLanguage()

int vikramSamvatYear(int y, int m, int d) {
    // Chaitra Shukla Pratipada falls around 22 March (approximation).
    bool afterNewYear = (m > 3) || (m == 3 && d >= 22);
    return y + (afterNewYear ? 57 : 56);
}

bool isUttarayana(double sunLon) {
    double s = norm360(sunLon);
    return (s >= 270.0) || (s < 90.0);
}

// Lunar month named for the Sun's zodiac sign; offset so Sun in Aries -> Vaishakha.
int masaFromSun(double sunLon) {
    int sign = (int)(norm360(sunLon) / 30.0);   // 0=Aries..11=Pisces
    return (sign + 1) % 12;                      // 0=Chaitra..11=Phalguna
}

int rituFromMasa(int masa) {
    return (masa / 2) % 6;
}

static const char* kRitu[6] = {
    "Vasanta", "Grishma", "Varsha", "Sharad", "Hemanta", "Shishira"
};
static const char* kRituHi[6] = {
    "वसंत", "ग्रीष्म", "वर्षा", "शरद", "हेमंत", "शिशिर"
};

static const char* kMasa[12] = {
    "Chaitra", "Vaishakha", "Jyeshtha", "Ashadha", "Shravana", "Bhadrapada",
    "Ashwin", "Kartik", "Margashirsha", "Pausha", "Magha", "Phalguna"
};
static const char* kMasaHi[12] = {
    "चैत्र", "वैशाख", "ज्येष्ठ", "आषाढ़",
    "श्रावण", "भाद्रपद", "आश्विन", "कार्तिक",
    "मार्गशीर्ष", "पौष", "माघ", "फाल्गुन"
};

const char* rituName(int ritu) {
    if (ritu < 0 || ritu > 5) return "-";
    return currentLanguage() ? kRituHi[ritu] : kRitu[ritu];
}

const char* masaName(int masa) {
    if (masa < 0 || masa > 11) return "-";
    return currentLanguage() ? kMasaHi[masa] : kMasa[masa];
}
