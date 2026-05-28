# 4S2P 100W Smart Power Bank with Custom UI (Open Source)

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![PlatformIO](https://img.shields.io/badge/PlatformIO-Ready-blue.svg)](https://platformio.org/)
[![LVGL](https://img.shields.io/badge/UI-LVGL-orange.svg)](https://lvgl.io/)

## 📝 Overview

This repository contains the **complete hardware design, PCB schematics, and firmware** for a **DIY 100W 4S2P (4 Series / 2 Parallel) Lithium-Ion Smart Power Bank**. Unlike generic power banks, this one features a **custom 2.8-inch capacitive touchscreen interface** displaying per-cell health, real-time power flow, and detailed telemetry.

Built entirely from affordable, off-the-shelf modules so any maker can build and modify it.

---

## ⚡ Features

- **100W USB-C Power Delivery** (PD 3.0 / QC 4.0) bidirectional charging
- **4S2P Battery Configuration** - 8x 21700 cells (14.8V nominal, 10Ah, ~148Wh)
- **Per-Cell Voltage Monitoring** with 16-bit ADS1115 ADC (±0.01V accuracy)
- **Real-time Power Telemetry** - Watts, Amps, Watt-hours, efficiency
- **2.8" Capacitive Touchscreen** with 9-screen LVGL dashboard
- **ESP32-S3** - Wi-Fi/Bluetooth 5, dual-core processing
- **Comprehensive Safety** - 4S 40A BMS + software protections
- **Optional Active Balancing** for long-term cell health
- **3D Printable Enclosure** - Custom case design included
- **Open Source** - Fully documented, modifiable, and community-driven

---

## 🎯 Why Build This?

| Problem | Solution |
|---------|----------|
| Commercial power banks lack transparency | See every cell's voltage, temperature, and health |
| No customization options | Modify firmware, UI, add features via Wi-Fi |
| Expensive 100W power banks | Build for ~60-70% of retail cost |
| Poor cell balancing | Monitor and actively balance each cell |
| Black-box electronics | Full schematic, BOM, and code transparency |

---

## 📦 Table of Contents

1. [Electrical Architecture](#-electrical-architecture--module-breakdown)
2. [Bill of Materials (BOM)](#-bill-of-materials)
3. [Hardware Assembly](#-hardware-assembly)
4. [Firmware Installation](#-firmware-installation)
5. [UI Screenshots & Navigation](#-ui-screenshots--navigation)
6. [Calibration Guide](#-calibration-guide)
7. [Troubleshooting](#-troubleshooting)
8. [Safety Information](#-safety-information)
9. [Contributing](#-contributing)
10. [License](#-license)

---

## ⚡ Electrical Architecture & Module Breakdown

### 🔋 1. Battery Pack – 4S2P Configuration

| Parameter | Value |
|-----------|-------|
| **Cells** | 8x 21700 Li-ion (Samsung 50E or equivalent) |
| **Configuration** | 4S2P (4 Series, 2 Parallel) |
| **Nominal Voltage** | 14.8V |
| **Max Voltage** | 16.8V (4.2V × 4) |
| **Capacity** | 10,000mAh (5000mAh × 2P) |
| **Energy** | ~148Wh |
| **Max Continuous Current** | 40A (with BMS) |

**Why 4S2P?**
- 4S provides voltage required for 100W USB-PD (20V/5A output)
- 2P doubles capacity for extended runtime
- Balanced between size, weight, and performance

### 🔌 2. Power Delivery – IP2368 100W Bidirectional PD Module

| Feature | Specification |
|---------|---------------|
| **Input** | USB-C PD 3.0, up to 100W (20V/5A) |
| **Output** | USB-C PD 3.0, up to 100W (5V-20V) |
| **Battery Range** | 2-5S Li-ion support |
| **Efficiency** | Up to 96% |
| **Communication** | I2C telemetry interface |
| **Protocols** | PD 3.0, QC 4.0, AFC, FCP |

**Key Benefits:**
- Single-chip solution for charge/discharge
- Built-in buck-boost converter
- I2C registers for real-time telemetry
- Automatic voltage negotiation

### 🛡️ 3. Safety Protection – 4S 40A BMS Board

| Protection | Threshold |
|------------|-----------|
| **Over-charge** | 4.25V ±0.05V per cell |
| **Over-discharge** | 2.5V ±0.1V per cell |
| **Over-current** | 40A continuous, 60A peak |
| **Short Circuit** | Instant cutoff |
| **Temperature** | 70°C ±5°C (if equipped with NTC) |

**⚠️ Critical:** The BMS is mandatory hardware protection. Never bypass it!

### 📊 4. Cell Voltage Monitoring – ADS1115 + Resistor Divider

| Component | Purpose |
|-----------|---------|
| **ADS1115** | 16-bit ΔΣ ADC, 4 differential channels |
| **Resistors** | Precision 1% metal film (see BOM) |
| **Resolution** | ~44µV per step at ±6.144V range |
| **Accuracy** | ±0.01V after calibration |

**Voltage Divider Network:**
```
Cell 4 (B4+) ──[680kΩ]──┬──[100kΩ]── GND
                        ├── To ADS1115 A0
Cell 3 (B3+) ──[470kΩ]──┬──[100kΩ]── GND
                        ├── To ADS1115 A1
Cell 2 (B2+) ──[330kΩ]──┬──[100kΩ]── GND
                        ├── To ADS1115 A2
Cell 1 (B1+) ──[220kΩ]──┬──[100kΩ]── GND
                        ├── To ADS1115 A3
```

**Why not ESP32 internal ADC?**
- Internal ADC: 12-bit, noisy, non-linear
- ADS1115: 16-bit, precise, differential measurement
- Essential for detecting 0.01V cell differences

### ⚡ 5. Energy & Power Flow Monitoring

**Option A: IP2368 Internal Telemetry (Preferred)**
- Read I2C registers directly from IP2368
- No additional components needed
- Tracks: Input Watts, Output Watts, Battery Current, Wh

**Option B: INA226 External Sensor**
- Install on B- line for independent measurement
- 0.001Ω shunt resistor
- Higher precision for battery-specific data

### 🖥️ 6. Processing & UI – ESP32-S3 + 2.8" Touch Display

| Component | Specification |
|-----------|---------------|
| **MCU** | ESP32-S3-WROOM-1 (8MB PSRAM optional) |
| **Display** | 2.8" IPS, 240×320 pixels |
| **Interface** | SPI (4-wire) + separate touch I2C |
| **Touch** | Capacitive (GT911 or FT6236 controller) |
| **Graphics** | LVGL v8.3+ library |

**Pin Allocation (Example):**
```cpp
// Display SPI
#define TFT_MOSI    11
#define TFT_SCLK    12
#define TFT_CS      10
#define TFT_DC      9
#define TFT_RST     8
#define TFT_BL      7

// Touch I2C (shared with sensors)
#define TOUCH_SDA   18
#define TOUCH_SCL   19

// Sensors I2C (same bus, different addresses)
#define SENSOR_SDA  18
#define SENSOR_SCL  19

// Additional GPIOs
#define BMS_ALERT   5
#define LED_STATUS  6
```

### 🔌 7. ESP32 Power Supply – 5V Buck Converter

| Specification | Value |
|---------------|-------|
| **Input** | 8V-18V (from battery pack) |
| **Output** | 5V ±2%, 3A capable |
| **Module** | MP1584, XL1509, or similar |
| **Purpose** | Stable ESP32 power in all modes |

---

## 🛒 Bill of Materials (BOM)

Complete shopping list with estimated costs (USD):

### Core Components

| # | Item | Specification | Qty | Unit Price | Total | Links |
|---|------|---------------|-----|------------|-------|-------|
| 1 | **21700 Li-ion Cells** | Samsung 50E / CJ 5000mAh | 8 | $3.50 | $28.00 | [AliExpress](https://aliexpress.com) / [LG](https://lgchem.com) |
| 2 | **IP2368 Module** | 100W Bidirectional PD | 1 | $15.00 | $15.00 | [AliExpress](link) / [Tindie](link) |
| 3 | **4S BMS** | 40A with balance leads | 1 | $8.00 | $8.00 | [AliExpress](link) |
| 4 | **ESP32-S3 DevKit** | WROOM-1, 8MB Flash | 1 | $9.00 | $9.00 | [Mouser](link) / [DigiKey](link) |
| 5 | **2.8" Touch Display** | ILI9341 + GT911, SPI | 1 | $12.00 | $12.00 | [AliExpress](link) |
| 6 | **ADS1115 Module** | 16-bit ADC breakout | 1 | $3.50 | $3.50 | [Adafruit](link) / [AliExpress](link) |
| 7 | **5V Buck Converter** | MP1584 3A adjustable | 1 | $2.00 | $2.00 | [AliExpress](link) |
| 8 | **USB-C Connector** | Panel mount, 100W rated | 2 | $1.50 | $3.00 | [Mouser](link) |

### Passive Components

| # | Item | Value | Tolerance | Qty | Unit Price | Total |
|---|------|-------|-----------|-----|------------|-------|
| 9 | **Resistor** | 680kΩ | 1% | 1 | $0.05 | $0.05 |
| 10 | **Resistor** | 470kΩ | 1% | 1 | $0.05 | $0.05 |
| 11 | **Resistor** | 330kΩ | 1% | 1 | $0.05 | $0.05 |
| 12 | **Resistor** | 220kΩ | 1% | 1 | $0.05 | $0.05 |
| 13 | **Resistor** | 100kΩ | 1% | 4 | $0.05 | $0.20 |
| 14 | **Resistor** | 10kΩ | 1% | 4 | $0.05 | $0.20 |
| 15 | **Capacitor** | 100nF (0.1µF) | X7R | 4 | $0.05 | $0.20 |
| 16 | **Capacitor** | 10µF | 16V | 2 | $0.10 | $0.20 |

### Mechanical & Misc

| # | Item | Specification | Qty | Unit Price | Total |
|---|------|---------------|-----|------------|-------|
| 17 | **Nickel Strips** | 0.15mm pure nickel | 1m | $5.00 | $5.00 |
| 18 | **Battery Holder** | 4S plastic frame | 2 | $2.00 | $4.00 |
| 19 | **PCB Prototype** | Sensor board (optional) | 2 | $5.00 | $10.00 |
| 20 | **Wires** | 18AWG silicone, various colors | 5m | $8.00 | $8.00 |
| 21 | **Connectors** | JST-XH 5pin (balance) | 2 | $0.50 | $1.00 |
| 22 | **Heat Shrink** | Assorted sizes | 1kit | $5.00 | $5.00 |
| 23 | **Screws/Standoffs** | M3 assorted kit | 1kit | $6.00 | $6.00 |
| 24 | **3D Printed Case** | PLA/PETG filament | ~50g | $3.00 | $3.00 |

### **Total Estimated Cost: ~$125-135 USD**

*Prices vary by region and supplier. Bulk ordering reduces cost significantly.*

📄 **Detailed BOM with affiliate links:** [`/hardware/BOM/BOM_detailed.csv`](hardware/BOM/BOM_detailed.csv)

---

## 🔧 Hardware Assembly

### Step 1: Battery Pack Construction

1. **Cell Matching** - Measure and match cells within 0.02V before assembly
2. **Arrange Cells** - 4S2P configuration (2 parallel groups of 4 series)
3. **Spot Welding** - Use nickel strips, weld each connection twice
4. **Balance Leads** - Solder JST-XH 5pin to B-, B1, B2, B3, B4+
5. **Main Leads** - Solder 18AWG wires to B- and B4+
6. **Insulation** - Apply fish paper between rows, heat shrink entire pack

### Step 2: Voltage Divider Board

1. **Solder Resistors** - Mount top resistors (680k, 470k, 330k, 220k)
2. **Common Ground** - Solder four 100kΩ resistors to common GND
3. **Filter Caps** - Add 100nF caps across each divider output
4. **Series Protection** - Add 10kΩ in series to each ADS1115 input
5. **Test** - Verify divider ratios with multimeter before connecting battery

### Step 3: Module Interconnection

```
Battery Pack (4S2P)
    │
    ├── B-, B1, B2, B3, B4+ ──→ 4S BMS (balance port)
    ├── P- ──→ IP2368 BAT-
    ├── P+ ──→ IP2368 BAT+
    │
    └── B+, B- ──→ 5V Buck Converter ──→ ESP32 5V/GND

IP2368 Module
    ├── USB-C Port 1 (Input/Output)
    ├── USB-C Port 2 (Output only, if available)
    ├── SDA/SCL ──→ ESP32 GPIO 18/19 (I2C)
    └── INT (optional) ──→ ESP32 GPIO

ADS1115 Module
    ├── A0 ──→ Cell 4 voltage divider tap
    ├── A1 ──→ Cell 3 voltage divider tap
    ├── A2 ──→ Cell 2 voltage divider tap
    ├── A3 ──→ Cell 1 voltage divider tap
    ├── SDA/SCL ──→ ESP32 GPIO 18/19 (shared I2C)
    └── VCC/GND ──→ 3.3V/GND from ESP32

2.8" Display
    ├── MOSI, SCLK, CS, DC, RST, BL ──→ ESP32 SPI pins
    ├── SDA/SCL (touch) ──→ ESP32 GPIO 18/19 (shared I2C)
    └── VCC/GND ──→ 3.3V/GND
```

### Step 4: Final Assembly

1. **Mount Components** - Secure all modules in 3D printed case
2. **Wire Management** - Route wires neatly, avoid sharp edges
3. **Display Window** - Ensure screen is flush with case opening
4. **USB Ports** - Align USB-C connectors with case cutouts
5. **Ventilation** - Add small vents near IP2368 for heat dissipation

📸 **Detailed wiring photos:** [`/docs/wiring_guide.md`](docs/wiring_guide.md)

---

## 💻 Firmware Installation

### Prerequisites

- **PlatformIO IDE** (VS Code extension) or Arduino IDE 2.x
- **ESP32 Board Support** installed
- **Git** for cloning repository
- **USB-C Cable** for programming

### Quick Start

```bash
# Clone repository
git clone https://github.com/YOUR_USERNAME/4S2P-100W-PowerBank.git
cd 4S2P-100W-PowerBank/firmware

# Open in PlatformIO
code .  # Opens VS Code

# Install dependencies (automatic on first build)
pio run

# Upload to ESP32
pio run --target upload

# Monitor serial output
pio device monitor
```

### Configuration

Edit [`firmware/include/config.h`](firmware/include/config.h) for your setup:

```cpp
#define CELL_COUNT          4
#define ADC_GAIN            GAIN_TWOTHIRDS    // ADS1115 gain setting
#define VOLTAGE_DIVIDER_R1  {680000, 470000, 330000, 220000}
#define VOLTAGE_DIVIDER_R2  100000
#define CALIBRATION_OFFSET  {0.00, 0.00, 0.00, 0.00}  // Fine-tune per cell
```

### Build Options

| Command | Description |
|---------|-------------|
| `pio run` | Build firmware |
| `pio run --target upload` | Build and upload |
| `pio run --target monitor` | Serial monitor |
| `pio run -e ota` | Build for OTA update |
| `pio test` | Run unit tests |

📖 **Full firmware documentation:** [`/firmware/README.md`](firmware/README.md)

---

## 🖥️ UI Screenshots & Navigation

### Screen Layout Overview

```
┌─────────────────────────────────┐
│  [Status Bar]  🔋  📶  🌡️      │
├─────────────────────────────────┤
│                                 │
│         Main Dashboard          │
│    (Swipe left/right to nav)    │
│                                 │
├─────────────────────────────────┤
│  [Quick Stats]  In | Out | %   │
└─────────────────────────────────┘
```

### 9 Screen Menu Structure

1. **Dashboard** - Total voltage, current SOC%, input/output watts
2. **Cell Details** - Individual cell voltages, delta, health bars
3. **Power Flow** - Real-time Sankey diagram of energy flow
4. **Statistics** - Today's energy, cycle count, efficiency
5. **Settings** - Brightness, timeout, units (V/A/W/°C)
6. **Wi-Fi Portal** - Web interface for remote monitoring
7. **Calibration** - Voltage/current offset adjustment
8. **System Info** - Firmware version, uptime, temperatures
9. **Safety Log** - Recent events, warnings, BMS status

### Touch Gestures

| Gesture | Action |
|---------|--------|
| Tap | Select button / toggle |
| Swipe Left/Right | Navigate between screens |
| Swipe Up/Down | Scroll lists |
| Long Press | Enter edit mode |
| Two-finger pinch | Zoom graphs (future) |

🎨 **UI theme customization:** [`/ui/themes/`](ui/themes/)

---

## 🔬 Calibration Guide

### Voltage Calibration

1. **Measure with Multimeter** - Record actual cell voltages
2. **Compare to Display** - Note displayed values
3. **Calculate Offset** - `offset = actual - displayed`
4. **Update config.h** - Add offsets to `CALIBRATION_OFFSET[]`
5. **Re-flash & Verify** - Confirm accuracy within ±0.01V

### Current Calibration

1. **Connect Load** - Use electronic load or known device
2. **Measure Actual Current** - Multimeter in series
3. **Adjust Multiplier** - Tune `CURRENT_MULTIPLIER` in config
4. **Verify at Multiple Points** - Test at 1A, 5A, 10A

### Capacity Calibration

1. **Full Charge** - Charge to 100%
2. **Discharge Test** - Use constant load until cutoff
3. **Measure Ah** - Compare to displayed capacity
4. **Adjust Factor** - Update `CAPACITY_FACTOR`

📊 **Calibration spreadsheet:** [`/docs/calibration.xlsx`](docs/calibration.xlsx)

---

## 🐛 Troubleshooting

### Common Issues

| Problem | Possible Cause | Solution |
|---------|----------------|----------|
| **Display blank** | No power to ESP32 | Check 5V buck output, verify connections |
| **Inaccurate voltage** | Wrong resistor values | Verify 1% tolerance, re-calibrate |
| **I2C errors** | Address conflict | Check pull-up resistors, scan I2C bus |
| **Touch unresponsive** | Wrong touch driver | Identify IC (GT911/FT6236), update driver |
| **IP2368 not detected** | Wrong I2C address | Try 0x58, 0x59, check wiring |
| **Rapid SOC drop** | Capacity mismatch | Re-calibrate capacity, check cell health |
| **Overheating** | Poor ventilation | Add heatsink, improve airflow |

### Debug Mode

Enable verbose logging in `config.h`:
```cpp
#define DEBUG_SERIAL      1
#define LOG_LEVEL         LOG_LEVEL_DEBUG
```

View logs:
```bash
pio device monitor --baud 115200
```

📝 **Full troubleshooting guide:** [`/docs/troubleshooting.md`](docs/troubleshooting.md)

---

## ⚠️ Safety Information

### ⚠️ DANGER: Lithium-Ion Battery Hazards

This project involves **high-energy lithium-ion batteries** capable of delivering 100W+ of power. Improper handling can result in:
- **Fire** - Thermal runaway can cause intense fires
- **Explosion** - Short circuits can cause violent failure
- **Toxic fumes** - Burning lithium releases hazardous gases
- **Severe burns** - High current can cause arc flashes

### Mandatory Safety Precautions

✅ **DO:**
- Work in a fire-safe area (concrete floor, no flammables)
- Keep a Class D fire extinguisher nearby
- Wear safety glasses and gloves
- Use proper spot welder (not soldering iron on cells)
- Install BMS correctly before connecting battery
- Never leave charging unattended
- Store in fireproof bag/container when not in use
- Inspect cells for damage before use

❌ **DON'T:**
- Never short circuit battery terminals
- Never bypass or disable the BMS
- Don't mix cells of different ages/capacities
- Don't charge damaged or swollen cells
- Don't expose to water or extreme temperatures
- Don't disassemble lithium cells
- Don't charge above 4.2V per cell
- Don't discharge below 2.5V per cell

### Emergency Procedures

**If battery catches fire:**
1. Evacuate immediately
2. Call emergency services
3. Use Class D extinguisher ONLY (not water!)
4. If small, smother with sand or dry salt
5. Do NOT attempt to move burning battery

**If battery is damaged:**
1. Disconnect from all circuits
2. Place in fireproof container
3. Move outdoors away from structures
4. Monitor for swelling/heat for 24 hours
5. Dispose at proper recycling facility

### Legal Disclaimer

This project is for **educational and hobbyist purposes only**. By building this power bank, you acknowledge:
- You have knowledge of lithium battery safety
- You assume all risks associated with high-power battery systems
- The authors are not liable for any damages, injuries, or losses
- You comply with local regulations regarding battery storage/transport

---

## 🤝 Contributing

We welcome contributions! Here's how to help:

### Ways to Contribute

- 🔧 **Code** - Improve firmware, add features, fix bugs
- 📐 **Hardware** - Design PCBs, optimize enclosure
- 📖 **Documentation** - Translate guides, add tutorials
- 🧪 **Testing** - Report issues, verify fixes
- 💡 **Ideas** - Suggest new features, improvements

### Contribution Process

1. **Fork** the repository
2. **Create branch** - `git checkout -b feature/amazing-feature`
3. **Make changes** - Follow coding standards
4. **Test thoroughly** - Ensure no regressions
5. **Commit** - `git commit -m 'Add amazing feature'`
6. **Push** - `git push origin feature/amazing-feature`
7. **Pull Request** - Open PR on GitHub

### Coding Standards

- Follow [Arduino Style Guide](https://arduino.github.io/arduino-cli/latest/developer-guidelines/style-guide/)
- Use meaningful variable names
- Comment complex logic
- Keep functions under 50 lines
- Write unit tests for new features

### Code of Conduct

Be respectful, inclusive, and constructive. We're building a community of makers!

---

## 📄 License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

**What this means:**
- ✅ Free to use for personal and commercial projects
- ✅ Free to modify and distribute
- ✅ Must include original copyright notice
- ❌ No warranty provided (use at your own risk)

---

## 🙏 Acknowledgments

- **LVGL** - Beautiful graphics library
- **PlatformIO** - Excellent development environment
- **ESP32 Community** - Endless inspiration and support
- **All Contributors** - Making open-source hardware accessible

---

## 📬 Contact & Support

- **Issues:** [GitHub Issues](https://github.com/YOUR_USERNAME/4S2P-100W-PowerBank/issues)
- **Discussions:** [GitHub Discussions](https://github.com/YOUR_USERNAME/4S2P-100W-PowerBank/discussions)
- **Discord:** [Join our server](https://discord.gg/yourinvite)
- **Email:** your.email@example.com

---

**⭐ If you find this project useful, please give it a star!**

**🔗 Share your build:** Tag us on social media with #4S2PPowerBank

---

*Last Updated: May 2025*
*Version: 1.0.0*
