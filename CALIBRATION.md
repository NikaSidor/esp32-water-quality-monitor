# Sensor Calibration Guide

Proper calibration is essential for accurate water quality measurements. This guide provides step-by-step instructions for calibrating each sensor.

## 📋 Required Materials

### General Equipment
- Distilled water (for rinsing)
- Soft tissue paper
- Small beakers or containers
- Thermometer

### Calibration Solutions

#### pH Sensor
- pH 4.01 buffer solution
- pH 7.00 buffer solution
- pH 10.01 buffer solution

#### ORP Sensor
- ORP standard solution (typically +200 mV or +400 mV)
- Zobell's solution (optional)

#### TDS/EC Sensor
- 1413 μS/cm calibration solution (standard)
- 12.88 mS/cm calibration solution (optional, for high range)

#### Temperature Sensor
- Ice water bath (0°C)
- Thermometer (calibrated)

## 🔬 Calibration Procedures

### 1. pH Sensor Calibration

#### Three-Point Calibration (Recommended)

**Step 1: Prepare**
```
1. Rinse pH probe with distilled water
2. Gently dry with tissue paper (don't rub)
3. Prepare pH 7.00 buffer solution at room temperature
```

**Step 2: Calibrate pH 7.00 (Zero Point)**
```
1. Place probe in pH 7.00 buffer
2. Wait 30-60 seconds for stable reading
3. Note the raw voltage reading from serial monitor
4. Calculate offset:
   
   PH_CALIBRATION_OFFSET = 7.00 - measured_pH
   
   Example: If reading shows 7.35, offset = 7.00 - 7.35 = -0.35
```

**Step 3: Calibrate pH 4.01 or 10.01 (Slope)**
```
1. Rinse probe with distilled water
2. Place probe in pH 4.01 buffer
3. Wait 30-60 seconds for stable reading
4. Calculate slope:
   
   PH_CALIBRATION_SLOPE = (4.01 - 7.00) / (measured_pH_4 - 7.00)
   
   Example: If pH 4.01 reads as 4.50:
   slope = (4.01 - 7.00) / (4.50 - 7.00) = -2.99 / -2.50 = 1.196
```

**Step 4: Update Code**
```cpp
#define PH_CALIBRATION_OFFSET -0.35  // Your calculated offset
#define PH_CALIBRATION_SLOPE 1.196   // Your calculated slope
```

**Step 5: Verify**
```
1. Test with pH 7.00 buffer (should read ~7.00)
2. Test with pH 4.01 buffer (should read ~4.01)
3. Test with pH 10.01 buffer (should read ~10.01)
4. If readings are off, repeat calibration
```

#### Two-Point Calibration (Simplified)

If you only have two buffer solutions:
```cpp
// Use pH 7.00 and pH 4.01 (or pH 10.01)
// Calculate slope as above, offset should be minimal

#define PH_CALIBRATION_OFFSET 0.0
#define PH_CALIBRATION_SLOPE 1.0  // Adjust based on second point
```

#### Single-Point Calibration (Basic)

For basic applications:
```cpp
// Only use pH 7.00 buffer
// Adjust offset only, keep slope at 1.0

#define PH_CALIBRATION_OFFSET -0.35  // Your calculated offset
#define PH_CALIBRATION_SLOPE 1.0     // No slope adjustment
```

### 2. ORP Sensor Calibration

#### Standard Solution Method

**Step 1: Prepare**
```
1. Rinse ORP probe with distilled water
2. Dry gently with tissue paper
3. Prepare ORP standard solution (usually +200 mV or +400 mV)
4. Ensure solution is at specified temperature (usually 25°C)
```

**Step 2: Measure**
```
1. Place probe in ORP standard solution
2. Wait 2-3 minutes for stable reading
3. Note the reading from serial monitor
```

**Step 3: Calculate Offset**
```
ORP_CALIBRATION_OFFSET = standard_value - measured_value

Example: If standard is +200 mV and reading is +180 mV:
offset = 200 - 180 = +20 mV
```

**Step 4: Update Code**
```cpp
#define ORP_CALIBRATION_OFFSET 20.0  // Your calculated offset in mV
```

**Step 5: Verify**
```
1. Re-measure with standard solution
2. Reading should match standard value (±5 mV)
3. If not, repeat calibration
```

#### Zobell's Solution Method (Advanced)

For precise ORP calibration, use Zobell's solution:
```
Zobell's Solution at 25°C = +428 mV (vs. Ag/AgCl reference)

Follow same steps as above with this reference value.
```

### 3. TDS Sensor Calibration

#### Single-Point Calibration

**Step 1: Prepare**
```
1. Rinse TDS probe with distilled water
2. Dry gently
3. Prepare 1413 μS/cm standard solution at 25°C
```

**Step 2: Measure**
```
1. Place probe in calibration solution
2. Wait 30-60 seconds
3. Note the reading from serial monitor
```

**Step 3: Calculate Factor**
```
TDS_CALIBRATION_FACTOR = (standard_TDS / measured_TDS) * current_factor

Standard TDS from 1413 μS/cm solution:
TDS (ppm) = EC (μS/cm) * 0.5 = 1413 * 0.5 = 706.5 ppm

Example: If reading shows 800 ppm:
factor = (706.5 / 800) * 0.5 = 0.4416

Note: Current factor in code is 0.5 by default
```

**Step 4: Update Code**
```cpp
#define TDS_CALIBRATION_FACTOR 0.4416  // Your calculated factor
```

**Step 5: Verify**
```
1. Re-measure with calibration solution
2. Reading should be ~706.5 ppm
3. Also test with distilled water (should be <10 ppm)
```

#### Temperature Compensation

TDS readings are temperature-dependent. The code includes compensation:
```cpp
// Automatic temperature compensation in code
float compensationCoefficient = 1.0 + 0.02 * (temperature - 25.0);
tds = tds / compensationCoefficient;

// This adjusts reading to 25°C reference temperature
```

### 4. EC Sensor Calibration

EC calibration is similar to TDS:

**Step 1: Use Standard Solution**
```
Common EC standards:
- 1413 μS/cm (low range)
- 12.88 mS/cm (high range)
```

**Step 2: Calculate Factor**
```
EC_CALIBRATION_FACTOR = (standard_EC / measured_EC) * current_factor

Example with 1413 μS/cm standard:
If reading shows 1500 μS/cm:
factor = (1413 / 1500) * 1.0 = 0.942
```

**Step 3: Update Code**
```cpp
#define EC_CALIBRATION_FACTOR 0.942  // Your calculated factor
```

### 5. Temperature Sensor Calibration

#### Ice Water Method

**Step 1: Create Ice Bath**
```
1. Fill container with crushed ice
2. Add water (50/50 ice to water ratio)
3. Stir well
4. Wait 2 minutes for stabilization
5. Temperature should be 0°C (±0.5°C)
```

**Step 2: Measure**
```
1. Place temperature probe in ice bath
2. Stir gently
3. Wait 1 minute
4. Note reading from serial monitor
```

**Step 3: Calculate Offset**
```
TEMP_OFFSET = 0.0 - measured_temperature

Example: If reading shows 1.8°C:
offset = 0.0 - 1.8 = -1.8°C
```

**Step 4: Update Code**
```cpp
// In readTemperatureSensor() function, add:
float temperature = voltage * 100.0 - 1.8;  // Subtract offset
```

#### Room Temperature Method (Alternative)

```
1. Use calibrated thermometer as reference
2. Measure room temperature with both sensors
3. Calculate offset as difference
4. This is less accurate than ice bath method
```

### 6. Salinity Sensor Calibration

Salinity is typically calculated from EC or TDS, not directly measured:

```cpp
// Salinity (ppt) ≈ EC (μS/cm) / 2000
// Or: Salinity (ppt) ≈ TDS (ppm) / 1000

// Standard seawater at 35 ppt has EC of ~53,000 μS/cm
```

For precise salinity:
```
1. Use standard seawater (35 ppt) or artificial seawater
2. Measure EC
3. Adjust conversion factor in code
```

## 🔄 Calibration Schedule

### Frequency Recommendations

| Sensor | Calibration Frequency | Notes |
|--------|----------------------|-------|
| pH | Weekly (heavy use)<br>Monthly (moderate use) | More frequent if readings drift |
| ORP | Monthly | Very stable, infrequent calibration needed |
| TDS/EC | Monthly | Stable in consistent conditions |
| Temperature | Annually | Very stable |

### Signs Recalibration is Needed

```
pH Sensor:
- Slow response time (>60 seconds)
- Readings don't stabilize
- Consistent offset from known values
- Probe looks dirty or contaminated

ORP Sensor:
- Erratic readings
- Doesn't respond to changes
- Consistent offset from standards

TDS/EC Sensor:
- Reads non-zero in distilled water (>10 ppm)
- Inconsistent with known samples
- Sudden change in readings

Temperature:
- Consistent offset from reference thermometer
- Doesn't read 0°C in ice bath
```

## 🧪 Maintenance Tips

### pH Probe Care
```
1. Store in pH 4.0 buffer or storage solution
2. NEVER store dry or in distilled water
3. Keep reference junction wet
4. Replace probe every 1-2 years
5. Clean with mild soap if needed
```

### ORP Probe Care
```
1. Store in clean water or calibration solution
2. Keep platinum surface clean
3. Replace probe if response becomes slow
4. Check reference junction regularly
```

### TDS/EC Probe Care
```
1. Rinse with distilled water after use
2. Store dry or in calibration solution
3. Clean electrodes with soft brush if needed
4. Check for mineral buildup
```

### Temperature Probe Care
```
1. Store dry
2. Protect sensor from physical damage
3. Keep contacts clean
4. Check waterproofing regularly
```

## 📊 Calibration Data Logging

Keep a calibration log for tracking:

```
Date: 2026-01-01
Sensor: pH
Calibration Type: Three-point
Solutions Used: pH 4.01, 7.00, 10.01
Temperature: 25°C

Results:
pH 7.00: Measured 7.35, Offset: -0.35
pH 4.01: Measured 4.50, Slope: 1.196
pH 10.01: Measured 10.25, Verified

Calibration Constants:
PH_CALIBRATION_OFFSET = -0.35
PH_CALIBRATION_SLOPE = 1.196

Notes: Probe cleaned before calibration. All readings stable within 30 seconds.
```

## 🔧 Advanced Calibration

### Multi-Point pH Calibration

For maximum accuracy, use all three buffer solutions:

```cpp
// Implement custom calibration curve
float calibratePH(float rawPH) {
    // Using measured points:
    // pH 4.01 reads as 4.50
    // pH 7.00 reads as 7.35
    // pH 10.01 reads as 10.25
    
    // Create linear interpolation or polynomial fit
    if (rawPH < 7.0) {
        // Acidic range (pH 4-7)
        return map(rawPH, 4.50, 7.35, 4.01, 7.00);
    } else {
        // Basic range (pH 7-10)
        return map(rawPH, 7.35, 10.25, 7.00, 10.01);
    }
}
```

### Temperature Compensation for pH

```cpp
// Nernst equation: pH changes ~0.003 per °C per pH unit from 7
float compensatedPH = measured_pH + (0.003 * (pH - 7.0) * (25.0 - temperature));
```

## ❓ Troubleshooting

### pH Sensor Issues

```
Problem: pH reading stuck at 7.0 or doesn't change
Solution:
1. Check probe is in solution, not dry
2. Verify electrical connections
3. Clean reference junction
4. Replace probe if old

Problem: Readings drift continuously
Solution:
1. Allow more stabilization time
2. Check probe storage (should be in buffer)
3. Clean probe with mild acid (HCl)
4. Recalibrate with fresh buffers

Problem: Slow response (>60 seconds)
Solution:
1. Clean probe tip
2. Soak in cleaning solution
3. Check reference junction flow
4. Replace probe if necessary
```

### ORP Sensor Issues

```
Problem: Erratic or jumping readings
Solution:
1. Clean platinum electrode
2. Check reference junction
3. Shield from electrical interference
4. Use longer averaging time

Problem: Reading always near zero
Solution:
1. Check probe connection
2. Verify reference electrode function
3. Test with standard solution
4. Replace probe if defective
```

### TDS/EC Sensor Issues

```
Problem: High reading in distilled water
Solution:
1. Clean electrodes thoroughly
2. Check for contamination
3. Recalibrate with standard solution
4. Verify distilled water is actually pure

Problem: No response to TDS changes
Solution:
1. Check electrode spacing
2. Clean electrodes
3. Verify electrical connections
4. Test with known sample
```

## 📚 Reference Values

### Standard Buffer Solutions

| pH Buffer | Value at 20°C | Value at 25°C | Value at 30°C |
|-----------|---------------|---------------|---------------|
| Potassium tetroxalate | 1.68 | 1.68 | 1.68 |
| Potassium hydrogen phthalate | 4.00 | 4.01 | 4.02 |
| Phosphate buffer | 6.88 | 6.86 | 6.85 |
| Phosphate buffer | 7.43 | 7.41 | 7.40 |
| Borax buffer | 9.23 | 9.18 | 9.14 |
| Carbonate buffer | 10.06 | 10.01 | 9.97 |

### Typical Water Quality Ranges

| Parameter | Drinking Water | Pool Water | Aquarium (Freshwater) |
|-----------|----------------|------------|----------------------|
| pH | 6.5-8.5 | 7.2-7.8 | 6.5-7.5 |
| ORP (mV) | +200 to +400 | +650 to +750 | +200 to +400 |
| TDS (ppm) | 50-500 | 1000-2000 | <200 |
| EC (μS/cm) | 100-1000 | 2000-4000 | <400 |
| Temperature (°C) | 10-20 | 25-28 | 22-26 |

---

**Note**: Always use fresh calibration solutions and follow manufacturer guidelines for your specific sensors. Calibration accuracy directly affects measurement quality.

