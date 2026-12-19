# SentryCYD

**An ESP32-based Wireless Intrusion Detection System (WIDS)**

SentryCYD is a portable wireless security monitoring project built using the ESP32-2432S028R (Cheap Yellow Display). It is designed to passively monitor nearby 2.4 GHz Wi-Fi networks and identify potentially suspicious wireless activity.

The project explores wireless network security, access point analysis, rogue access point detection, and deauthentication monitoring.

> **Detection only:** SentryCYD does not transmit attack frames. It is intended for monitoring networks you own or have permission to test.

## Project Overview

- **Platform:** ESP32-2432S028R (CYD)
- **Development Environment:** Arduino IDE
- **Language:** C++
- **Display:** 2.8-inch touchscreen
- **Focus:** Wireless security monitoring and network analysis

## Features
- [ ] **WiFi auditor**: scans nearby APs and color-codes them by encryption (Open / WEP / WPA / WPA2 / WPA3)
- [ ] **Rogue AP / evil twin detection**: compares scans against a saved baseline of trusted APs (SSID + BSSID + channel + security) and alerts on lookalikes or downgraded security
- [ ] **Deauth flood detection**: promiscuous mode counts deauth/disassoc frames per second and alerts when a threshold is crossed
- [ ] **Touchscreen UI**: tap to switch between scan, baseline, and monitor screens
- [ ] **SD card logging**: timestamped alert log in CSV format
- [ ] **RGB LED alerts**: green = quiet, red = alert

## Hardware

| Part | Notes |
|------|-------|
| ESP32-2432S028R ("CYD") | 2.8" ILI9341 touchscreen, ESP32-WROOM |
| microSD card | FAT32, for logs and baseline (optional) |
| USB cable | Power and flashing |

## Setup

1. Install the Arduino IDE and add the **esp32 by Espressif** board package.
2. Install libraries from Library Manager:
   - `TFT_eSPI`
   - `XPT2046_Touchscreen`
3. Copy `config/User_Setup.h` over `Arduino/libraries/TFT_eSPI/User_Setup.h`.
4. Open `src/SentryCYD/SentryCYD.ino`, select **ESP32 Dev Module**, and upload.

## How detection works

**Evil twin / rogue AP**: An attacker can clone your SSID on a different device. SentryCYD stores the BSSID (MAC), channel, and encryption type of each trusted AP. If it sees your SSID on an unknown BSSID, or the same BSSID with weaker security, it raises an alert.

**Deauth floods**: Deauthentication frames are unauthenticated management frames, which makes them easy to forge and a common way to kick clients off a network. SentryCYD counts these frames per second using the ESP32's promiscuous mode and alerts when the rate exceeds a threshold.

Both detectors are heuristics, so expect some false positives (for example, mesh systems with several BSSIDs under one SSID). The baseline and thresholds are tunable.

## Roadmap

- [ ] Channel hopping with per-channel activity graph
- [ ] Probe request logging
- [ ] BLE tracker detection
- [ ] Web dashboard over WiFi for remote alerts

## Project structure

```
SentryCYD/
├── src/SentryCYD/SentryCYD.ino
├── config/User_Setup.h
├── docs/
├── LICENSE
└── README.md
```

## Legal

Use SentryCYD only on networks and devices you own or are authorized to monitor. You are responsible for complying with the laws in your jurisdiction.

## License

MIT
