# 🚀 Quick Start Guide

Get your ESP32 Water Quality Monitor up and running in 15 minutes!

## ⚡ Fast Track Setup

### Step 1: Hardware Connection (5 minutes)

**Minimum Setup:**
```
ESP32 Pin → Sensor
-----------------
GPIO 34 → pH Sensor (Analog Out)
GPIO 35 → ORP Sensor (Analog Out)
GPIO 32 → TDS Sensor (Analog Out)
GPIO 26 → Temperature Sensor (Analog Out)
GND     → All sensor GND
3.3V    → All sensor VCC
```

**Alternative UART Setup:**
```
ESP32 Pin → WQM-359 Module
--------------------------
GPIO 16 (RX) → TX
GPIO 17 (TX) → RX
GND          → GND
5V           → VCC
```

### Step 2: Software Setup (5 minutes)

#### Option A: PlatformIO (Recommended)

```bash
# Install PlatformIO
pip install platformio

# Clone project
git clone [your-repo-url]
cd esp32-water-quality-monitor

# Build and upload
pio run --target upload

# Monitor serial output
pio device monitor
```

#### Option B: Arduino IDE

```bash
1. Open Arduino IDE
2. Install ESP32 board support (see README.md)
3. Install libraries: WiFiManager, PubSubClient, ArduinoJson
4. Open src/main.cpp (rename to .ino)
5. Select Board: ESP32 Dev Module
6. Click Upload
```

### Step 3: WiFi Configuration (2 minutes)

```
1. Power on ESP32
2. Connect to WiFi: "WaterMonitor-AP" (password: waterquality)
3. Browser will open automatically
4. Select your WiFi network and enter password
5. Click Save
6. ESP32 will restart and connect
```

### Step 4: MQTT Setup (3 minutes)

**Using Web Interface:**
```
1. Find ESP32 IP address from serial monitor
2. Open browser: http://[ESP32_IP]
3. Click "Configuration"
4. Enter:
   - MQTT Broker: your.mqtt.broker.com
   - Port: 1883
   - Username: your_username
   - Password: your_password
5. Click "Save Configuration"
```

**Alternative: Edit Code Before Upload:**
```cpp
// In src/main.cpp, change these lines:
#define MQTT_BROKER "192.168.1.100"  // Your MQTT broker IP
#define MQTT_PORT 1883
#define MQTT_USER "mqtt_user"        // Your MQTT username
#define MQTT_PASSWORD "mqtt_pass"    // Your MQTT password
```

### Step 5: Verify (1 minute)

```bash
# Subscribe to all topics
mosquitto_sub -h your.broker.com -t "water_monitor/#" -u user -P pass

# You should see:
{"timestamp":1735689720,"sensor":"ph","value":7.2,"unit":"pH"}
{"timestamp":1735689720,"sensor":"temperature","value":24.5,"unit":"°C"}
...
```

## ✅ Verification Checklist

- [ ] ESP32 powers on (LED lights up)
- [ ] WiFi connected (check serial monitor: "WiFi connected")
- [ ] MQTT connected (check serial monitor: "Connected!")
- [ ] Sensors reading (values displayed on serial monitor)
- [ ] Data publishing (MQTT messages received)
- [ ] Web interface accessible (http://[ESP32_IP])

## 🔧 Common Issues & Quick Fixes

### WiFi Not Connecting
```bash
Problem: ESP32 can't connect to WiFi
Fix 1: Ensure WiFi is 2.4 GHz (not 5 GHz)
Fix 2: Check SSID and password
Fix 3: Reset WiFi settings (see below)
```

**Reset WiFi Settings:**
```cpp
// Uncomment this line in main.cpp, upload, then comment again
wm.resetSettings();
```

### MQTT Not Connecting
```bash
Problem: MQTT connection fails
Fix 1: Test broker: mosquitto_sub -h broker -t test
Fix 2: Check firewall/port forwarding
Fix 3: Verify credentials
Fix 4: Check serial monitor for error code
```

**MQTT Error Codes:**
```
-4: Connection timeout → Check broker IP
-3: Connection lost → Network issue
-2: Connect failed → Check port (usually 1883)
 4: Bad credentials → Check username/password
```

### Sensors Not Reading
```bash
Problem: All sensors show 0.00 or weird values
Fix 1: Check wiring (especially GND and VCC)
Fix 2: Verify sensor power (3.3V or 5V?)
Fix 3: Check pin assignments in code
Fix 4: Test with multimeter
```

## 📱 Quick Access URLs

After setup, bookmark these:

- **Dashboard**: http://[ESP32_IP]/
- **Configuration**: http://[ESP32_IP]/config
- **Status API**: http://[ESP32_IP]/status
- **Restart**: http://[ESP32_IP]/restart

## 📊 Test Your Setup

### Test 1: Serial Monitor
```
Expected output:
=================================
ESP32 Water Quality Monitor
WQM-359 8-in-1 Sensor System
=================================

✓ SPIFFS mounted successfully
✓ WiFi connected successfully!
IP Address: 192.168.1.100
✓ MQTT Connected!
✓ Sensors initialized successfully

--- Sensor Readings ---
pH:          7.20
ORP:         350.5 mV
TDS:         245.3 ppm
EC:          490.6 μS/cm
Salinity:    0.25 ppt
Temperature: 24.8 °C
----------------------
```

### Test 2: Web Interface
```
1. Open http://[ESP32_IP]
2. Should see current readings
3. WiFi: Connected (green)
4. MQTT: Connected (green)
5. Readings update every 5 seconds
```

### Test 3: MQTT Messages
```bash
# Subscribe and wait for messages
mosquitto_sub -h broker -t "water_monitor/#" -v

# Expected output:
water_monitor/ph {"timestamp":1735689720,"sensor":"ph","value":7.2,"unit":"pH"}
water_monitor/temperature {"timestamp":1735689720,"sensor":"temperature","value":24.5,"unit":"°C"}
```

## 🎯 Next Steps

### Calibration (Important!)
```
⚠️ Sensors need calibration for accurate readings!

See CALIBRATION.md for detailed instructions.

Quick calibration:
1. pH: Use pH 7.0 buffer solution
2. TDS: Use 1413 μS/cm solution
3. Temperature: Check with thermometer
```

### Integration Examples

**Home Assistant:**
```yaml
# Add to configuration.yaml
mqtt:
  sensor:
    - name: "Pool pH"
      state_topic: "water_monitor/ph"
      value_template: "{{ value_json.value }}"
      unit_of_measurement: "pH"
```

**Node-RED:**
```
1. Add MQTT In node
2. Topic: water_monitor/#
3. Add JSON node
4. Add Debug node
5. Deploy and watch data flow
```

**Python Script:**
```python
import paho.mqtt.client as mqtt
import json

def on_message(client, userdata, msg):
    data = json.loads(msg.payload)
    print(f"{data['sensor']}: {data['value']} {data['unit']}")

client = mqtt.Client()
client.on_message = on_message
client.connect("broker.com", 1883)
client.subscribe("water_monitor/#")
client.loop_forever()
```

## 📈 Monitoring Options

### Option 1: Built-in Web Interface
- Simple, no additional software needed
- Real-time readings
- Status monitoring
- http://[ESP32_IP]

### Option 2: MQTT Dashboard App
- **IoT MQTT Panel** (Android)
- **MQTTool** (iOS)
- Subscribe to topics, create widgets

### Option 3: Home Automation
- **Home Assistant** - Full automation platform
- **Node-RED** - Visual flow-based programming
- **OpenHAB** - Open home automation

### Option 4: Data Logging
- **InfluxDB** - Time-series database
- **Grafana** - Beautiful dashboards
- **ThingSpeak** - IoT analytics

## 🔒 Security Hardening (Recommended)

```cpp
// Change default passwords:
// 1. WiFiManager AP password (in main.cpp)
wm.autoConnect("WaterMonitor-AP", "YOUR_STRONG_PASSWORD");

// 2. OTA password (in main.cpp)
ArduinoOTA.setPassword("YOUR_STRONG_PASSWORD");

// 3. Use strong MQTT credentials
#define MQTT_USER "secure_username"
#define MQTT_PASSWORD "secure_strong_password_123"
```

## 📞 Getting Help

### Check Serial Monitor First
```
Upload code with:
- Monitor Speed: 115200
- Look for error messages
- Note error codes
```

### Documentation
- Full README: [README.md](README.md)
- Calibration Guide: [CALIBRATION.md](CALIBRATION.md)
- Issues: GitHub Issues

### Debug Mode
```cpp
// Enable more detailed logging
#define CORE_DEBUG_LEVEL 5  // Verbose
```

## 🎉 Success!

If you reached here, your water monitor is running! 

**Your monitoring system:**
- ✅ Reads 6 water parameters
- ✅ Connects to WiFi automatically
- ✅ Publishes to MQTT every 30 seconds
- ✅ Has web interface for configuration
- ✅ Supports OTA updates
- ✅ Stores configuration persistently

**Next recommendations:**
1. Calibrate sensors (see CALIBRATION.md)
2. Set up data visualization (Home Assistant/Grafana)
3. Configure alerts for abnormal values
4. Create backup of configuration
5. Document your specific sensor setup

---

**Enjoy your water quality monitoring! 🌊**

Need help? Check [README.md](README.md) or open an issue on GitHub.

