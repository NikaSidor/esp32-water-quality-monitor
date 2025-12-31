# Changelog

All notable changes to the ESP32 Water Quality Monitor project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2026-01-01

### 🎉 Initial Release

Complete water quality monitoring system with WiFi and MQTT support.

### ✨ Added

#### Core Features
- **Multi-Sensor Support**
  - pH sensor (0-14 pH range)
  - ORP sensor (-2000 to +2000 mV)
  - TDS sensor (Total Dissolved Solids in ppm)
  - EC sensor (Electrical Conductivity in μS/cm)
  - Salinity sensor (parts per thousand)
  - Temperature sensor (°C)

#### Connectivity
- **WiFi Management**
  - WiFiManager integration for easy setup
  - Captive portal configuration (AP: "WaterMonitor-AP")
  - Automatic reconnection on connection loss
  - Fallback to hardcoded credentials
  - Connection status monitoring

- **MQTT Client**
  - PubSubClient integration
  - QoS 1 (guaranteed delivery)
  - Retain flag for last values
  - Auto-reconnection logic
  - Configurable broker settings
  - Individual topics per sensor
  - JSON formatted messages with timestamps

#### Data Processing
- **Sensor Management**
  - Analog sensor reading (ADC)
  - UART communication support
  - Data averaging (5 samples default)
  - Temperature compensation for TDS/EC
  - Calibration support (offset & slope)
  - Error handling and validation

#### User Interface
- **Web Interface**
  - Real-time dashboard with current readings
  - Configuration page for MQTT settings
  - Status API (JSON endpoint)
  - Remote restart capability
  - Auto-refresh display (5 seconds)
  - Responsive design for mobile

#### Configuration
- **Persistent Storage**
  - SPIFFS file system integration
  - JSON configuration file
  - Save/load MQTT settings
  - Configurable publish interval
  - OTA enable/disable setting

#### Updates
- **OTA (Over-The-Air)**
  - ArduinoOTA integration
  - Password-protected updates
  - Progress monitoring
  - Error handling
  - Firmware and filesystem updates

#### Monitoring & Debug
- **Logging System**
  - Serial output (115200 baud)
  - Detailed debug messages
  - Sensor reading logs
  - Connection status logs
  - Error reporting

- **Status Indication**
  - Built-in LED status indicator
  - Blink patterns for different states
  - Visual feedback for operations

#### Time Synchronization
- **NTP Client**
  - Automatic time sync
  - Unix timestamp for all readings
  - Configurable timezone
  - DST support

### 📚 Documentation

#### User Documentation
- **README.md** - Comprehensive project documentation
  - Feature overview
  - Hardware requirements
  - Installation guide (PlatformIO & Arduino IDE)
  - Configuration instructions
  - MQTT topics reference
  - Web interface guide
  - OTA update instructions
  - Troubleshooting section
  - Integration examples

- **QUICKSTART.md** - Fast-track setup guide
  - 15-minute setup instructions
  - Hardware connection diagrams
  - Quick configuration steps
  - Verification checklist
  - Common issues & fixes

- **CALIBRATION.md** - Sensor calibration guide
  - Required materials list
  - Step-by-step calibration procedures
  - Three-point pH calibration
  - ORP calibration methods
  - TDS/EC calibration
  - Temperature calibration
  - Maintenance tips
  - Troubleshooting guide

- **EXAMPLES.md** - Integration examples
  - Home Assistant configuration
  - Node-RED flows
  - InfluxDB + Grafana setup
  - Python MQTT subscriber
  - Data logging scripts
  - Alert systems (SMS, Email)
  - Telegram bot integration
  - Data visualization examples

- **WIRING_DIAGRAM.md** - Hardware connection guide
  - Detailed pin assignments
  - Connection diagrams
  - Voltage divider circuits
  - Power supply options
  - Protection circuits
  - Component recommendations
  - Assembly instructions
  - Troubleshooting wiring issues

- **PROJECT_STRUCTURE.md** - Project overview
  - Directory layout
  - File descriptions
  - Code structure
  - Feature breakdown
  - Memory usage
  - Configuration parameters
  - Data flow diagram

#### Configuration Files
- **platformio.ini** - PlatformIO configuration
  - ESP32 platform setup
  - Library dependencies
  - Upload configuration
  - OTA configuration
  - Build flags

- **.gitignore** - Git ignore patterns
  - Build artifacts
  - IDE files
  - Credentials
  - Configuration files

- **LICENSE** - MIT License

### 🔧 Technical Specifications

#### Hardware Support
- ESP32-WROOM-32
- ESP32-DevKitC
- ESP32-WROVER
- Generic ESP32 boards

#### Pin Configuration
- GPIO 34: pH sensor (ADC1_CH6)
- GPIO 35: ORP sensor (ADC1_CH7)
- GPIO 32: TDS sensor (ADC1_CH4)
- GPIO 33: EC sensor (ADC1_CH5)
- GPIO 25: Salinity sensor (ADC2_CH8)
- GPIO 26: Temperature sensor (ADC2_CH9)
- GPIO 16: UART RX (Serial2)
- GPIO 17: UART TX (Serial2)
- GPIO 2: Status LED

#### Memory Usage
- Flash: ~800 KB firmware
- SPIFFS: ~200 KB reserved
- RAM: ~150 KB used
- Free RAM: ~120 KB

#### Performance
- Boot time: 5-10 seconds
- WiFi connection: 3-5 seconds
- MQTT connection: 1-2 seconds
- Sensor read interval: 5 seconds (configurable)
- MQTT publish interval: 30 seconds (configurable)
- Power consumption: 150-250mA @ 5V

#### Network Protocols
- WiFi 802.11 b/g/n (2.4 GHz)
- MQTT v3.1.1
- HTTP/1.1
- NTP
- mDNS (for OTA)

#### Data Format
- JSON message format
- Unix timestamp
- Sensor identification
- Value with unit
- Device ID

### 🔒 Security

#### Default Credentials (Must Change!)
- WiFiManager AP password: "waterquality"
- OTA password: "waterquality"

#### Security Features
- Password-protected OTA updates
- MQTT authentication support
- Configurable credentials
- SPIFFS configuration storage

### 📦 Dependencies

#### Required Libraries
- WiFi (built-in) - ESP32 WiFi
- WiFiManager v2.0.16-rc.2 - WiFi configuration
- PubSubClient v2.8 - MQTT client
- ArduinoJson v6.21.3 - JSON processing
- WebServer (built-in) - HTTP server
- SPIFFS (built-in) - File system
- ArduinoOTA (built-in) - OTA updates

### 🐛 Known Issues

None at initial release.

### 🚀 Future Plans

#### Version 1.1.0 (Planned)
- [ ] MQTT over TLS (secure connection)
- [ ] Deep sleep mode for battery operation
- [ ] Multi-language web interface
- [ ] Sensor calibration via web interface
- [ ] Data logging to SD card
- [ ] Alarm thresholds configuration
- [ ] Email/SMS alerts
- [ ] Historical data graphs

#### Version 1.2.0 (Planned)
- [ ] HomeKit integration
- [ ] Google Home integration
- [ ] Alexa integration
- [ ] Mobile app (Android/iOS)
- [ ] Cloud dashboard
- [ ] Multi-device support
- [ ] Sensor auto-calibration

#### Version 2.0.0 (Future)
- [ ] ESP32-S3 support
- [ ] Bluetooth Low Energy (BLE)
- [ ] LoRaWAN support
- [ ] Solar power support
- [ ] Machine learning predictions
- [ ] Advanced analytics

### 📝 Notes

- First stable release
- Tested with ESP32-WROOM-32
- Compatible with PlatformIO 6.x
- Compatible with Arduino IDE 2.x
- Requires Arduino ESP32 core 2.0.x or later

### 🙏 Acknowledgments

- ESP32 Arduino Core team
- PubSubClient library by Nick O'Leary
- WiFiManager library by tzapu
- ArduinoJson library by Benoit Blanchon
- Community contributors and testers

---

## Version History

| Version | Date | Description |
|---------|------|-------------|
| 1.0.0 | 2026-01-01 | Initial release |

---

**How to Update:**

### From Source
```bash
git pull origin main
pio run --target upload
```

### Via OTA
```bash
pio run -e esp32dev_ota --target upload
```

### Via Arduino IDE
1. Download latest release
2. Open in Arduino IDE
3. Upload to ESP32

---

**Breaking Changes:** None (initial release)

**Migration Guide:** Not applicable (initial release)

---

For detailed information about each version, see the corresponding release notes on GitHub.

