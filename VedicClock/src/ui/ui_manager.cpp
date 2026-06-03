#include "src/ui/ui_manager.h"
#include "src/ui/widgets.h"
#include "src/content/guide.h"
#include "src/astro/names.h"
#include "src/astro/calendar.h"
#include "src/astro/muhurta.h"
#include "src/astro/snapshot.h"
#include <Arduino.h>
#include <WiFi.h>
#include <stdio.h>
#include <string.h>

static const char* kMenuItems[] = {
    "Panchang Details", "Muhurta & Tithi Guide", "Settings", "About"
};
static const int kMenuCount = 4;

void UiManager::begin(TFT_eSPI* tft, Settings* cfg, TimeKeeper* tk,
                      Provisioning* prov, Ota* ota) {
    tft_ = tft; cfg_ = cfg; tk_ = tk; prov_ = prov; ota_ = ota;
    screen_ = ScreenId::Home;
    forceFull_ = true;
}

void UiManager::addFace(Face* f) {
    if (faceCount_ < UI_MAX_FACES) faces_[faceCount_++] = f;
}

void UiManager::moveSel(int& sel, int delta, int count) {
    sel += delta;
    if (sel < 0) sel = count - 1;
    if (sel >= count) sel = 0;
}

void UiManager::enterFace() {
    if (faceCount_ == 0) return;
    int id = cfg_->faceId % faceCount_;
    (void)id;
}

void UiManager::showMessage(const char* l1, const char* l2) {
    tft_->fillScreen(COL_BG);
    tft_->setTextDatum(MC_DATUM);
    tft_->setTextColor(COL_ACCENT, COL_BG);
    tft_->setTextFont(4);
    tft_->drawString(l1, tft_->width() / 2, tft_->height() / 2 - 14);
    tft_->setTextColor(COL_FG, COL_BG);
    tft_->setTextFont(2);
    if (l2) tft_->drawString(l2, tft_->width() / 2, tft_->height() / 2 + 14);
    tft_->setTextDatum(TL_DATUM);
}

int UiManager::currentFaceIndex() {
    if (faceCount_ <= 0) return 0;
    if (cfg_->faceId >= 0 && cfg_->faceId < faceCount_) return cfg_->faceId;
    // "Auto": rotate between faces every ~3.5 minutes.
    uint32_t slot = millis() / 210000UL;
    return (int)(slot % (uint32_t)faceCount_);
}

void UiManager::onSnapshot(const PanchangSnapshot& s) {
    setLanguage(cfg_->lang);
    snap_ = s;
    if (screen_ == ScreenId::Home && faceCount_ > 0) {
        int idx = currentFaceIndex();
        bool switched = (idx != shownFace_);
        bool full = forceFull_ || switched || (s.minute != lastMin_);
        faces_[idx]->draw(*tft_, snap_, *cfg_, infoCard_, full);
        shownFace_ = idx;
        lastMin_ = s.minute;
        forceFull_ = false;
    }
}

void UiManager::handle(Ev e) {
    if (e == Ev::None) return;

    // Global: Home jumps to the face; long-press opens the menu.
    if (e == Ev::Home) { screen_ = ScreenId::Home; forceFull_ = true; onSnapshot(snap_); return; }
    if (e == Ev::HomeLong) { screen_ = ScreenId::Menu; menuSel_ = 0; drawCurrent(); return; }

    switch (screen_) {
    case ScreenId::Home:
        if (e == Ev::Enter) { screen_ = ScreenId::Menu; menuSel_ = 0; drawCurrent(); }
        else if (e == Ev::RotCW)  { infoCard_ = (infoCard_ + 1) % 3; forceFull_ = true; onSnapshot(snap_); }
        else if (e == Ev::RotCCW) { infoCard_ = (infoCard_ + 2) % 3; forceFull_ = true; onSnapshot(snap_); }
        else if (e == Ev::Back)   { /* already home */ }
        break;

    case ScreenId::Menu:
        if (e == Ev::RotCW)  { moveSel(menuSel_, +1, kMenuCount); drawCurrent(); }
        else if (e == Ev::RotCCW) { moveSel(menuSel_, -1, kMenuCount); drawCurrent(); }
        else if (e == Ev::Back) { screen_ = ScreenId::Home; forceFull_ = true; onSnapshot(snap_); }
        else if (e == Ev::Enter) {
            switch (menuSel_) {
                case 0: screen_ = ScreenId::PanchangDetails; pdScroll_ = 0; break;
                case 1: screen_ = ScreenId::GuideList; guideSel_ = 0; break;
                case 2: screen_ = ScreenId::Settings; settingsSel_ = 0; break;
                default: screen_ = ScreenId::About; break;
            }
            drawCurrent();
        }
        break;

    case ScreenId::PanchangDetails:
        if (e == Ev::RotCW)  { pdScroll_++; drawCurrent(); }
        else if (e == Ev::RotCCW) { if (pdScroll_ > 0) pdScroll_--; drawCurrent(); }
        else if (e == Ev::Back) { screen_ = ScreenId::Menu; drawCurrent(); }
        break;

    case ScreenId::GuideList: {
        int total = MUHURTA_GUIDE_COUNT + 1; // + today's tithi
        if (e == Ev::RotCW)  { moveSel(guideSel_, +1, total); drawCurrent(); }
        else if (e == Ev::RotCCW) { moveSel(guideSel_, -1, total); drawCurrent(); }
        else if (e == Ev::Back) { screen_ = ScreenId::Menu; drawCurrent(); }
        else if (e == Ev::Enter) { screen_ = ScreenId::GuideDetail; detailScroll_ = 0; drawCurrent(); }
        break;
    }

    case ScreenId::GuideDetail:
        if (e == Ev::RotCW)  { detailScroll_++; drawCurrent(); }
        else if (e == Ev::RotCCW) { if (detailScroll_ > 0) detailScroll_--; drawCurrent(); }
        else if (e == Ev::Back) { screen_ = ScreenId::GuideList; drawCurrent(); }
        break;

    case ScreenId::Settings:
        if (e == Ev::RotCW)  { moveSel(settingsSel_, +1, 12); drawCurrent(); }
        else if (e == Ev::RotCCW) { moveSel(settingsSel_, -1, 12); drawCurrent(); }
        else if (e == Ev::Back) { screen_ = ScreenId::Menu; drawCurrent(); }
        else if (e == Ev::Enter) {
            switch (settingsSel_) {
                case 0: cfg_->h24 = !cfg_->h24; settingsSave(*cfg_); break;
                case 1: { // cycle brightness presets
                    const uint8_t pre[4] = {40, 120, 200, 255};
                    int idx = 0; for (int i = 0; i < 4; ++i) if (cfg_->brightness >= pre[i]) idx = i;
                    cfg_->brightness = pre[(idx + 1) % 4]; settingsSave(*cfg_);
                    break; }
                case 2: cfg_->autoDim = !cfg_->autoDim; settingsSave(*cfg_); break;
                case 3: screen_ = ScreenId::LocSelect; locSel_ = 0; break;
                case 4: { // WiFi portal (blocking)
                    showMessage("WiFi Setup", "Join AP: VedicClock-setup");
                    prov_->openPortal(*cfg_);
                    tk_->setTz(cfg_->active().tz);
                    break; }
                case 5: if (faceCount_ > 0) { cfg_->faceId = (cfg_->faceId + 1) % (faceCount_ + 1); settingsSave(*cfg_); } break;
                case 6: cfg_->cosmicBg = (cfg_->cosmicBg + 1) % 4; settingsSave(*cfg_); break;
                case 7: cfg_->lang = cfg_->lang ? 0 : 1; setLanguage(cfg_->lang); settingsSave(*cfg_); break;
                case 8: screen_ = ScreenId::OtaInfo; break;
                case 9: screen_ = ScreenId::About; break;
                case 10: screen_ = ScreenId::ResetConfirm; break;
                default: screen_ = ScreenId::Menu; break;
            }
            drawCurrent();
        }
        break;

    case ScreenId::LocSelect: {
        int total = cfg_->locCount + 2; // locations + "Edit Active" + "Back"
        if (e == Ev::RotCW)  { moveSel(locSel_, +1, total); drawCurrent(); }
        else if (e == Ev::RotCCW) { moveSel(locSel_, -1, total); drawCurrent(); }
        else if (e == Ev::Back) { screen_ = ScreenId::Settings; drawCurrent(); }
        else if (e == Ev::Enter) {
            if (locSel_ < cfg_->locCount) { cfg_->activeLoc = locSel_; settingsSave(*cfg_);
                                            tk_->setTz(cfg_->active().tz); }
            else if (locSel_ == cfg_->locCount) { screen_ = ScreenId::LocEdit; locEditField_ = 0; }
            else { screen_ = ScreenId::Settings; }
            drawCurrent();
        }
        break;
    }

    case ScreenId::LocEdit: {
        StoredLoc& L = cfg_->locs[cfg_->activeLoc];
        if (e == Ev::RotCW)  { if (locEditField_ == 0) L.lat += 0.05; else L.lon += 0.05; drawCurrent(); }
        else if (e == Ev::RotCCW) { if (locEditField_ == 0) L.lat -= 0.05; else L.lon -= 0.05; drawCurrent(); }
        else if (e == Ev::Enter) { locEditField_ ^= 1; drawCurrent(); }
        else if (e == Ev::Back) { settingsSave(*cfg_); screen_ = ScreenId::Settings; drawCurrent(); }
        break;
    }

    case ScreenId::OtaInfo:
        if (e == Ev::Back) { screen_ = ScreenId::Settings; drawCurrent(); }
        break;

    case ScreenId::About:
        if (e == Ev::Back) { screen_ = ScreenId::Menu; drawCurrent(); }
        break;

    case ScreenId::ResetConfirm:
        if (e == Ev::Enter) {
            showMessage("Factory reset", "Erasing & rebooting...");
            settingsErase();          // wipe our NVS settings
            prov_->factoryReset();     // wipe stored WiFi credentials
            delay(800);
            ESP.restart();             // reboot into first-run state
        } else if (e == Ev::Back) {
            screen_ = ScreenId::Settings; drawCurrent();
        }
        break;
    }
}

void UiManager::drawCurrent() {
    setLanguage(cfg_->lang);
    switch (screen_) {
        case ScreenId::Home: forceFull_ = true; onSnapshot(snap_); break;
        case ScreenId::Menu: drawMenu(); break;
        case ScreenId::PanchangDetails: drawPanchangDetails(); break;
        case ScreenId::GuideList: drawGuideList(); break;
        case ScreenId::GuideDetail: drawGuideDetail(); break;
        case ScreenId::Settings: drawSettings(); break;
        case ScreenId::LocSelect: drawLocSelect(); break;
        case ScreenId::LocEdit: drawLocEdit(); break;
        case ScreenId::OtaInfo: drawOtaInfo(); break;
        case ScreenId::About: drawAbout(); break;
        case ScreenId::ResetConfirm: drawResetConfirm(); break;
    }
}

void UiManager::drawMenu() {
    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, "Menu");
    widgets::listMenu(*tft_, kMenuItems, kMenuCount, menuSel_, 0, 7);
}

void UiManager::drawPanchangDetails() {
    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, "Panchang Details");

    char lines[14][40];
    int n = 0;
    snprintf(lines[n++], 40, "Vara: %s", varaName(snap_.vara));
    snprintf(lines[n++], 40, "Paksha: %s", pakshaName(snap_.shukla));
    snprintf(lines[n++], 40, "Tithi: %s", tithiName(snap_.tithi, snap_.shukla));
    snprintf(lines[n++], 40, "Nakshatra: %s", nakshatraName(snap_.nakshatra));
    snprintf(lines[n++], 40, "Yoga: %s", yogaName(snap_.yoga));
    snprintf(lines[n++], 40, "Karana: %s", karanaName(snap_.karana));
    snprintf(lines[n++], 40, "Masa: %s", masaName(snap_.masa));
    snprintf(lines[n++], 40, "Ritu: %s", rituName(snap_.ritu));
    snprintf(lines[n++], 40, "Ayana: %s", snap_.uttarayana ? "Uttarayana" : "Dakshinayana");
    snprintf(lines[n++], 40, "Vikram Samvat: %d", snap_.vsYear);
    snprintf(lines[n++], 40, "Sun lon: %.2f", snap_.sunLon);
    snprintf(lines[n++], 40, "Moon lon: %.2f", snap_.moonLon);

    const int rowH = 18, top = 32, visible = 11;
    if (pdScroll_ > n - 1) pdScroll_ = n - 1;
    tft_->setTextFont(2);
    tft_->setTextColor(COL_FG, COL_BG);
    tft_->setTextDatum(TL_DATUM);
    for (int i = 0; i < visible && (pdScroll_ + i) < n; ++i)
        tft_->drawString(lines[pdScroll_ + i], 8, top + i * rowH);
}

void UiManager::drawGuideList() {
    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, "Muhurta & Tithi Guide");

    int total = MUHURTA_GUIDE_COUNT + 1;
    const char* items[MUHURTA_GUIDE_MAX + 1];
    for (int i = 0; i < MUHURTA_GUIDE_COUNT; ++i) items[i] = MUHURTA_GUIDE[i].title;
    items[MUHURTA_GUIDE_COUNT] = "Today's Tithi";

    int top = 0;
    if (guideSel_ >= 7) top = guideSel_ - 6;
    widgets::listMenu(*tft_, items, total, guideSel_, top, 7);
}

void UiManager::drawGuideDetail() {
    const GuideEntry* g;
    if (guideSel_ < MUHURTA_GUIDE_COUNT) g = &MUHURTA_GUIDE[guideSel_];
    else g = tithiObservance(snap_.tithi, snap_.shukla);

    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, g->title);

    char body[512];
    snprintf(body, sizeof(body),
             "Nature: %s\nDo: %s\nAvoid: %s\nNote: %s",
             g->nature, g->doText, g->dontText, g->precaution);
    widgets::scrollText(*tft_, body, 8, 32, tft_->width() - 16, detailScroll_);
}

void UiManager::drawSettings() {
    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, "Settings");

    static const char* kCosmic[4] = {"Off", "Splash", "Faces", "Both"};

    const char* faceLabel = "-";
    if (faceCount_ > 0)
        faceLabel = (cfg_->faceId >= faceCount_) ? "Auto" : faces_[cfg_->faceId]->name();

    char it[12][32];
    snprintf(it[0], 32, "Time: %s", cfg_->h24 ? "24h" : "12h");
    snprintf(it[1], 32, "Brightness: %d", cfg_->brightness);
    snprintf(it[2], 32, "Auto-dim: %s", cfg_->autoDim ? "On" : "Off");
    snprintf(it[3], 32, "Location: %s", cfg_->active().name);
    snprintf(it[4], 32, "WiFi Setup");
    snprintf(it[5], 32, "Face: %s", faceLabel);
    snprintf(it[6], 32, "Cosmic BG: %s", kCosmic[cfg_->cosmicBg & 3]);
    snprintf(it[7], 32, "Language: %s", cfg_->lang ? "Hindi" : "English");
    snprintf(it[8], 32, "OTA Info");
    snprintf(it[9], 32, "About");
    snprintf(it[10], 32, "Factory Reset");
    snprintf(it[11], 32, "Back");

    const char* items[12];
    for (int i = 0; i < 12; ++i) items[i] = it[i];

    int top = 0;
    if (settingsSel_ >= 7) top = settingsSel_ - 6;
    widgets::listMenu(*tft_, items, 12, settingsSel_, top, 7);
}

void UiManager::drawLocSelect() {
    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, "Location");

    int total = cfg_->locCount + 2;
    char it[VCLOCK_MAX_LOCS + 2][32];
    for (int i = 0; i < cfg_->locCount; ++i) {
        snprintf(it[i], 32, "%s%s", (i == cfg_->activeLoc) ? "* " : "  ", cfg_->locs[i].name);
    }
    snprintf(it[cfg_->locCount], 32, "Edit Active (lat/lon)");
    snprintf(it[cfg_->locCount + 1], 32, "Back");

    const char* items[VCLOCK_MAX_LOCS + 2];
    for (int i = 0; i < total; ++i) items[i] = it[i];
    widgets::listMenu(*tft_, items, total, locSel_, 0, 7);
}

void UiManager::drawLocEdit() {
    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, "Edit Location");
    const StoredLoc& L = cfg_->locs[cfg_->activeLoc];

    char buf[40];
    tft_->setTextFont(2);
    tft_->setTextDatum(TL_DATUM);

    tft_->setTextColor(locEditField_ == 0 ? COL_ACCENT : COL_FG, COL_BG);
    snprintf(buf, sizeof(buf), "%sLatitude:  %.4f", locEditField_ == 0 ? "> " : "  ", L.lat);
    tft_->drawString(buf, 8, 48);

    tft_->setTextColor(locEditField_ == 1 ? COL_ACCENT : COL_FG, COL_BG);
    snprintf(buf, sizeof(buf), "%sLongitude: %.4f", locEditField_ == 1 ? "> " : "  ", L.lon);
    tft_->drawString(buf, 8, 72);

    tft_->setTextColor(COL_DIM, COL_BG);
    tft_->drawString("Rotate: change   Enter: next field", 8, 110);
    tft_->drawString("Back: save & return", 8, 130);
    tft_->drawString("(Use WiFi portal for exact entry)", 8, 150);
}

void UiManager::drawOtaInfo() {
    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, "Network / OTA");
    tft_->setTextFont(2);
    tft_->setTextDatum(TL_DATUM);

    char buf[40];
    bool up = (WiFi.status() == WL_CONNECTED);

    tft_->setTextColor(COL_FG, COL_BG);
    tft_->drawString("Web UI / Settings:", 8, 40);
    tft_->setTextColor(COL_ACCENT, COL_BG);
    if (up) { snprintf(buf, sizeof(buf), "http://%s", WiFi.localIP().toString().c_str());
              tft_->drawString(buf, 8, 60); }
    else      tft_->drawString("(WiFi not connected)", 8, 60);

    tft_->setTextColor(COL_FG, COL_BG);
    tft_->drawString("OTA hostname:", 8, 92);
    tft_->setTextColor(COL_ACCENT, COL_BG);
    tft_->drawString("vedicclock.local", 8, 112);

    tft_->setTextColor(COL_DIM, COL_BG);
    tft_->drawString("Open the URL in a browser to", 8, 150);
    tft_->drawString("view panchang & edit settings.", 8, 168);
    tft_->drawString("Back to return", 8, 196);
}

void UiManager::drawAbout() {
    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, "About");
    const char* body =
        "Vikramaditya Vedic Clock\nOffline panchang for your location.\n"
        "Computed values are guidance; confirm important muhurtas with a "
        "qualified almanac or astrologer. Accuracy ~1-2 min.";
    widgets::scrollText(*tft_, body, 8, 32, tft_->width() - 16, 0);
}

void UiManager::drawResetConfirm() {
    tft_->fillScreen(COL_BG);
    widgets::header(*tft_, "Factory Reset");
    tft_->setTextFont(2);
    tft_->setTextDatum(TL_DATUM);
    tft_->setTextColor(COL_BAD, COL_BG);
    tft_->drawString("Erase ALL settings and WiFi?", 8, 44);
    tft_->setTextColor(COL_FG, COL_BG);
    tft_->drawString("The clock will reboot and ask", 8, 72);
    tft_->drawString("for WiFi setup again, like new.", 8, 90);
    tft_->setTextColor(COL_ACCENT, COL_BG);
    tft_->drawString("Press encoder = ERASE", 8, 128);
    tft_->setTextColor(COL_DIM, COL_BG);
    tft_->drawString("Back = cancel", 8, 150);
}
