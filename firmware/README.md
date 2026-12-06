# CattleGuard ESP32 Firmware

This directory contains Arduino/ESP32 firmware sketches for the CattleGuard livestock collar hardware.

## Directory Layout

```text
firmware/
└── cattleguard_data_sending/
    └── cattleguard_data_sending.ino   # Wi-Fi & Firebase RTDB connectivity + test telemetry uploader
```

> **Note:** Arduino IDE requires each `.ino` sketch to reside inside a folder with the same name (`cattleguard_data_sending/cattleguard_data_sending.ino`).

## `cattleguard_data_sending.ino` Overview

Verifies ESP32 Wi-Fi connectivity, Firebase Authentication, and JSON uploads to Firebase Realtime Database:

- **Wi-Fi Connection:** Connects in `WIFI_STA` mode with a 20-second timeout and reports IP address + RSSI signal strength (`dBm`).
- **Firebase Client:** Uses `Firebase_ESP_Client` (`FirebaseData`, `FirebaseAuth`, `FirebaseConfig`) with email/password authentication and `tokenStatusCallback`.
- **Test Telemetry Upload:** Every `10` seconds, uploads a JSON payload (`status`, `device`, `testValue`, `uptimeSeconds`) to `/connection_test` via `Firebase.RTDB.setJSON`.

## Flashing Instructions

1. Open `firmware/cattleguard_data_sending/cattleguard_data_sending.ino` in **Arduino IDE**.
2. Select your ESP32 board (e.g., **ESP32 Dev Module**).
3. Install the **Firebase Arduino Client Library for ESP8266 and ESP32** (`Firebase_ESP_Client`) from Library Manager.
4. Replace the placeholder credentials at the top of the sketch:
   - `WIFI_SSID` / `WIFI_PASSWORD`
   - `API_KEY` / `DATABASE_URL`
   - `USER_EMAIL` / `USER_PASSWORD`
5. Upload the sketch and open **Serial Monitor** at `115200` baud.
