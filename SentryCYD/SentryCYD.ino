#include <WiFi.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

const char* encName(wifi_auth_mode_t e) {
  switch (e) {
    case WIFI_AUTH_OPEN:          return "OPEN";
    case WIFI_AUTH_WEP:           return "WEP";
    case WIFI_AUTH_WPA_PSK:       return "WPA";
    case WIFI_AUTH_WPA2_PSK:      return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK:  return "WPA/2";
    case WIFI_AUTH_WPA3_PSK:      return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/3";
    default:                      return "?";
  }
}

uint16_t encColor(wifi_auth_mode_t e) {
  if (e == WIFI_AUTH_OPEN || e == WIFI_AUTH_WEP) return TFT_RED;
  if (e == WIFI_AUTH_WPA_PSK) return TFT_ORANGE;
  return TFT_GREEN;
}

void setup() {
  Serial.begin(115200);
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
}

void loop() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("Scanning...", 5, 5, 2);

  int n = WiFi.scanNetworks();
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawString("WiFi Audit: " + String(n) + " APs", 5, 5, 2);

  for (int i = 0; i < n && i < 12; i++) {
    wifi_auth_mode_t enc = WiFi.encryptionType(i);
    tft.setTextColor(encColor(enc), TFT_BLACK);
    String ssid = WiFi.SSID(i);
    if (ssid.length() == 0) ssid = "<hidden>";
    if (ssid.length() > 16) ssid = ssid.substring(0, 16);
    String line = ssid + " " + encName(enc) + " ch" + WiFi.channel(i) + " " + WiFi.RSSI(i);
    tft.drawString(line, 5, 28 + i * 17, 2);
  }
  WiFi.scanDelete();
  delay(5000);
}