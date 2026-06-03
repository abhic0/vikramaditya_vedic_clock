#include "src/astro/names.h"

// Active language: 0 = English/transliteration, 1 = Hindi (Devanagari UTF-8).
static uint8_t s_lang = 0;
void    setLanguage(uint8_t lang) { s_lang = (lang > 1) ? 0 : lang; }
uint8_t currentLanguage()         { return s_lang; }

static const char* kTithi[14] = {
    "Pratipada", "Dwitiya", "Tritiya", "Chaturthi", "Panchami", "Shashthi",
    "Saptami", "Ashtami", "Navami", "Dashami", "Ekadashi", "Dwadashi",
    "Trayodashi", "Chaturdashi"
};
static const char* kTithiHi[14] = {
    "प्रतिपदा", "द्वितीया",
    "तृतीया", "चतुर्थी",
    "पंचमी", "षष्ठी", "सप्तमी",
    "अष्टमी", "नवमी", "दशमी",
    "एकादशी", "द्वादशी",
    "त्रयोदशी", "चतुर्दशी"
};

const char* tithiName(int tithi, bool shukla) {
    if (tithi >= 1 && tithi <= 14) return s_lang ? kTithiHi[tithi - 1] : kTithi[tithi - 1];
    if (tithi == 15) {
        if (s_lang) return shukla ? "पूर्णिमा"   // Purnima
                                  : "अमावस्या"; // Amavasya
        return shukla ? "Purnima" : "Amavasya";
    }
    return "-";
}

const char* pakshaName(bool shukla) {
    if (s_lang) return shukla ? "शुक्ल" : "कृष्ण";
    return shukla ? "Shukla" : "Krishna";
}

static const char* kNak[27] = {
    "Ashwini", "Bharani", "Krittika", "Rohini", "Mrigashira", "Ardra",
    "Punarvasu", "Pushya", "Ashlesha", "Magha", "Purva Phalguni",
    "Uttara Phalguni", "Hasta", "Chitra", "Swati", "Vishakha", "Anuradha",
    "Jyeshtha", "Mula", "Purva Ashadha", "Uttara Ashadha", "Shravana",
    "Dhanishta", "Shatabhisha", "Purva Bhadrapada", "Uttara Bhadrapada", "Revati"
};
static const char* kNakHi[27] = {
    "अश्विनी", "भरणी", "कृत्तिका",
    "रोहिणी", "मृगशिरा", "आर्द्रा",
    "पुनर्वसु", "पुष्य", "आश्लेषा",
    "मघा", "पूर्वा फाल्गुनी",
    "उत्तरा फाल्गुनी", "हस्त",
    "चित्रा", "स्वाति", "विशाखा",
    "अनुराधा", "ज्येष्ठा", "मूल",
    "पूर्वाषाढ़ा", "उत्तराषाढ़ा",
    "श्रवण", "धनिष्ठा", "शतभिषा",
    "पूर्व भाद्रपद", "उत्तर भाद्रपद",
    "रेवती"
};

const char* nakshatraName(int n) {
    if (n >= 1 && n <= 27) return s_lang ? kNakHi[n - 1] : kNak[n - 1];
    return "-";
}

// Yoga and Karana are kept transliterated in both languages (technical terms).
static const char* kYoga[27] = {
    "Vishkambha", "Priti", "Ayushman", "Saubhagya", "Shobhana", "Atiganda",
    "Sukarma", "Dhriti", "Shula", "Ganda", "Vriddhi", "Dhruva", "Vyaghata",
    "Harshana", "Vajra", "Siddhi", "Vyatipata", "Variyana", "Parigha", "Shiva",
    "Siddha", "Sadhya", "Shubha", "Shukla", "Brahma", "Indra", "Vaidhriti"
};

const char* yogaName(int y) {
    if (y >= 1 && y <= 27) return kYoga[y - 1];
    return "-";
}

static const char* kKarana[11] = {
    "Bava", "Balava", "Kaulava", "Taitila", "Gara", "Vanija", "Vishti",
    "Shakuni", "Chatushpada", "Naga", "Kimstughna"
};

const char* karanaName(int k) {
    if (k >= 0 && k <= 10) return kKarana[k];
    return "-";
}

static const char* kVara[7] = {
    "Ravivara", "Somavara", "Mangalavara", "Budhavara",
    "Guruvara", "Shukravara", "Shanivara"
};
static const char* kVaraHi[7] = {
    "रविवार", "सोमवार",
    "मंगलवार", "बुधवार",
    "गुरुवार", "शुक्रवार",
    "शनिवार"
};

const char* varaName(int weekday) {
    if (weekday >= 0 && weekday <= 6) return s_lang ? kVaraHi[weekday] : kVara[weekday];
    return "-";
}

static const char* kRashi[12] = {
    "Mesha", "Vrishabha", "Mithuna", "Karka", "Simha", "Kanya",
    "Tula", "Vrischika", "Dhanu", "Makara", "Kumbha", "Meena"
};
static const char* kRashiHi[12] = {
    "मेष", "वृषभ", "मिथुन", "कर्क",
    "सिंह", "कन्या", "तुला", "वृश्चिक",
    "धनु", "मकर", "कुंभ", "मीन"
};

const char* rashiName(int r) {
    if (r >= 0 && r <= 11) return s_lang ? kRashiHi[r] : kRashi[r];
    return "-";
}

int rashiOf(double lonDeg) {
    double s = lonDeg;
    while (s < 0) s += 360.0;
    while (s >= 360.0) s -= 360.0;
    return (int)(s / 30.0); // 0=Mesha .. 11=Meena
}
