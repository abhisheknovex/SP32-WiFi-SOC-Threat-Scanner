#include <WiFi.h>
#include <WebServer.h>

// तुमच्या ESP32 च्या Wi-Fi चे नाव आणि पासवर्ड
const char* ap_ssid = "Abhi94";
const char* ap_password = "Abhi1234";

WebServer server(80);

// फिक्स IP अ‍ॅड्रेस सेटिंग
IPAddress local_IP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

// Wi-Fi सिक्युरिटी लेव्हल आणि रिस्क ओळखणे
String getSecurityBadge(wifi_auth_mode_t enc) {
  switch (enc) {
    case WIFI_AUTH_OPEN: return "<span class='badge risk-high'>OPEN (High Risk)</span>";
    case WIFI_AUTH_WEP: return "<span class='badge risk-high'>WEP (Weak)</span>";
    case WIFI_AUTH_WPA_PSK: return "<span class='badge risk-med'>WPA (Medium)</span>";
    case WIFI_AUTH_WPA2_PSK: return "<span class='badge risk-low'>WPA2 (Safe)</span>";
    case WIFI_AUTH_WPA_WPA2_PSK: return "<span class='badge risk-low'>WPA/WPA2</span>";
    case WIFI_AUTH_WPA3_PSK: return "<span class='badge risk-safe'>WPA3 (Strong)</span>";
    default: return "<span class='badge risk-med'>Unknown</span>";
  }
}

String getPlainSecurity(wifi_auth_mode_t enc) {
  switch (enc) {
    case WIFI_AUTH_OPEN: return "OPEN";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA";
    case WIFI_AUTH_WPA2_PSK: return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2";
    case WIFI_AUTH_WPA3_PSK: return "WPA3";
    default: return "Unknown";
  }
}

int rssiToPercent(int rssi) {
  if (rssi <= -100) return 0;
  if (rssi >= -50) return 100;
  return 2 * (rssi + 100);
}

void handleRoot() {
  int n = WiFi.scanNetworks(false, true);

  int openCount = 0;
  int hiddenCount = 0;
  int evilTwinCount = 0;
  int channelCounts[15] = {0};

  bool isEvilTwin[n];
  for (int i = 0; i < n; i++) isEvilTwin[i] = false;

  for (int i = 0; i < n; i++) {
    String s1 = WiFi.SSID(i);
    if (s1 == "") hiddenCount++;
    if (WiFi.encryptionType(i) == WIFI_AUTH_OPEN || WiFi.encryptionType(i) == WIFI_AUTH_WEP) openCount++;

    int ch = WiFi.channel(i);
    if (ch >= 1 && ch <= 14) channelCounts[ch]++;

    if (s1 != "") {
      for (int j = i + 1; j < n; j++) {
        if (s1 == WiFi.SSID(j) && WiFi.BSSIDstr(i) != WiFi.BSSIDstr(j)) {
          if (!isEvilTwin[i] && !isEvilTwin[j]) evilTwinCount++;
          isEvilTwin[i] = true;
          isEvilTwin[j] = true;
        }
      }
    }
  }

  String html = "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>ESP32 SOC Wi-Fi Threat Scanner</title>";
  html += "<style>";
  html += "* { box-sizing: border-box; font-family: 'Segoe UI', Arial, sans-serif; }";
  html += "body { background: #0d1117; color: #c9d1d9; margin: 0; padding: 15px; }";
  html += ".header { text-align: center; border-bottom: 1px solid #30363d; padding-bottom: 12px; margin-bottom: 18px; }";
  html += ".header h2 { color: #00e6ac; margin: 0; font-size: 22px; }";
  html += ".header p { color: #8b949e; font-size: 12px; margin: 4px 0 0; }";

  // Clickable Summary Cards
  html += ".cards { display: grid; grid-template-columns: repeat(auto-fit, minmax(125px, 1fr)); gap: 10px; margin-bottom: 18px; }";
  html += ".card { background: #161b22; border: 2px solid #30363d; border-radius: 8px; padding: 12px; text-align: center; cursor: pointer; transition: 0.2s; user-select: none; }";
  html += ".card:hover { transform: translateY(-2px); border-color: #00e6ac; }";
  html += ".card.active { border-color: #00e6ac; background: #1c2826; box-shadow: 0 0 12px rgba(0,230,172,0.3); }";
  html += ".card.alert.active { border-color: #ff4d4d; background: #2b1719; box-shadow: 0 0 12px rgba(255,77,77,0.3); }";
  html += ".card.warn.active { border-color: #ffa657; background: #2b2117; box-shadow: 0 0 12px rgba(255,166,87,0.3); }";
  html += ".card h3 { margin: 0; font-size: 24px; color: #fff; }";
  html += ".card p { margin: 4px 0 0; font-size: 11px; color: #8b949e; text-transform: uppercase; }";
  html += ".card small { display: block; font-size: 10px; color: #6e7681; margin-top: 3px; }";
  html += ".card.alert h3 { color: #ff4d4d; }";
  html += ".card.warn h3 { color: #ffa657; }";

  // Controls
  html += ".controls { display: flex; flex-wrap: wrap; gap: 10px; justify-content: space-between; margin-bottom: 10px; }";
  html += "input[type='text'] { flex: 1; min-width: 180px; padding: 9px 12px; background: #0d1117; border: 1px solid #30363d; color: #fff; border-radius: 6px; }";
  html += ".btn { padding: 9px 16px; background: #00e6ac; color: #0d1117; text-decoration: none; border: none; font-weight: bold; border-radius: 6px; cursor: pointer; font-size: 13px; }";
  html += ".btn-sec { background: #21262d; color: #c9d1d9; border: 1px solid #30363d; }";
  html += ".filter-status { font-size: 12px; color: #00e6ac; margin-bottom: 10px; min-height: 16px; }";

  // Channel Chart
  html += ".chart-box { background: #161b22; border: 1px solid #30363d; border-radius: 8px; padding: 12px; margin-bottom: 18px; }";
  html += ".chart-title { font-size: 13px; color: #00e6ac; margin-bottom: 10px; font-weight: bold; }";
  html += ".bars { display: flex; align-items: flex-end; gap: 6px; height: 70px; border-bottom: 1px solid #30363d; padding-bottom: 4px; }";
  html += ".bar-wrap { flex: 1; display: flex; flex-direction: column; align-items: center; }";
  html += ".bar { width: 100%; background: #00e6ac; border-radius: 3px 3px 0 0; min-height: 2px; }";
  html += ".bar-label { font-size: 10px; color: #8b949e; margin-top: 4px; }";

  // Table & Row Highlights
  html += ".table-wrap { overflow-x: auto; background: #161b22; border: 1px solid #30363d; border-radius: 8px; }";
  html += "table { width: 100%; border-collapse: collapse; font-size: 13px; }";
  html += "th, td { padding: 10px; text-align: left; border-bottom: 1px solid #21262d; }";
  html += "th { background: #1c2128; color: #00e6ac; font-size: 12px; text-transform: uppercase; }";
  html += "tr.hl-alert { background: rgba(255,77,77,0.16) !important; box-shadow: inset 4px 0 0 #ff4d4d; }";
  html += "tr.hl-warn { background: rgba(255,166,87,0.16) !important; box-shadow: inset 4px 0 0 #ffa657; }";
  html += ".badge { padding: 3px 7px; border-radius: 4px; font-size: 11px; font-weight: bold; display: inline-block; }";
  html += ".risk-high { background: rgba(255,77,77,0.15); color: #ff4d4d; border: 1px solid #ff4d4d; }";
  html += ".risk-med { background: rgba(255,166,87,0.15); color: #ffa657; border: 1px solid #ffa657; }";
  html += ".risk-low { background: rgba(77,255,136,0.12); color: #4dff88; }";
  html += ".risk-safe { background: rgba(0,230,172,0.15); color: #00e6ac; }";
  html += ".evil-tag { background: #ff4d4d; color: #fff; font-size: 10px; padding: 2px 5px; border-radius: 3px; margin-left: 5px; font-weight: bold; }";
  html += ".sig-bg { width: 55px; height: 6px; background: #30363d; border-radius: 3px; display: inline-block; margin-left: 5px; vertical-align: middle; }";
  html += ".sig-fill { height: 100%; background: #00e6ac; border-radius: 3px; }";
  html += "</style></head><body>";

  // Header
  html += "<div class='header'><h2>&#128737; ESP32 Wi-Fi SOC Threat Scanner</h2>";
  html += "<p>Rogue AP Detection &bull; Channel Analytics &bull; Security Audit | By Abhishek Bobde</p></div>";

  // Interactive Cards
  html += "<div class='cards'>";
  html += "<div class='card active' id='card-all' onclick=\"filterByCard('all')\"><h3>" + String(n) + "</h3><p>Total Networks</p><small>Show all</small></div>";
  html += "<div class='card alert' id='card-open' onclick=\"filterByCard('open')\"><h3>" + String(openCount) + "</h3><p>Open/Weak Risks</p><small>Click to highlight</small></div>";
  html += "<div class='card warn' id='card-hidden' onclick=\"filterByCard('hidden')\"><h3>" + String(hiddenCount) + "</h3><p>Hidden APs</p><small>Click to highlight</small></div>";
  html += "<div class='card alert' id='card-evil' onclick=\"filterByCard('evil')\"><h3>" + String(evilTwinCount) + "</h3><p>Duplicate SSIDs</p><small>Click to highlight</small></div>";
  html += "</div>";

  // Channel Chart
  int maxCh = 1;
  for (int c = 1; c <= 13; c++) if (channelCounts[c] > maxCh) maxCh = channelCounts[c];
  html += "<div class='chart-box'><div class='chart-title'>Channel Congestion (Channels 1 - 13)</div><div class='bars'>";
  for (int c = 1; c <= 13; c++) {
    int h = (channelCounts[c] * 60) / maxCh;
    html += "<div class='bar-wrap'><div class='bar' style='height:" + String(h) + "px;' title='Ch " + String(c) + ": " + String(channelCounts[c]) + "'></div><div class='bar-label'>" + String(c) + "</div></div>";
  }
  html += "</div></div>";

  // Controls
  html += "<div class='controls'>";
  html += "<input type='text' id='search' onkeyup='applyFilters()' placeholder='Search SSID or MAC address...'>";
  html += "<a href='/' class='btn'>&#8635; Rescan</a>";
  html += "<button onclick='exportCSV()' class='btn btn-sec'>&#11015; Export CSV</button>";
  html += "</div>";
  html += "<div class='filter-status' id='filterStatus'>Showing: All Networks (" + String(n) + ")</div>";

  // Table
  html += "<div class='table-wrap' id='tableSection'><table id='netTable'><thead><tr>";
  html += "<th>SSID (Name)</th><th>BSSID (MAC)</th><th>Signal</th><th>Ch</th><th>Security</th>";
  html += "</tr></thead><tbody>";

  String csvData = "SSID,BSSID,RSSI(dBm),Channel,Security,Alert\\n";

  if (n == 0) {
    html += "<tr><td colspan='5' style='text-align:center;'>No networks found</td></tr>";
  } else {
    for (int i = 0; i < n; i++) {
      String ssid = WiFi.SSID(i);
      bool isHidden = (ssid == "");
      bool isOpen = (WiFi.encryptionType(i) == WIFI_AUTH_OPEN || WiFi.encryptionType(i) == WIFI_AUTH_WEP);
      String displaySsid = isHidden ? "<i>[Hidden Network]</i>" : ssid;
      String bssid = WiFi.BSSIDstr(i);
      int rssi = WiFi.RSSI(i);
      int pct = rssiToPercent(rssi);
      int ch = WiFi.channel(i);
      String alertText = isEvilTwin[i] ? "POTENTIAL_EVIL_TWIN" : "OK";

      // data attributes for interactive card filtering
      html += "<tr data-open='" + String(isOpen ? "1" : "0") + "' data-hidden='" + String(isHidden ? "1" : "0") + "' data-evil='" + String(isEvilTwin[i] ? "1" : "0") + "'>";
      html += "<td>" + displaySsid;
      if (isEvilTwin[i]) html += "<span class='evil-tag'>&#9888; DUPLICATE</span>";
      html += "</td>";
      html += "<td style='font-family:monospace; color:#8b949e;'>" + bssid + "</td>";
      html += "<td>" + String(rssi) + " dBm<div class='sig-bg'><div class='sig-fill' style='width:" + String(pct) + "%;'></div></div></td>";
      html += "<td>" + String(ch) + "</td>";
      html += "<td>" + getSecurityBadge(WiFi.encryptionType(i)) + "</td>";
      html += "</tr>";

      String safeSsid = ssid;
      safeSsid.replace(",", " ");
      csvData += safeSsid + "," + bssid + "," + String(rssi) + "," + String(ch) + "," + getPlainSecurity(WiFi.encryptionType(i)) + "," + alertText + "\\n";
    }
  }
  html += "</tbody></table></div>";

  // JavaScript for Interactive Card Filtering, Search & CSV Export
  html += "<script>";
  html += "let activeFilter = 'all';";
  html += "function filterByCard(type) {";
  html += "  activeFilter = type;";
  html += "  document.querySelectorAll('.card').forEach(c => c.classList.remove('active'));";
  html += "  document.getElementById('card-' + type).classList.add('active');";
  html += "  applyFilters();";
  html += "  document.getElementById('tableSection').scrollIntoView({ behavior: 'smooth', block: 'start' });";
  html += "}";
  html += "function applyFilters() {";
  html += "  let q = document.getElementById('search').value.toLowerCase();";
  html += "  let rows = document.querySelectorAll('#netTable tbody tr');";
  html += "  let shown = 0;";
  html += "  rows.forEach(r => {";
  html += "    r.classList.remove('hl-alert', 'hl-warn');";
  html += "    let matchCard = true;";
  html += "    if (activeFilter === 'open') { matchCard = r.dataset.open === '1'; if (matchCard) r.classList.add('hl-alert'); }";
  html += "    else if (activeFilter === 'hidden') { matchCard = r.dataset.hidden === '1'; if (matchCard) r.classList.add('hl-warn'); }";
  html += "    else if (activeFilter === 'evil') { matchCard = r.dataset.evil === '1'; if (matchCard) r.classList.add('hl-alert'); }";
  html += "    let matchText = r.innerText.toLowerCase().includes(q);";
  html += "    if (matchCard && matchText) { r.style.display = ''; shown++; } else { r.style.display = 'none'; }";
  html += "  });";
  html += "  const labels = { all: 'All Networks', open: 'Open/Weak Risk Networks', hidden: 'Hidden Networks', evil: 'Duplicate / Evil Twin SSIDs' };";
  html += "  document.getElementById('filterStatus').innerText = 'Showing: ' + labels[activeFilter] + ' (' + shown + ')';";
  html += "}";
  html += "function exportCSV() {";
  html += "  let csv = \"" + csvData + "\";";
  html += "  let blob = new Blob([csv], { type: 'text/csv' });";
  html += "  let url = window.URL.createObjectURL(blob);";
  html += "  let a = document.createElement('a'); a.href = url; a.download = 'esp32_wifi_audit.csv'; a.click();";
  html += "}";
  html += "</script></body></html>";

  server.send(200, "text/html", html);
  WiFi.scanDelete();
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAPConfig(local_IP, gateway, subnet);
  WiFi.softAP(ap_ssid, ap_password);

  Serial.println("\nSOC Wi-Fi Threat Scanner Ready!");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.begin();
}

void loop() {
  server.handleClient();
}