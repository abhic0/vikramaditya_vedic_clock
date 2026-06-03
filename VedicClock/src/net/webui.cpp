#include "src/net/webui.h"
#include <WiFi.h>
#include <WebServer.h>
#include <WiFiManager.h>
#include <string.h>
#include "src/astro/names.h"
#include "src/astro/calendar.h"
#include "src/astro/muhurta.h"
#include "src/astro/snapshot.h"

// WebServer uses C-style handlers; route them through file-static state.
static WebServer server(80);
static Settings*               g_cfg  = nullptr;
static TimeKeeper*             g_tk   = nullptr;
static const PanchangSnapshot* g_snap = nullptr;

static String jsonSnapshot() {
    const PanchangSnapshot& s = *g_snap;
    char sankalpa[160];
    sankalpaString(s, sankalpa, sizeof(sankalpa));

    const char* fest = "";
    if (s.flags.mahaShivratri) fest = "Maha Shivratri";
    else if (s.flags.ekadashi) fest = "Ekadashi";
    else if (s.flags.purnima)  fest = "Purnima";
    else if (s.flags.amavasya) fest = "Amavasya";
    else if (s.flags.pradosh)  fest = "Pradosh";
    else if (s.flags.sankranti) fest = "Sankranti";

    char buf[1000];
    snprintf(buf, sizeof(buf),
        "{"
        "\"time\":\"%02d:%02d:%02d\",\"date\":\"%04d-%02d-%02d\",\"vara\":\"%s\","
        "\"ghati\":\"%02d:%02d:%02d\",\"muhurta\":\"%s\",\"muhurtaRating\":%d,"
        "\"paksha\":\"%s\",\"tithi\":\"%s\",\"nakshatra\":\"%s\",\"yoga\":\"%s\","
        "\"karana\":\"%s\",\"masa\":\"%s\",\"ritu\":\"%s\",\"ayana\":\"%s\","
        "\"vsYear\":%d,\"sunrise\":\"%02d:%02d\",\"sunset\":\"%02d:%02d\","
        "\"festival\":\"%s\",\"sankalpa\":\"%s\","
        "\"h24\":%d,\"brightness\":%d,\"autoDim\":%d,\"faceId\":%d,\"cosmicBg\":%d,\"lang\":%d",
        s.hour, s.minute, s.second, s.year, s.month, s.day, varaName(s.vara),
        s.vedic.ghati, s.vedic.pala, s.vedic.vipala,
        muhurtaName(s.vedic.muhurtaIndex), muhurtaRating(s.vedic.muhurtaIndex),
        pakshaName(s.shukla), tithiName(s.tithi, s.shukla), nakshatraName(s.nakshatra),
        yogaName(s.yoga), karanaName(s.karana), masaName(s.masa), rituName(s.ritu),
        s.uttarayana ? "Uttarayana" : "Dakshinayana", s.vsYear,
        (int)s.sunriseHr, (int)((s.sunriseHr - (int)s.sunriseHr) * 60),
        (int)s.sunsetHr,  (int)((s.sunsetHr  - (int)s.sunsetHr) * 60),
        fest, sankalpa,
        g_cfg->h24 ? 1 : 0, g_cfg->brightness, g_cfg->autoDim ? 1 : 0,
        g_cfg->faceId, g_cfg->cosmicBg, g_cfg->lang);

    String j(buf);
    j += ",\"activeLoc\":" + String(g_cfg->activeLoc);
    j += ",\"locCount\":" + String(g_cfg->locCount);
    j += ",\"maxLocs\":" + String(VCLOCK_MAX_LOCS);
    j += ",\"locs\":[";
    for (int i = 0; i < g_cfg->locCount; ++i) {
        if (i) j += ",";
        j += "{\"name\":\"" + String(g_cfg->locs[i].name) +
             "\",\"lat\":" + String(g_cfg->locs[i].lat, 4) +
             ",\"lon\":" + String(g_cfg->locs[i].lon, 4) +
             ",\"tz\":\"" + String(g_cfg->locs[i].tz) + "\"}";
    }
    j += "]}";
    return j;
}

// Page is static; JavaScript fills it from /api and posts the forms.
static const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html><html><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Vedic Clock</title><style>
:root{--bg:#0e1116;--card:#16202e;--fg:#e6e6e6;--acc:#ffb24d;--dim:#9aa4b2}
*{box-sizing:border-box}body{font-family:-apple-system,Segoe UI,Roboto,sans-serif;background:var(--bg);color:var(--fg);margin:0;padding:18px}
h1{color:var(--acc);margin:0 0 2px}.sub{color:var(--dim);margin:0 0 16px}
.card{background:var(--card);border:1px solid #243042;border-radius:12px;padding:16px;margin-bottom:16px;max-width:560px}
.big{font-size:46px;font-weight:700;letter-spacing:2px}.acc{color:var(--acc)}
.grid{display:grid;grid-template-columns:1fr 1fr;gap:8px 18px;margin-top:10px}
.k{color:var(--dim)}.v{text-align:right}
label{display:block;color:var(--dim);margin:10px 0 4px}
input,select{width:100%;padding:8px;border-radius:8px;border:1px solid #2a3340;background:#0c1320;color:var(--fg)}
button{margin-top:14px;width:100%;padding:11px;border:0;border-radius:8px;background:var(--acc);color:#000;font-weight:700;font-size:15px}
.badge{display:inline-block;background:var(--acc);color:#000;border-radius:6px;padding:2px 8px;font-weight:700}
.mut{color:#ff6b6b}.good{color:#5fe07a}.neu{color:#ffe06b}
</style></head><body>
<h1>Vikramaditya Vedic Clock</h1><p class="sub" id="loc"></p>
<div class="card">
  <div class="big" id="time">--:--:--</div>
  <div id="date" class="k"></div>
  <div class="acc" id="ghati"></div>
  <div style="margin-top:8px"><span id="muhurta"></span></div>
  <div id="fest" style="margin-top:8px"></div>
</div>
<div class="card"><b>Panchang</b>
  <div class="grid">
   <div class="k">Paksha / Tithi</div><div class="v" id="tithi"></div>
   <div class="k">Nakshatra</div><div class="v" id="nak"></div>
   <div class="k">Yoga</div><div class="v" id="yoga"></div>
   <div class="k">Karana</div><div class="v" id="karana"></div>
   <div class="k">Masa / Ritu</div><div class="v" id="masaritu"></div>
   <div class="k">Ayana</div><div class="v" id="ayana"></div>
   <div class="k">Vikram Samvat</div><div class="v" id="vs"></div>
   <div class="k">Sunrise / Sunset</div><div class="v" id="sun"></div>
  </div>
  <p class="k" style="margin-top:12px" id="sankalpa"></p>
</div>
<div class="card"><b>Settings</b>
  <form method="POST" action="/save">
   <label>Active location</label><select name="active" id="f_active"></select>
   <label>Time format</label><select name="h24" id="f_h24"><option value="1">24-hour</option><option value="0">12-hour</option></select>
   <label>Brightness (0-255)</label><input type="number" name="bright" id="f_bright" min="0" max="255">
   <label>Auto night-dim</label><select name="autodim" id="f_autodim"><option value="1">On</option><option value="0">Off</option></select>
   <label>Cosmic background</label><select name="cosmic" id="f_cosmic"><option value="0">Off</option><option value="1">Splash</option><option value="2">Faces</option><option value="3">Both</option></select>
   <label>Language</label><select name="lang" id="f_lang"><option value="0">English</option><option value="1">Hindi (needs Devanagari font)</option></select>
   <label>Face</label><select name="face" id="f_face"><option value="0">Mandala</option><option value="1">Ujjain</option><option value="2">Auto (rotate ~3.5 min)</option></select>
   <label>Active location latitude</label><input name="lat" id="f_lat">
   <label>Active location longitude (east +)</label><input name="lon" id="f_lon">
   <label>Active location POSIX timezone</label><input name="tz" id="f_tz">
   <button type="submit">Save</button>
  </form>
</div>
<div class="card"><b>Locations</b>
  <div id="loclist" class="k" style="line-height:1.7"></div>
  <form method="POST" action="/addloc" id="addform">
   <label>Name</label><input name="name" maxlength="20" placeholder="e.g. Ujjain">
   <label>Latitude</label><input name="lat" placeholder="23.1765">
   <label>Longitude (east +)</label><input name="lon" placeholder="75.7885">
   <label>POSIX timezone</label><input name="tz" placeholder="IST-5:30">
   <button type="submit" id="addbtn">Add location</button>
  </form>
</div>
<div class="card"><b>Danger zone</b>
  <p class="k">Erase all settings and WiFi credentials and reboot into fresh first-run setup.</p>
  <form method="POST" action="/reset" onsubmit="return confirm('Factory reset: erase ALL settings and WiFi? The clock will reboot and ask for WiFi setup again.');">
   <button type="submit" style="background:#ff5a5a;color:#fff">Factory reset</button>
  </form>
</div>
<p class="sub">Computed values are guidance; confirm important muhurtas with a qualified almanac.</p>
<p class="sub" style="text-align:center">
  Open source &middot; <a style="color:#ffb24d" href="https://www.paypal.me/AbhishekChopra763" target="_blank">&#9749; Buy me a coffee</a>
</p>
<script>
async function refresh(){
 try{const d=await (await fetch('/api')).json();
  document.getElementById('time').textContent=d.time;
  document.getElementById('date').textContent=d.date+'  '+d.vara;
  document.getElementById('ghati').textContent='Ghati '+d.ghati;
  const mc=d.muhurtaRating>0?'good':(d.muhurtaRating<0?'mut':'neu');
  document.getElementById('muhurta').innerHTML='Muhurta: <span class="'+mc+'">'+d.muhurta+'</span>';
  document.getElementById('fest').innerHTML=d.festival?('<span class="badge">'+d.festival+'</span>'):'';
  document.getElementById('tithi').textContent=d.paksha+' '+d.tithi;
  document.getElementById('nak').textContent=d.nakshatra;
  document.getElementById('yoga').textContent=d.yoga;
  document.getElementById('karana').textContent=d.karana;
  document.getElementById('masaritu').textContent=d.masa+' / '+d.ritu;
  document.getElementById('ayana').textContent=d.ayana;
  document.getElementById('vs').textContent=d.vsYear;
  document.getElementById('sun').textContent=d.sunrise+' / '+d.sunset;
  document.getElementById('sankalpa').textContent=d.sankalpa;
  const a=d.locs[d.activeLoc]||{name:'',lat:0,lon:0};
  document.getElementById('loc').textContent=a.name+'  ('+a.lat.toFixed(4)+', '+a.lon.toFixed(4)+')';
  document.getElementById('loclist').innerHTML=d.locs.map((l,i)=>(i==d.activeLoc?'★ ':'• ')+l.name+' ('+l.lat.toFixed(2)+', '+l.lon.toFixed(2)+')').join('<br>')+(d.locCount>=d.maxLocs?'<br><i>(max '+d.maxLocs+' reached)</i>':'');
  if(d.locCount>=d.maxLocs){document.getElementById('addbtn').disabled=true;document.getElementById('addbtn').textContent='Maximum locations reached';}
  const sel=document.getElementById('f_active');
  if(sel.options.length!=d.locCount){sel.innerHTML='';d.locs.forEach((l,i)=>{const o=document.createElement('option');o.value=i;o.textContent=l.name;sel.appendChild(o);});}
  if(!window.formInit){
   sel.value=d.activeLoc;
   document.getElementById('f_h24').value=d.h24; document.getElementById('f_bright').value=d.brightness;
   document.getElementById('f_autodim').value=d.autoDim; document.getElementById('f_cosmic').value=d.cosmicBg;
   document.getElementById('f_lang').value=d.lang; document.getElementById('f_face').value=d.faceId;
   document.getElementById('f_lat').value=a.lat; document.getElementById('f_lon').value=a.lon;
   document.getElementById('f_tz').value=a.tz; window.formInit=true;}
 }catch(e){}
}
refresh();setInterval(refresh,5000);
</script></body></html>)HTML";

static void handleRoot() { server.send_P(200, "text/html", PAGE); }
static void handleApi()  { server.send(200, "application/json", jsonSnapshot()); }

static void handleSave() {
    if (server.hasArg("active")) {
        int a = server.arg("active").toInt();
        if (a >= 0 && a < g_cfg->locCount) g_cfg->activeLoc = a;
    }
    if (server.hasArg("h24"))     g_cfg->h24 = (server.arg("h24").toInt() != 0);
    if (server.hasArg("autodim")) g_cfg->autoDim = (server.arg("autodim").toInt() != 0);
    if (server.hasArg("cosmic"))  { int c = server.arg("cosmic").toInt(); g_cfg->cosmicBg = (c < 0 || c > 3) ? 0 : (uint8_t)c; }
    if (server.hasArg("bright")) {
        int b = server.arg("bright").toInt();
        if (b < 0) b = 0; if (b > 255) b = 255;
        g_cfg->brightness = (uint8_t)b;
    }
    if (server.hasArg("face")) g_cfg->faceId = server.arg("face").toInt();
    if (server.hasArg("lang"))  g_cfg->lang = (server.arg("lang").toInt() != 0) ? 1 : 0;

    StoredLoc& L = g_cfg->locs[g_cfg->activeLoc];
    if (server.hasArg("lat") && server.arg("lat").length()) L.lat = server.arg("lat").toFloat();
    if (server.hasArg("lon") && server.arg("lon").length()) L.lon = server.arg("lon").toFloat();
    if (server.hasArg("tz") && server.arg("tz").length()) server.arg("tz").toCharArray(L.tz, sizeof(L.tz));

    settingsSave(*g_cfg);
    g_tk->setTz(g_cfg->active().tz);
    server.sendHeader("Location", "/");
    server.send(303, "text/plain", "saved");
}

static void handleAddLoc() {
    if (g_cfg->locCount < VCLOCK_MAX_LOCS) {
        StoredLoc& L = g_cfg->locs[g_cfg->locCount];
        memset(&L, 0, sizeof(L));
        if (server.hasArg("name") && server.arg("name").length())
            server.arg("name").toCharArray(L.name, sizeof(L.name));
        else
            strncpy(L.name, "New", sizeof(L.name) - 1);
        L.lat = server.hasArg("lat") ? server.arg("lat").toFloat() : 0.0;
        L.lon = server.hasArg("lon") ? server.arg("lon").toFloat() : 0.0;
        if (server.hasArg("tz") && server.arg("tz").length())
            server.arg("tz").toCharArray(L.tz, sizeof(L.tz));
        else
            strncpy(L.tz, "UTC0", sizeof(L.tz) - 1);

        g_cfg->activeLoc = g_cfg->locCount;
        g_cfg->locCount++;
        settingsSave(*g_cfg);
        g_tk->setTz(g_cfg->active().tz);
    }
    server.sendHeader("Location", "/");
    server.send(303, "text/plain", "added");
}

static void handleReset() {
    server.send(200, "text/html",
        "<meta http-equiv='refresh' content='8;url=/'>"
        "<body style='font-family:sans-serif;background:#0e1116;color:#e6e6e6;padding:30px'>"
        "<h2 style='color:#ffb24d'>Factory reset</h2>"
        "<p>Settings and WiFi erased. The clock is rebooting and will start the "
        "<b>VedicClock-setup</b> WiFi portal for fresh configuration.</p></body>");
    delay(400);
    settingsErase();
    WiFiManager wm;
    wm.resetSettings();
    WiFi.disconnect(true, true);
    delay(400);
    ESP.restart();
}

void WebUI::begin(Settings* cfg, TimeKeeper* tk, const PanchangSnapshot* snap) {
    g_cfg = cfg; g_tk = tk; g_snap = snap;
    server.on("/", handleRoot);
    server.on("/api", handleApi);
    server.on("/save", HTTP_POST, handleSave);
    server.on("/addloc", HTTP_POST, handleAddLoc);
    server.on("/reset", HTTP_POST, handleReset);
    server.begin();
}

void WebUI::handle() { server.handleClient(); }
