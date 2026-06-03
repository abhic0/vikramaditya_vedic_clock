#pragma once
#include <TFT_eSPI.h>
#include "src/ui/events.h"
#include "src/astro/types.h"
#include "src/store/settings.h"
#include "src/time/timekeeper.h"
#include "src/net/provisioning.h"
#include "src/net/ota.h"
#include "src/faces/face.h"

#define UI_MAX_FACES 4

// Owns the screen tree and routes input. The app feeds it a fresh snapshot once
// per second and forwards input events.
class UiManager {
public:
    void begin(TFT_eSPI* tft, Settings* cfg, TimeKeeper* tk,
               Provisioning* prov, Ota* ota);
    void addFace(Face* f);

    void onSnapshot(const PanchangSnapshot& s); // redraws home / keeps data fresh
    void handle(Ev e);                          // process one input event

    // Full-screen status message (boot, WiFi portal, OTA).
    void showMessage(const char* l1, const char* l2);

private:
    enum class ScreenId {
        Home, Menu, PanchangDetails, GuideList, GuideDetail,
        Settings, LocSelect, LocEdit, OtaInfo, About, ResetConfirm
    };

    void drawCurrent();
    void drawMenu();
    void drawPanchangDetails();
    void drawGuideList();
    void drawGuideDetail();
    void drawSettings();
    void drawLocSelect();
    void drawLocEdit();
    void drawOtaInfo();
    void drawAbout();
    void drawResetConfirm();

    void moveSel(int& sel, int delta, int count);
    void enterFace();
    int  currentFaceIndex();   // resolves fixed face id or time-based Auto rotation

    TFT_eSPI*     tft_  = nullptr;
    Settings*     cfg_  = nullptr;
    TimeKeeper*   tk_   = nullptr;
    Provisioning* prov_ = nullptr;
    Ota*          ota_  = nullptr;

    Face* faces_[UI_MAX_FACES] = {nullptr};
    int   faceCount_ = 0;

    PanchangSnapshot snap_{};
    ScreenId screen_ = ScreenId::Home;

    int  menuSel_ = 0;
    int  settingsSel_ = 0;
    int  guideSel_ = 0;
    int  detailScroll_ = 0;
    int  pdScroll_ = 0;
    int  locSel_ = 0;
    int  locEditField_ = 0;   // 0 = lat, 1 = lon
    int  infoCard_ = 0;

    int  lastMin_ = -1;
    int  shownFace_ = -1;     // which face index is currently drawn (for Auto)
    bool forceFull_ = true;
};
