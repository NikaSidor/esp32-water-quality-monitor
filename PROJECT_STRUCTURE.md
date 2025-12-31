# Project Structure

Complete overview of the ESP32 Water Quality Monitor project structure.

## 📁 Directory Layout

```
esp32-water-quality-monitor/
├── src/
│   └── main.cpp                 # Main firmware (1200+ lines)
├── platformio.ini               # PlatformIO configuration
├── README.md                    # Main documentation
├── CALIBRATION.md              # Sensor calibration guide
├── QUICKSTART.md               # Quick start guide
├── EXAMPLES.md                 # Integration examples
├── PROJECT_STRUCTURE.md        # This file
├── LICENSE                      # MIT License
└── .gitignore                  # Git ignore file
```

## 📄 File Descriptions

### Core Files

#### `src/main.cpp` (Main Firmware)
**Size:** ~1200 lines  
**Language:** C++  
**Purpose:** Complete ESP32 firmware for water quality monitoring

**Sections:**
1. **Configuration** (lines 1-100)
   - WiFi settings
   - MQTT configuration
   - Sensor pin definitions
   - Calibration constants

2. **Data Structures** (lines 101-200)
   - SensorData struct
   - Configuration struct
   - Global variables

3. **WiFi Functions** (lines 300-400)
   - setupWiFi()
   - checkWiFiConnection()
   - reconnectWiFi()

4. **MQTT Functions** (lines 401-550)
   - setupMQTT()
   - checkMQTTConnection()
   - reconnectMQTT()
   - publishSensorData()
   - mqttCallback()

5. **Sensor Functions** (lines 551-800)
   - initSensors()
   - readPHSensor()
   - readORPSensor()
   - readTDSSensor()
   - readECSensor()
   - readSaltSensor()
   - readTemperatureSensor()
   - readAllSensors()
   - calculateAverage()

6. **Configuration Functions** (lines 801-900)
   - loadConfig()
   - saveConfig()
   - resetConfig()

7. **Web Server Functions** (lines 901-1100)
   - setupWebServer()
   - handleRoot()
   - handleConfig()
   - handleSaveConfig()
   - handleStatus()
   - handleRestart()

8. **OTA Functions** (lines 1101-1150)
   - setupOTA()

9. **Utility Functions** (lines 1151-1200)
   - setupTime()
   - getUnixTimestamp()
   - printSensorData()
   - blinkLED()

#### `platformio.ini`
**Purpose:** PlatformIO project configuration

**Contents:**
- Platform: espressif32
- Board: esp32dev
- Framework: arduino
- Libraries:
  - WiFiManager (v2.0.16-rc.2)
  - PubSubClient (v2.8)
  - ArduinoJson (v6.21.3)
- Upload configuration
- OTA configuration
- Build flags

### Documentation Files

#### `README.md`
**Size:** ~800 lines  
**Purpose:** Main project documentation

**Sections:**
- Feature overview
- Hardware requirements
- Installation instructions (PlatformIO & Arduino IDE)
- Configuration guide
- MQTT topics
- Web interface
- OTA updates
- Troubleshooting
- Integration examples
- API reference

#### `CALIBRATION.md`
**Size:** ~600 lines  
**Purpose:** Comprehensive sensor calibration guide

**Contents:**
- Required materials
- Calibration procedures for each sensor:
  - pH (three-point, two-point, single-point)
  - ORP (standard solution, Zobell's method)
  - TDS (single-point with temperature compensation)
  - EC (calibration factor calculation)
  - Temperature (ice bath method)
  - Salinity (derived from EC/TDS)
- Calibration schedule
- Maintenance tips
- Troubleshooting
- Reference values

#### `QUICKSTART.md`
**Size:** ~300 lines  
**Purpose:** Fast track setup guide

**Contents:**
- 15-minute setup guide
- Hardware connection diagrams
- Software installation (quick)
- WiFi configuration
- MQTT setup
- Verification checklist
- Common issues & quick fixes
- Test procedures
- Next steps

#### `EXAMPLES.md`
**Size:** ~600 lines  
**Purpose:** Integration examples for various platforms

**Contents:**
- Home Assistant (YAML configs)
- Node-RED (flows)
- InfluxDB + Grafana (setup & queries)
- Python integration (MQTT subscriber, data logger, REST API)
- Mobile app integration (MQTT Dashboard, Telegram bot)
- Alert systems (Twilio SMS, Email)
- Data visualization (Matplotlib)
- Webhook integration

#### `LICENSE`
**Type:** MIT License  
**Purpose:** Open source license

#### `.gitignore`
**Purpose:** Git ignore patterns

**Excludes:**
- PlatformIO build artifacts
- Compiled files
- IDE files
- Credentials
- Configuration files
- Log files

## 🔧 Key Features by File

### Main Firmware (`main.cpp`)

✅ **Connectivity**
- WiFi with WiFiManager (captive portal)
- MQTT client with auto-reconnection
- Web server (port 80)
- OTA updates

✅ **Sensors**
- 6 sensor types supported
- Analog input reading (ADC)
- UART communication (for integrated modules)
- Data averaging (5 samples)
- Temperature compensation
- Calibration support

✅ **Data Management**
- JSON formatted data
- MQTT QoS 1 with retain
- SPIFFS configuration storage
- NTP time synchronization
- Timestamp with each reading

✅ **User Interface**
- Web dashboard with real-time data
- Configuration page
- Status API (JSON endpoint)
- Remote restart
- Auto-refresh display

✅ **Reliability**
- Watchdog protection
- Error handling
- Auto-reconnection
- LED status indication
- Serial logging

## 📊 Code Statistics

```
Total Lines:      ~3500 lines
Main Firmware:    ~1200 lines (C++)
Documentation:    ~2300 lines (Markdown)
Configuration:    ~50 lines (INI)

Languages:
- C++:            1200 lines (34%)
- Markdown:       2300 lines (66%)

Comments:
- Code comments:  ~300 lines
- Function docs:  ~150 lines
```

## 🔌 Hardware Connections

### Default Pin Mapping

| ESP32 Pin | Function | Description |
|-----------|----------|-------------|
| GPIO 34 | pH Sensor | Analog input (ADC1_CH6) |
| GPIO 35 | ORP Sensor | Analog input (ADC1_CH7) |
| GPIO 32 | TDS Sensor | Analog input (ADC1_CH4) |
| GPIO 33 | EC Sensor | Analog input (ADC1_CH5) |
| GPIO 25 | Salt Sensor | Analog input (ADC2_CH8) |
| GPIO 26 | Temp Sensor | Analog input (ADC2_CH9) |
| GPIO 16 | UART RX | Serial communication with sensors |
| GPIO 17 | UART TX | Serial communication with sensors |
| GPIO 2 | LED | Built-in LED for status |

**Notes:**
- All pins are configurable via constants in `main.cpp`
- ADC1 pins are preferred (ADC2 used by WiFi)
- UART can be changed to any GPIO pins

## 🌐 Network Endpoints

### Web Interface

| Endpoint | Method | Description | Returns |
|----------|--------|-------------|---------|
| `/` | GET | Dashboard | HTML page |
| `/config` | GET | Configuration form | HTML page |
| `/save` | POST | Save configuration | HTML redirect |
| `/status` | GET | System status | JSON |
| `/restart` | GET | Restart device | HTML page |

### MQTT Topics

| Topic | Direction | Format | QoS | Retain |
|-------|-----------|--------|-----|--------|
| `water_monitor/ph` | Publish | JSON | 1 | Yes |
| `water_monitor/orp` | Publish | JSON | 1 | Yes |
| `water_monitor/tds` | Publish | JSON | 1 | Yes |
| `water_monitor/ec` | Publish | JSON | 1 | Yes |
| `water_monitor/salt` | Publish | JSON | 1 | Yes |
| `water_monitor/temperature` | Publish | JSON | 1 | Yes |
| `water_monitor/status` | Publish | JSON | 1 | Yes |

## 💾 Memory Usage

**Flash Memory:**
- Firmware: ~800 KB
- SPIFFS: ~200 KB (reserved for config)
- OTA: ~800 KB (for updates)
- Total: ~1.8 MB (of 4 MB available)

**RAM:**
- Static: ~50 KB
- Dynamic: ~100 KB
- Free: ~120 KB (of 320 KB available)

**SPIFFS Storage:**
- config.json: ~500 bytes
- Available: ~199.5 KB

## ⚙️ Configuration Parameters

### Editable Constants (main.cpp)

**WiFi:**
```cpp
WIFI_SSID              // Fallback WiFi SSID
WIFI_PASSWORD          // Fallback WiFi password
WIFI_RECONNECT_INTERVAL // 5000ms
```

**MQTT:**
```cpp
MQTT_BROKER           // Broker IP/hostname
MQTT_PORT             // 1883 (default)
MQTT_USER             // Username
MQTT_PASSWORD         // Password
MQTT_CLIENT_ID        // "ESP32_WaterMonitor"
MQTT_RECONNECT_INTERVAL // 5000ms
```

**Sensors:**
```cpp
UART_SENSOR_RX        // GPIO 16
UART_SENSOR_TX        // GPIO 17
PIN_PH_SENSOR         // GPIO 34
PIN_ORP_SENSOR        // GPIO 35
PIN_TDS_SENSOR        // GPIO 32
PIN_EC_SENSOR         // GPIO 33
PIN_SALT_SENSOR       // GPIO 25
PIN_TEMP_SENSOR       // GPIO 26
```

**Data Collection:**
```cpp
SENSOR_READ_INTERVAL   // 5000ms
MQTT_PUBLISH_INTERVAL  // 30000ms
AVERAGING_SAMPLES      // 5 samples
SENSOR_TIMEOUT         // 3000ms
```

**Calibration:**
```cpp
PH_CALIBRATION_OFFSET  // 0.0
PH_CALIBRATION_SLOPE   // 1.0
ORP_CALIBRATION_OFFSET // 0.0
TDS_CALIBRATION_FACTOR // 0.5
EC_CALIBRATION_FACTOR  // 1.0
```

## 🔄 Data Flow

```
┌─────────────┐
│   Sensors   │
└──────┬──────┘
       │ (Analog/UART)
       ↓
┌──────────────────┐
│  ESP32 Reading   │
│  - ADC Convert   │
│  - Averaging     │
│  - Calibration   │
└──────┬───────────┘
       │
       ↓
┌──────────────────┐
│  Data Structure  │
│  (SensorData)    │
└──────┬───────────┘
       │
       ├─→ Serial Monitor (Debug)
       │
       ├─→ Web Interface (HTTP)
       │
       └─→ MQTT Publish (JSON)
              │
              ↓
       ┌──────────────┐
       │ MQTT Broker  │
       └──────┬───────┘
              │
              ├─→ Home Assistant
              ├─→ Node-RED
              ├─→ InfluxDB
              └─→ Custom Apps
```

## 🚀 Deployment Checklist

### Before Upload
- [ ] Set WiFi credentials (or use WiFiManager)
- [ ] Set MQTT broker details
- [ ] Configure sensor pins (if different)
- [ ] Set calibration constants (if known)
- [ ] Change OTA password
- [ ] Verify upload port in platformio.ini

### First Boot
- [ ] Monitor serial output (115200 baud)
- [ ] Connect to "WaterMonitor-AP" (if using WiFiManager)
- [ ] Configure WiFi
- [ ] Verify IP address assignment
- [ ] Check MQTT connection
- [ ] Verify sensor readings

### Post-Deployment
- [ ] Calibrate sensors (see CALIBRATION.md)
- [ ] Test all sensors in known solutions
- [ ] Configure web settings
- [ ] Set up MQTT subscriber
- [ ] Create dashboards (Home Assistant/Grafana)
- [ ] Configure alerts
- [ ] Test OTA update
- [ ] Document your setup

## 📚 Dependencies

### Required Libraries

| Library | Version | Purpose |
|---------|---------|---------|
| WiFi | Built-in | ESP32 WiFi connectivity |
| WiFiManager | 2.0.16-rc.2 | Easy WiFi configuration |
| PubSubClient | 2.8 | MQTT client |
| ArduinoJson | 6.21.3 | JSON parsing/generation |
| WebServer | Built-in | HTTP web server |
| SPIFFS | Built-in | File system for config |
| ArduinoOTA | Built-in | Over-the-air updates |

### Optional Libraries

| Library | Purpose |
|---------|---------|
| ESPAsyncWebServer | Async web server (alternative) |
| AsyncMqttClient | Async MQTT (alternative) |
| Wire | I2C sensors (if needed) |
| OneWire | DS18B20 temp sensor (if needed) |
| DallasTemperature | DS18B20 library (if needed) |

## 🔐 Security Considerations

### Default Passwords (MUST CHANGE!)
```cpp
WiFiManager AP: "waterquality"
OTA Password: "waterquality"
```

### Recommendations
1. Change all default passwords
2. Use strong MQTT credentials
3. Enable MQTT authentication
4. Consider MQTT over TLS
5. Restrict web server access (firewall)
6. Keep firmware updated
7. Disable serial debug in production

## 📞 Support & Resources

### Documentation
- README.md - Main documentation
- CALIBRATION.md - Sensor calibration
- QUICKSTART.md - Quick setup
- EXAMPLES.md - Integration examples

### External Resources
- [ESP32 Documentation](https://docs.espressif.com/)
- [PlatformIO Docs](https://docs.platformio.org/)
- [MQTT Protocol](https://mqtt.org/)
- [Home Assistant MQTT](https://www.home-assistant.io/integrations/mqtt/)

### Community
- GitHub Issues
- GitHub Discussions
- PlatformIO Community
- Home Assistant Forum

---

**Project Version:** 1.0.0  
**Last Updated:** 2026-01-01  
**Maintainer:** ESP32 Water Quality Monitor Team

