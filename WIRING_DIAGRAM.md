# Wiring Diagram & Hardware Setup

Complete hardware connection guide for ESP32 Water Quality Monitor.

## 🔌 Connection Options

### Option 1: Individual Analog Sensors (Recommended for DIY)

```
┌─────────────────────────────────────────────────────────────┐
│                         ESP32 Board                         │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  GPIO 34 (ADC1_CH6) ────────────► pH Sensor (Analog Out)   │
│  GPIO 35 (ADC1_CH7) ────────────► ORP Sensor (Analog Out)  │
│  GPIO 32 (ADC1_CH4) ────────────► TDS Sensor (Analog Out)  │
│  GPIO 33 (ADC1_CH5) ────────────► EC Sensor (Analog Out)   │
│  GPIO 25 (ADC2_CH8) ────────────► Salt Sensor (Analog Out) │
│  GPIO 26 (ADC2_CH9) ────────────► Temp Sensor (Analog Out) │
│                                                             │
│  3.3V ──────────────────────────► All Sensors VCC          │
│  GND ───────────────────────────► All Sensors GND          │
│                                                             │
│  GPIO 2 (Built-in LED) ─────────► Status Indicator         │
│                                                             │
│  USB Port ──────────────────────► Programming & Power      │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

### Option 2: WQM-359 Module (UART Communication)

```
┌─────────────────────────────────────────────────────────────┐
│                         ESP32 Board                         │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  GPIO 16 (RX2) ──────────────────► WQM-359 TX              │
│  GPIO 17 (TX2) ──────────────────► WQM-359 RX              │
│                                                             │
│  5V ─────────────────────────────► WQM-359 VCC             │
│  GND ────────────────────────────► WQM-359 GND             │
│                                                             │
│  GPIO 2 (Built-in LED) ──────────► Status Indicator        │
│                                                             │
│  USB Port ───────────────────────► Programming & Power     │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

## 📋 Detailed Pin Assignments

### ESP32 Pin Configuration

| ESP32 Pin | Function | Type | Sensor | Notes |
|-----------|----------|------|--------|-------|
| GPIO 34 | ADC1_CH6 | Input | pH | Analog input only |
| GPIO 35 | ADC1_CH7 | Input | ORP | Analog input only |
| GPIO 32 | ADC1_CH4 | Input/Output | TDS | Can be changed |
| GPIO 33 | ADC1_CH5 | Input/Output | EC | Can be changed |
| GPIO 25 | ADC2_CH8 | Input/Output | Salinity | Avoid if WiFi active |
| GPIO 26 | ADC2_CH9 | Input/Output | Temperature | Avoid if WiFi active |
| GPIO 16 | RX2 | Input | UART RX | Serial2 |
| GPIO 17 | TX2 | Output | UART TX | Serial2 |
| GPIO 2 | LED | Output | Status LED | Built-in LED |
| 3.3V | Power | Output | Sensor Power | Max 600mA total |
| 5V | Power | Output | Module Power | From USB/VIN |
| GND | Ground | - | Common Ground | Multiple GND pins |

### Important Notes

⚠️ **ADC1 vs ADC2:**
- ADC1 (GPIO 32-39): Can be used anytime
- ADC2 (GPIO 0, 2, 4, 12-15, 25-27): Cannot be used when WiFi is active
- **Recommendation:** Use ADC1 pins for critical sensors

⚠️ **Voltage Levels:**
- ESP32 ADC input: 0-3.3V (NOT 5V tolerant!)
- Use voltage divider if sensor outputs 5V
- Formula: Vout = Vin × (R2 / (R1 + R2))

⚠️ **Current Limitations:**
- 3.3V pin: Max 600mA total
- Each GPIO: Max 40mA
- Use external power supply if sensors draw more current

## 🔧 Sensor-Specific Wiring

### pH Sensor Module

**Typical pH Sensor Board:**
```
pH Sensor Board          ESP32
─────────────────        ─────────
VCC (3.3V-5V)    ───────► 3.3V or 5V
GND              ───────► GND
AO (Analog Out)  ───────► GPIO 34
DO (Digital Out) ───────► (Not used)
```

**Voltage Divider (if 5V output):**
```
pH Sensor AO ───┬─── 10kΩ ───┬─── ESP32 GPIO 34
                │            │
                │            └─── 20kΩ ─── GND
                │
              (5V)         (1.65V to ESP32)
```

### ORP Sensor Module

```
ORP Sensor Board         ESP32
─────────────────        ─────────
VCC (5V)         ───────► 5V
GND              ───────► GND
AO (Analog Out)  ───────► GPIO 35 (via voltage divider if needed)
```

**ORP Sensor Characteristics:**
- Output: 0-5V (typically 2.5V at 0mV ORP)
- Range: -2000mV to +2000mV
- Response time: 1-2 minutes

### TDS Sensor Module

```
TDS Sensor Board         ESP32
─────────────────        ─────────
VCC (3.3V-5V)    ───────► 3.3V
GND              ───────► GND
A (Analog Out)   ───────► GPIO 32
```

**TDS Sensor Notes:**
- Requires temperature compensation
- Connect temperature sensor for accurate readings
- Keep probe submerged during measurement

### EC Sensor Module

```
EC Sensor Board          ESP32
─────────────────        ─────────
VCC (3.3V-5V)    ───────► 3.3V
GND              ───────► GND
AO (Analog Out)  ───────► GPIO 33
```

### Temperature Sensor Options

#### Option A: LM35 (Analog)
```
LM35 Temperature Sensor  ESP32
────────────────────     ─────────
VCC (5V)         ───────► 5V
VOUT             ───────► GPIO 26 (via voltage divider)
GND              ───────► GND
```

**LM35 Characteristics:**
- Output: 10mV per °C
- Range: -55°C to +150°C
- Accuracy: ±0.5°C

#### Option B: DS18B20 (Digital, OneWire)
```
DS18B20 Temperature      ESP32
────────────────────     ─────────
VCC (3.3V)       ───────► 3.3V
DATA             ───────► GPIO 26 (with 4.7kΩ pull-up to 3.3V)
GND              ───────► GND
```

**DS18B20 Characteristics:**
- Protocol: OneWire digital
- Range: -55°C to +125°C
- Accuracy: ±0.5°C
- Requires OneWire library

#### Option C: NTC Thermistor (Analog)
```
NTC Thermistor           ESP32
──────────────           ─────────
One leg          ───────► 3.3V
Other leg        ───┬───► GPIO 26
                    │
                    └───► 10kΩ resistor to GND
```

## 🛠️ Complete Wiring Example

### Full System with All Sensors

```
                    ┌─────────────────────────────────────┐
                    │          ESP32-WROOM-32             │
                    │                                     │
     pH Sensor ─────┤ GPIO 34 (ADC1_CH6)                 │
    ORP Sensor ─────┤ GPIO 35 (ADC1_CH7)                 │
    TDS Sensor ─────┤ GPIO 32 (ADC1_CH4)                 │
     EC Sensor ─────┤ GPIO 33 (ADC1_CH5)                 │
   Salt Sensor ─────┤ GPIO 25 (ADC2_CH8)                 │
   Temp Sensor ─────┤ GPIO 26 (ADC2_CH9)                 │
                    │                                     │
                    │ 3.3V ├──┬──┬──┬──┬──┬── All VCC    │
                    │ GND  ├──┴──┴──┴──┴──┴── All GND    │
                    │                                     │
                    │ 5V ──────────────────── Power In    │
                    │ GND ─────────────────── Power GND   │
                    │                                     │
                    │ USB ─────────────────── PC/Charger  │
                    └─────────────────────────────────────┘
```

## 🔋 Power Supply Options

### Option 1: USB Power (Simplest)
```
USB Cable (5V, 1A+) ──► ESP32 USB Port
```
- **Pros:** Simple, safe, includes programming
- **Cons:** Requires USB connection
- **Use case:** Development, testing

### Option 2: External 5V Supply
```
5V Power Supply (1A+) ──► ESP32 VIN + GND
```
- **Pros:** Standalone operation
- **Cons:** Requires separate programming connection
- **Use case:** Permanent installation

### Option 3: Battery Power
```
Li-Po Battery (3.7V) ──► Voltage Regulator (3.3V) ──► ESP32 3.3V
```
- **Pros:** Portable, no wires
- **Cons:** Requires charging, shorter runtime
- **Use case:** Mobile monitoring

### Power Consumption Estimates

| Component | Current Draw | Notes |
|-----------|--------------|-------|
| ESP32 (WiFi active) | 160-260mA | Peak during transmission |
| ESP32 (WiFi idle) | 80-120mA | Connected but idle |
| ESP32 (deep sleep) | 10-20µA | Not used in this project |
| pH Sensor | 5-10mA | Per sensor |
| ORP Sensor | 5-10mA | Per sensor |
| TDS Sensor | 5-10mA | Per sensor |
| EC Sensor | 5-10mA | Per sensor |
| Temp Sensor | 1-5mA | Per sensor |
| **Total (max)** | **~350mA** | All sensors + WiFi |

**Recommended Power Supply:** 5V @ 1A minimum (5W)

## 🧪 Testing Individual Connections

### Test 1: Power Supply
```bash
# Check voltage with multimeter
3.3V pin to GND: Should read 3.28-3.32V
5V pin to GND: Should read 4.8-5.2V
```

### Test 2: Sensor Power
```bash
# Measure sensor VCC to GND
Should match supply voltage (3.3V or 5V)
```

### Test 3: Analog Readings
```cpp
// Add to setup() for testing
void setup() {
    Serial.begin(115200);
    pinMode(34, INPUT);
}

void loop() {
    int raw = analogRead(34);
    float voltage = raw * (3.3 / 4095.0);
    Serial.printf("GPIO 34: Raw=%d, Voltage=%.2fV\n", raw, voltage);
    delay(1000);
}
```

### Test 4: UART Communication
```cpp
// Test UART with loopback (connect TX to RX)
void setup() {
    Serial.begin(115200);
    Serial2.begin(9600, SERIAL_8N1, 16, 17);
}

void loop() {
    Serial2.println("Test");
    if (Serial2.available()) {
        String data = Serial2.readString();
        Serial.println("Received: " + data);
    }
    delay(1000);
}
```

## ⚠️ Common Wiring Mistakes

### Mistake 1: Wrong Voltage Level
```
❌ WRONG: 5V sensor output → ESP32 GPIO directly
✅ CORRECT: 5V sensor → Voltage divider → ESP32 GPIO
```

### Mistake 2: ADC2 with WiFi
```
❌ WRONG: Critical sensors on GPIO 25, 26 (ADC2)
✅ CORRECT: Critical sensors on GPIO 32-39 (ADC1)
```

### Mistake 3: Insufficient Power
```
❌ WRONG: 500mA power supply for 6 sensors + WiFi
✅ CORRECT: 1A+ power supply with margin
```

### Mistake 4: No Common Ground
```
❌ WRONG: Sensors and ESP32 on separate power supplies without common GND
✅ CORRECT: All GND pins connected together
```

### Mistake 5: Long Analog Wires
```
❌ WRONG: 2m unshielded wire from sensor to ESP32
✅ CORRECT: Short wires (<30cm) or shielded cable
```

## 🛡️ Protection Circuits

### Overvoltage Protection
```
Sensor Output ──┬── 3.3V Zener Diode to GND
                │
                └── 1kΩ resistor ── ESP32 GPIO
```

### ESD Protection
```
Sensor Output ── 100Ω resistor ── ESP32 GPIO
                                  │
                                  ├── 10nF capacitor to GND
```

### Reverse Polarity Protection
```
Power Supply + ──┤>├── Diode (1N4001) ── ESP32 VIN
Power Supply - ────────────────────────── ESP32 GND
```

## 📦 Recommended Components

### ESP32 Board
- **ESP32-DevKitC** (Official, $5-10)
- **ESP32-WROOM-32** (Generic, $3-7)
- **ESP32-WROVER** (With PSRAM, $8-12)

### Sensors
- **pH Sensor:** Analog pH meter module ($15-30)
- **ORP Sensor:** ORP electrode + module ($20-40)
- **TDS Sensor:** Gravity TDS sensor ($5-15)
- **EC Sensor:** EC probe + module ($10-25)
- **Temperature:** DS18B20 waterproof ($3-8)

### Accessories
- **Breadboard:** For prototyping ($3-5)
- **Jumper Wires:** Male-to-male, male-to-female ($2-5)
- **Resistors:** 10kΩ, 20kΩ for voltage dividers ($1-3)
- **Capacitors:** 10nF, 100nF for filtering ($1-3)
- **Power Supply:** 5V 2A USB adapter ($5-10)
- **Enclosure:** Waterproof box for electronics ($10-20)

### Total Cost Estimate
- **Basic Setup:** $50-100
- **Complete Setup:** $100-200
- **Professional Setup:** $200-400

## 🏗️ Assembly Steps

### Step 1: Prepare Components
1. Gather all components
2. Test ESP32 with basic sketch
3. Test each sensor individually
4. Label all wires

### Step 2: Create Voltage Dividers (if needed)
1. Calculate resistor values
2. Solder resistors to prototype board
3. Test voltage output with multimeter
4. Add heat shrink tubing

### Step 3: Connect Power
1. Connect 5V and GND to ESP32
2. Verify voltages with multimeter
3. Connect sensor power (3.3V or 5V)
4. Verify all sensors powered

### Step 4: Connect Signals
1. Connect one sensor at a time
2. Test each connection
3. Upload test sketch
4. Verify readings in serial monitor

### Step 5: Final Assembly
1. Secure all connections
2. Add strain relief
3. Label all wires
4. Mount in enclosure
5. Add cable glands for sensor wires

### Step 6: Waterproofing
1. Use IP65+ enclosure for electronics
2. Waterproof sensor connections
3. Use cable glands for wire entry
4. Apply silicone sealant where needed
5. Test in dry environment first

## 📸 Visual Reference

### Breadboard Layout Example
```
     ESP32 DevKit
    ┌─────────────┐
    │ 3V3    GND  │
    │  │      │   │
    │  ├──────┼───┼──── Sensor Power Rails
    │  │      │   │
    │ 34      │   │
    │  │      │   │
    │  └──────┼───┼──── pH Sensor Signal
    │         │   │
    │ 35      │   │
    │  │      │   │
    │  └──────┼───┼──── ORP Sensor Signal
    │         │   │
    │ 32      │   │
    │  │      │   │
    │  └──────┼───┼──── TDS Sensor Signal
    │         │   │
    └─────────────┘
```

## 🔍 Troubleshooting Wiring Issues

| Problem | Possible Cause | Solution |
|---------|----------------|----------|
| No sensor reading | No power to sensor | Check VCC and GND connections |
| Reading always 0 | Signal wire disconnected | Check signal wire continuity |
| Reading always max | Short circuit or overvoltage | Check for shorts, add voltage divider |
| Erratic readings | Loose connection or noise | Secure connections, add filtering capacitor |
| ESP32 won't boot | Insufficient power | Use higher current power supply |
| WiFi not working | ADC2 conflict | Move sensors to ADC1 pins |

## 📚 Additional Resources

- [ESP32 Pinout Reference](https://randomnerdtutorials.com/esp32-pinout-reference-gpios/)
- [ESP32 ADC Guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/adc.html)
- [Voltage Divider Calculator](https://ohmslawcalculator.com/voltage-divider-calculator)

---

**Safety First!** Always disconnect power before making wiring changes. Double-check connections before powering on.

