# ESP32 Wi-Fi SOC Threat Scanner

An interactive, lightweight Wi-Fi Security Auditing & Threat Detection dashboard built using an **ESP32 microcontroller** with zero external hardware required.

## Features
- **Rogue AP / Evil Twin Detection:** Flags duplicate SSIDs operating on different BSSIDs (MAC addresses).
- **Interactive SOC Dashboard:** Clickable summary cards (*Total Networks*, *Open/Weak Risks*, *Hidden APs*, *Duplicate SSIDs*) that filter and highlight rows in real time.
- **Channel Congestion Analytics:** Visual bar chart showing Wi-Fi channel usage across channels 1–13.
- **BSSID (MAC) & Signal Tracking:** Displays signal strength in dBm with percentage bars.
- **Search & CSV Export:** Live filtering and one-click `esp32_wifi_audit.csv` report export for SIEM/log analysis.

## Hardware & Software
- **Board:** ESP32 DevKit V1 (no OLED or external buttons required)
- **IDE:** Arduino IDE 2.x (`WiFi.h` and `WebServer.h` built-in libraries)

## How to Run
1. Open `ESP32_WiFi_SOC_Scanner.ino` in Arduino IDE.
2. Select your ESP32 board and COM port, then click **Upload**.
3. Connect to the ESP32 Access Point:
   - **SSID:** `Abhi94`
   - **Password:** `Abhi1234`
4. Open a browser and navigate to `http://192.168.4.1`.

## Disclaimer
This project is strictly for educational, authorized network auditing, and defensive cybersecurity demonstration purposes.

---
**Author:** Abhishek Bobde  
**GitHub:** [github.com/abhisheknovex](https://github.com/abhisheknovex)
