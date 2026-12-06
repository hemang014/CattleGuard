# CattleGuard — Smart Livestock IoT & GPS Geofencing Platform

<div align="center">

![CattleGuard Hardware Prototype](docs/images/hardware-prototype.jpg)

*CattleGuard Hardware Prototype: ESP32 Dev Board, u-blox NEO-6M GPS Module, Ceramic GPS Antenna, Acoustic Piezo Buzzer, and Jumper Wiring.*

**Next-generation agricultural IoT platform for real-time livestock monitoring, high-precision NEO-6M GPS geofencing, multi-layer interactive mapping, historical route replay, and automated acoustic buzzer deterrents.**

[![React](https://img.shields.io/badge/React-19.3-61DAFB?logo=react&logoColor=black)](https://react.dev/)
[![TypeScript](https://img.shields.io/badge/TypeScript-7.x-3178C6?logo=typescript&logoColor=white)](https://www.typescriptlang.org/)
[![Vite](https://img.shields.io/badge/Vite-8.x-646CFF?logo=vite&logoColor=white)](https://vitejs.dev/)
[![Tailwind CSS](https://img.shields.io/badge/TailwindCSS-3.x-38B2AC?logo=tailwind-css&logoColor=white)](https://tailwindcss.com/)
[![Firebase](https://img.shields.io/badge/Firebase-Realtime_DB-FFA611?logo=firebase&logoColor=white)](https://firebase.google.com/)
[![Leaflet](https://img.shields.io/badge/Leaflet-Street_%7C_Satellite_%7C_Terrain-199900?logo=leaflet&logoColor=white)](https://leafletjs.com/)

</div>

---

## 📑 Table of Contents

1. [Overview](#-1-overview)
2. [System Architecture & Working Flowcharts](#-2-system-architecture--working-flowcharts)
3. [Hardware Prototype & Pinout](#-3-hardware-prototype--pinout)
4. [Enhanced GIS & Map System](#-4-enhanced-gis--map-system)
5. [Platform Screenshots](#-5-platform-screenshots)
6. [GPS Quality, HDOP & Historical Playback](#-6-gps-quality-hdop--historical-playback)
7. [Firebase Realtime Database Integration](#-7-firebase-realtime-database-integration)
8. [Dual-Mode Operating System (Live vs. Demo)](#-8-dual-mode-operating-system-live-vs-demo)
9. [Project Structure](#-9-project-structure)
10. [Quick Start & Setup (Generalized)](#-10-quick-start--setup)
11. [Testing Checklist](#-11-testing-checklist)

---

## 🌾 1. Overview

**CattleGuard** is a full-stack agricultural IoT platform engineered to pair with ESP32 + NEO-6M GPS tracking collars. By bridging field hardware (ESP32 Dev Board, u-blox NEO-6M GPS module with external ceramic antenna, and MOSFET-driven acoustic piezo buzzer) with cloud infrastructure (Firebase Realtime Database) and an interactive React + Leaflet web command center, CattleGuard provides ranchers with:

- **Real-time Pasture Oversight:** Sub-second GPS location tracking with `[latitude, longitude]` coordinate integrity.
- **Virtual Geofencing:** Click-and-drag circular safe grazing boundaries with real-time area calculation (hectares & acres).
- **Automated Perimeter Deterrence:** Acoustic buzzer alerting when livestock cross beyond the configured safe radius.
- **Historical Route Auditing:** Chronological route polylines, speed-controlled playback scrubber, and CSV export.
- **Zero-Hardware Simulation Sandbox:** Isolated Demo Mode with preset breach scenarios, synthesized Web Audio buzzer alarms, and browser notifications.

---

## 🏗️ 2. System Architecture & Working Flowcharts

### End-to-End System Architecture

```mermaid
flowchart TD
    subgraph Hardware["Field Collar Hardware"]
        GPS["u-blox NEO-6M GPS + Ceramic Antenna"] -->|"UART Serial2 (RX2/TX2)"| ESP["ESP32 Dev Board"]
        PWR["Battery / Solar Power Supply"] --> ESP
        ESP -->|"GPIO 18 PWM via IRLZ44N MOSFET"| BUZ["5V Piezo Buzzer (2.4 kHz)"]
    end

    subgraph Cloud["Cloud Backend (Firebase RTDB)"]
        ESP -->|"Publish Telemetry (PUT)"| LATEST["/devices/{deviceId}/latest"]
        ESP -->|"Append Route Log (POST)"| HIST["/devices/{deviceId}/history"]
        ESP -->|"Log Exit/Return Event"| ALERTS["/alerts/{deviceId}"]
        GEO["/geofence (centerLat, centerLon, radiusM)"] -->|"Sync Boundary"| ESP
    end

    subgraph WebApp["CattleGuard Web Dashboard (React + Vite + Leaflet)"]
        LATEST -->|"Realtime onValue Listener"| MAP["Live Grazing Map (Streets / Satellite / Terrain)"]
        HIST -->|"Chronological Sort"| REPLAY["Historical Playback & CSV Export"]
        ALERTS -->|"Notification Engine"| NOTIF["In-App Banners, Desktop Alerts & Web Audio Alarm"]
        EDITOR["Geofence Settings Editor"] -->|"Update Perimeter"| GEO
    end
```

### Geofence Evaluation & Alert Flowchart

```mermaid
flowchart LR
    START(["Acquire NEO-6M NMEA Fix"]) --> VALID{"Valid Lock?\n(satellites >= 3 & lat/lon != 0)"}
    VALID -- "No" --> WAIT["Status: GPS WAITING"]
    VALID -- "Yes" --> HAV["Compute Haversine Distance (d)\nfrom (centerLat, centerLon)"]
    HAV --> CHECK{"d > radiusM?"}
    CHECK -- "No (Safe)" --> INSIDE["Status: INSIDE\nBuzzer: IDLE"]
    CHECK -- "Yes (Breach)" --> OUTSIDE["Status: OUTSIDE\nActivate Acoustic Buzzer"]
    OUTSIDE --> LOG["Log Breach Event & Dispatch\nToast + Desktop + Audio Alert"]
    INSIDE --> STREAM["Update Live Dashboard & History"]
    LOG --> STREAM
```

---

## 🔌 3. Hardware Prototype & Pinout

As shown in the prototype photograph above, the field unit integrates:

| Component | Description & Role |
| :--- | :--- |
| **ESP32 Dev Board** | Dual-core Wi-Fi microcontroller handling GPS serial parsing, telemetry upload, and PWM control. |
| **u-blox NEO-6M GPS Module** | Satellite receiver parsing NMEA sentences (`$GPRMC`, `$GPGGA`) for coordinates, satellite count, and HDOP. |
| **Ceramic GPS Antenna** | External patch antenna connected to the NEO-6M module for strong outdoor sky lock. |
| **5V Piezo Buzzer** | Acoustic deterrent (2.4 kHz tone) driven through an N-channel MOSFET (`IRLZ44N`) on `GPIO 18`. |
| **Jumper Wiring & Breadboard** | Interconnects UART (`GPIO 16/17`), power rails (`3.3V / 5V / GND`), and PWM control pins. |

### ESP32 Wiring Diagram

```text
       +------------------+
       |   ESP32 DevKit   |
       |                  |
       |  GPIO 16 (RX2)   |<------ TX  (u-blox NEO-6M GPS)
       |  GPIO 17 (TX2)   |------> RX  (u-blox NEO-6M GPS)
       |  3.3V / 5V       |------> VCC (NEO-6M GPS)
       |  GND             |------> GND (NEO-6M GPS)
       |                  |
       |  GPIO 18 (PWM)   |------> Gate (N-Channel MOSFET / IRLZ44N)
       |  GND             |------> Source (MOSFET)
       +------------------+           |
                                   Drain
                                      |
                                  (-) Pin
                             +------------------+
                             | 5V Piezo Buzzer  |
                             |      (2.4 kHz)   |
                             +------------------+
                                  (+) Pin
                                      |
                                  +5V / Battery VCC
```

### ESP32 Firmware (`firmware/`)
- **[cattleguard_data_sending.ino](firmware/cattleguard_data_sending/cattleguard_data_sending.ino):** Arduino sketch using `Firebase_ESP_Client` to verify Wi-Fi connectivity, Firebase Authentication, and periodic JSON telemetry uploads to `/connection_test` every 10 seconds. See [firmware/README.md](firmware/README.md) for setup and flashing steps.

---

## 🗺️ 4. Enhanced GIS & Map System

CattleGuard provides three high-definition Leaflet map layers with zero external map API keys required:

| Map Layer | Provider | Tile Endpoint | Purpose & Display |
| :--- | :--- | :--- | :--- |
| **Streets (Default)** | OpenStreetMap | `https://tile.openstreetmap.org/{z}/{x}/{y}.png` | Displays road names, locality labels, campuses, and surrounding infrastructure. |
| **Satellite + Labels** | Esri World Imagery + Reference Overlays | Base: `ArcGIS/rest/services/World_Imagery/MapServer`<br/>Overlays: `Reference/World_Boundaries_and_Places` & `World_Transportation` | High-resolution satellite imagery with crisp transparent road and boundary overlays. |
| **Terrain** | OpenTopoMap / SRTM | `https://{s}.tile.opentopomap.org/{z}/{x}/{y}.png` | Topographic contours, elevation shading, and geographical terrain features. |

### Built-in Map Controls
1. **Location Search:** Integrated OpenStreetMap Nominatim geocoding (search villages, cities, campuses, roads, and landmarks).
2. **Layer Selector:** Instant switching between *Streets*, *Satellite + Labels*, and *Terrain*.
3. **Distance Scale & Compass:** Metric scale bar (`m` / `km`) and North orientation indicator.
4. **Interactive Marker Legend:** Explains safe/breach/offline collar markers, geofence center, and route polylines.
5. **Quick Recenter & Fullscreen:** One-click recenter on Animal GPS or Geofence Centre, plus browser fullscreen mode.

---

## 📸 5. Platform Screenshots

### Overview Dashboard & Live Map
![CattleGuard Overview Dashboard](docs/images/dashboard-overview.png)
*Real-time KPI cards, live grazing map, device connectivity status, HDOP geometry rating, and recent alerts.*

### Live GPS Tracking View
![CattleGuard Live Tracking](docs/images/live-tracking-map.png)
*Full-width live tracking interface with hardware telemetry overlay, satellite lock counter, and historical playback switcher.*

### Interactive Geofence Configuration
![CattleGuard Geofence Settings](docs/images/geofence-settings.png)
*Click-to-reposition pasture center, interactive safe radius slider (50m–1000m+), pasture area in hectares/acres, and live `/geofence` schema preview.*

### Satellite Layer & Perimeter Breach Alert (Demo Simulation)
![CattleGuard Satellite Breach Alert](docs/images/satellite-breach-alert.png)
*Satellite + Labels map view demonstrating a simulated perimeter breach (`230m` vs `200m` safe radius) with instant red alert banner and acoustic deterrent activation.*

---

## 📡 6. GPS Quality, HDOP & Historical Playback

### GPS Quality & Connectivity States
- **HDOP (Horizontal Dilution of Precision):**
  - `< 1.0`: **Ideal** (Highest positional confidence)
  - `1.0 – 2.0`: **Excellent**
  - `2.0 – 5.0`: **Good**
  - `> 5.0`: **Poor** / Constrained satellite geometry *(displays `N/A` if unavailable)*
- **Connectivity States:**
  - `ONLINE` — Fresh telemetry within timeout threshold.
  - `OFFLINE` — Stale telemetry exceeding configured timeout (e.g., `90s`).
  - `GPS_WAITING` — Collar online while acquiring satellite lock (`satellites < 3` or `lat/lon == 0`).
  - `NO_DATA` — No telemetry record received yet from Firebase.

### Historical Playback & Audit (`Live Tracking -> Historical Playback`)
- Chronological polyline connecting GPS records from `/devices/esp32_gps_01/history`.
- Distinct `START` and `END` markers with clickable waypoints inspecting coordinates, satellites, and HDOP.
- Interactive playback controller (`Play` / `Pause`, `Step Backward` / `Step Forward`, `1x` / `2x` / `5x` speed, point scrubber).
- Filterable **Location History Table** with instant **Export CSV** (`esp32_gps_01_history.csv`).

---

## ⚡ 7. Firebase Realtime Database Integration

### Database Paths & Schema Contract

| Firebase Path | Key Fields | Description |
| :--- | :--- | :--- |
| `/devices/{deviceId}/latest` | `latitude`, `longitude`, `satellites`, `hdop`, `timestamp`, `outside`, `distanceM` | Live GPS telemetry streamed from collar |
| `/devices/{deviceId}/history` | `latitude`, `longitude`, `satellites`, `hdop`, `timestamp`, `outside`, `distanceM` | Chronological GPS log of cattle movements |
| `/geofence` | `centerLat`, `centerLon`, `radiusM`, `updatedAt` | Virtual safe grazing boundary synced with ESP32 |
| `/alerts/{deviceId}` | `id`, `type`, `deviceId`, `timestamp`, `latitude`, `longitude`, `distanceM`, `outside`, `message` | Incident log of perimeter breaches and returns |

> [!IMPORTANT]
> Keep the `/geofence` path and field names (`centerLat`, `centerLon`, `radiusM`) unchanged so ESP32 collar firmware can fetch updated boundaries automatically without reflashing.

---

## 🎮 8. Dual-Mode Operating System (Live vs. Demo)

Selectable directly from the top navigation bar:

1. **Live Mode:**
   - Connects to Firebase Realtime Database for real ESP32 + NEO-6M collar telemetry.
   - Reads `/devices/esp32_gps_01/latest`, `/devices/esp32_gps_01/history`, and `/alerts/esp32_gps_01`.
   - Syncs geofence changes directly to `/geofence`.
   - Zero fabricated coordinates; displays `N/A` or `NO_DATA` when hardware is offline.

2. **Demo / Simulation Mode:**
   - Full interactive sandbox requiring zero physical hardware.
   - **Strict Isolation:** Simulated coordinates and events **never write to Firebase**.
   - Supports draggable cattle marker, click-to-move herd, click-to-set destination, automated route interpolation (`1x`, `2x`, `5x`), and preset scenarios (*Herd Inside*, *Just Outside*, *Far Outside*, *Return to Safe Zone*).
   - Includes **In-App Alert Banners**, **Browser Desktop Notifications**, **Synthesized Web Audio Piezo Alarm** (2.4 kHz square wave), and `localStorage` event logs with CSV export.

---

## 📂 9. Project Structure

```text
CattleGuard/
├── docs/
│   └── images/                      # Hardware prototype photo & dashboard screenshots
├── firmware/
│   ├── cattleguard_data_sending/
│   │   └── cattleguard_data_sending.ino  # ESP32 Wi-Fi & Firebase RTDB connection test sketch
│   └── README.md                    # Firmware setup & flashing instructions
├── public/                          # Static public icons & SVG assets
├── src/
│   ├── assets/                      # Bundled app assets
│   ├── components/
│   │   ├── Dashboard/               # DeviceStatusPanel, GpsQualityPanel, KPI & alert cards
│   │   ├── Demo/                    # Interactive DemoMap sandbox component
│   │   ├── History/                 # HistoricalTrackingView playback & CSV export
│   │   ├── Map/                     # CattleMap, MapIcons, MapLegend, LocationSearchBar
│   │   ├── Navigation/              # Header (mode toggle & alerts) & Sidebar
│   │   ├── Simulator/               # HardwareSimulatorDrawer
│   │   └── FirebaseModal.tsx        # Runtime Firebase credentials modal
│   ├── context/
│   │   └── CattleGuardContext.tsx   # Global state for Live & Demo modes
│   ├── pages/                       # Overview, LiveTracking, DemoSession, Herd, Geofence, Alerts, Analytics, Settings
│   ├── services/                    # firebase.ts, LiveFirebaseService, DemoSimulationService, NotificationService
│   ├── types/                       # TypeScript interfaces & contracts
│   └── utils/                       # geo.ts (Haversine distance, HDOP rating, audio buzzer)
├── .env.example                     # Environment variable template (placeholders only)
├── .gitignore                       # Excludes .env, node_modules, dist, local files
├── index.html
├── package.json
├── postcss.config.js
├── run_app.bat                      # Windows one-click auto launcher (installs deps, starts server & opens browser)
├── run_app.sh                       # macOS / Linux / Git Bash auto launcher
├── tailwind.config.js
├── tsconfig.json
├── vite.config.ts
└── README.md
```

---

## 🚀 10. Quick Start & Setup

### Option A: One-Click Auto Launch (Recommended)
1. Clone the repository:
   ```bash
   git clone https://github.com/hemang014/CattleGuard.git
   cd CattleGuard
   ```
2. Run the launcher for your OS:
   - **Windows:** Double-click `run_app.bat` (or run `.\run_app.bat` in terminal).
   - **macOS / Linux / Git Bash:**
     ```bash
     chmod +x run_app.sh
     ./run_app.sh
     ```
   The launcher automatically creates `.env` from `.env.example` if missing, installs `node_modules` on first run, starts the Vite dev server, and opens **`http://localhost:5173/`** in your default browser.

### Option B: Manual Setup

### Prerequisites
- **Node.js** `v18+` (or `v20+`) and `npm`
- **Git**
- A **Firebase Realtime Database** project *(optional if only using Demo Mode)*

### 1. Clone the Repository
```bash
git clone https://github.com/hemang014/CattleGuard.git
cd CattleGuard
```

### 2. Install Dependencies
```bash
npm install
```

### 3. Configure Environment Variables
Create a `.env` file from the provided template:
```bash
# macOS / Linux / Git Bash
cp .env.example .env

# Windows PowerShell
Copy-Item .env.example .env
```

Fill in your Firebase Web App credentials in `.env`:
```env
VITE_FIREBASE_API_KEY=YOUR_FIREBASE_API_KEY
VITE_FIREBASE_AUTH_DOMAIN=your-project-id.firebaseapp.com
VITE_FIREBASE_DATABASE_URL=https://your-project-id-default-rtdb.firebaseio.com
VITE_FIREBASE_PROJECT_ID=your-project-id
VITE_FIREBASE_STORAGE_BUCKET=your-project-id.appspot.com
VITE_FIREBASE_MESSAGING_SENDER_ID=123456789012
VITE_FIREBASE_APP_ID=1:123456789012:web:abcdef123456
```

> [!TIP]
> You can also update or test your Firebase credentials directly inside the running app via **Connect Firebase** in the header or the **Settings** tab without editing `.env`.

### 4. Start the Development Server
```bash
npm run dev
```
Open **`http://localhost:5173/`** in your browser (or use `npm run dev -- --host` to preview on devices over your local Wi-Fi network).

### 5. Build & Lint
```bash
# Type-check and create production bundle in dist/
npm run build

# Run linter
npm run lint
```

---

## 🧪 11. Testing Checklist

- [x] **Demo Test 1 (Inside Zone):** Radius `100m`, herd `50m` away &rarr; `INSIDE`, no alert triggered.
- [x] **Demo Test 2 (Outside Zone):** Radius `100m`, herd `150m` away &rarr; `OUTSIDE`, red toast banner, desktop notification, acoustic buzzer alarm, event logged.
- [x] **Demo Test 3 (Re-entry):** Move herd back inside boundary &rarr; Re-entry chime & notification, status returns to `INSIDE`.
- [x] **Demo Test 4 (Automatic Movement):** Route crossing boundary &rarr; Smooth interpolation with single transition exit alert.
- [x] **Demo Test 5 (Manual Dragging):** Dragging livestock marker across boundary &rarr; Live distance update and immediate perimeter detection.
- [x] **Live Test 6 (Firebase Isolation):** Simulated movements in Demo Mode &rarr; Zero writes to Firebase Realtime Database.
- [x] **Live Test 7 (Geofence Sync):** Saving geofence in Live Mode &rarr; Updates `/geofence` in Firebase RTDB.
- [x] **Live Test 8 (Missing Telemetry):** Disconnected state handled gracefully &rarr; Displays `NO_DATA` without fabricated coordinates.
