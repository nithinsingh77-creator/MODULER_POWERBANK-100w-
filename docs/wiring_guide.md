# Wiring Guide - 4S2P 100W Smart Power Bank

## Overview

This guide provides step-by-step wiring instructions for connecting all modules in the power bank.

## Tools Required

- Soldering iron (for wires, NOT for battery cells!)
- Spot welder (for battery connections)
- Multimeter
- Wire strippers
- Heat gun or lighter (for heat shrink)
- Helping hands or vise

## Wiring Diagram

```
┌─────────────────────────────────────────────────────────────────────┐
│                        4S2P BATTERY PACK                            │
│                                                                     │
│  [Cell1+]══[Cell2+]══[Cell3+]══[Cell4+]  ← Series connection       │
│     ║          ║          ║          ║                              │
│  [Cell1+]══[Cell2+]══[Cell3+]══[Cell4+]  ← Parallel connection     │
│     │          │          │          │                              │
│     B1         B2         B3         B4+                            │
│      └──────────┴──────────┴──────────┘                              │
│                  │                                                   │
│                 B-                                                   │
└──────────────────┼───────────────────────────────────────────────────┘
                   │
         ┌─────────▼─────────┐
         │    4S 40A BMS     │
         │  Balance Port     │
         └─────────┬─────────┘
                   │
         P- ───────┘
         │
         ▼
┌─────────────────┐     P+      ┌─────────────────┐
│   IP2368 Module │◄────────────►│  USB-C Port 1   │
│   (Power PD)    │             │  (In/Out 100W)  │
└────────┬────────┘             └─────────────────┘
         │
         │ SDA/SCL (I2C)
         ├──────────────────────┐
         │                      │
         ▼                      ▼
┌─────────────────┐     ┌─────────────────┐
│    ADS1115      │     │  ESP32-S3       │
│    (ADC)        │     │  (Main MCU)     │
└────────┬────────┘     └────────┬────────┘
         │                       │
         │ A0-A3                 │ SPI to Display
         ▼                       ▼
┌─────────────────┐     ┌─────────────────┐
│Voltage Dividers │     │  2.8" Display   │
│(4x resistor nets)│    │  (Touch IPS)    │
└─────────────────┘     └─────────────────┘
```

## Step 1: Battery Pack Assembly

### Cell Arrangement (4S2P)

```
Row 1:  [Cell A] === [Cell B] === [Cell C] === [Cell D]
              ||          ||          ||          ||
Row 2:  [Cell E] === [Cell F] === [Cell G] === [Cell H]
              |           |           |           |
             B1          B2          B3          B4+
              \___________|___________|___________/
                          |
                         B-
```

### Connections

| Connection | From | To | Wire Gauge | Notes |
|------------|------|-----|------------|-------|
| Main Negative | B- (pack) | BMS P- | 18AWG | Thick wire for high current |
| Balance B- | B- tap | BMS balance pin 1 | 22AWG | From JST-XH connector |
| Balance B1 | Between Cell 1&2 | BMS balance pin 2 | 22AWG | ~3.7V |
| Balance B2 | Between Cell 2&3 | BMS balance pin 3 | 22AWG | ~7.4V |
| Balance B3 | Between Cell 3&4 | BMS balance pin 4 | 22AWG | ~11.1V |
| Balance B4+ | Cell 4+ | BMS balance pin 5 | 22AWG | ~14.8V |
| BMS P+ | BMS P+ output | IP2368 BAT+ | 18AWG | Main positive |
| BMS P- | BMS P- output | IP2368 BAT- | 18AWG | Main negative |

⚠️ **WARNING**: Verify cell voltages are matched within 0.02V before assembly!

## Step 2: Voltage Divider Board

### Resistor Network Schematic

```
Cell 4 (14.8V max)          Cell 3 (11.1V max)
     │                           │
   [680kΩ]                     [470kΩ]
     │                           │
     ├───► To ADS1115 A0         ├───► To ADS1115 A1
     │                           │
   [100kΩ]                     [100kΩ]
     │                           │
    GND                         GND

Cell 2 (7.4V max)           Cell 1 (3.7V max)
     │                           │
   [330kΩ]                     [220kΩ]
     │                           │
     ├───► To ADS1115 A2         ├───► To ADS1115 A3
     │                           │
   [100kΩ]                     [100kΩ]
     │                           │
    GND                         GND
```

### Additional Components

- Add 10kΩ series resistor between each divider tap and ADS1115 input
- Add 100nF capacitor from each ADS1115 input to GND
- Connect ADS1115 VCC to ESP32 3.3V
- Connect ADS1115 GND to system GND

## Step 3: I2C Bus Wiring

All I2C devices share the same bus:

| Device | SDA Pin | SCL Pin | VCC | GND | I2C Address |
|--------|---------|---------|-----|-----|-------------|
| ESP32-S3 | GPIO 18 | GPIO 19 | - | - | Master |
| ADS1115 | GPIO 18 | GPIO 19 | 3.3V | GND | 0x48 |
| IP2368 | GPIO 18 | GPIO 19 | - | - | 0x58 |
| Touch IC | GPIO 18 | GPIO 19 | 3.3V | GND | 0x14/0x38 |

⚠️ **Note**: Add 4.7kΩ pull-up resistors on SDA and SCL if not present on modules.

## Step 4: Display Connections

| Display Pin | ESP32 GPIO | Function |
|-------------|------------|----------|
| VCC | 3.3V | Power |
| GND | GND | Ground |
| CS | GPIO 10 | Chip Select |
| RESET | GPIO 8 | Reset |
| DC/RS | GPIO 9 | Data/Command |
| MOSI | GPIO 11 | SPI Data |
| SCK | GPIO 12 | SPI Clock |
| LED/BL | GPIO 7 | Backlight PWM |
| SDA (touch) | GPIO 18 | Touch I2C |
| SCL (touch) | GPIO 19 | Touch I2C |

## Step 5: Power Supply for ESP32

```
Battery Pack (B+, B-)
       │
       ▼
┌─────────────┐
│ MP1584 Buck │  Output: 5V 3A
│ Converter   │──────────────► ESP32 5V pin
│ Input: 8-18V│
└─────────────┘
       │
      GND ──────────────────► ESP32 GND
```

Adjust the buck converter output to exactly 5.0V using the onboard potentiometer before connecting to ESP32.

## Verification Checklist

Before powering on:

- [ ] All solder joints are solid and not cold
- [ ] No solder bridges between pins
- [ ] Battery voltage matches expected (~14.8V nominal)
- [ ] BMS balance connector shows correct stepped voltages
- [ ] 5V buck output is exactly 5.0V
- [ ] I2C devices respond to scan
- [ ] No short circuits on power rails

## Testing Procedure

1. **Initial Test (without battery)**
   - Power ESP32 via USB
   - Verify display lights up
   - Check I2C scanner finds all devices

2. **Battery Connection**
   - Connect BMS balance leads first
   - Measure BMS output voltage
   - Connect main power leads
   - Verify 5V buck converter output

3. **Full System Test**
   - Upload firmware
   - Verify cell voltage readings match multimeter
   - Test touch screen responsiveness
   - Connect USB-C charger and verify charging detection

## Troubleshooting

| Problem | Possible Cause | Solution |
|---------|----------------|----------|
| No display | Wrong wiring, no power | Check 3.3V/5V connections |
| Inaccurate voltages | Wrong resistor values | Verify 1% tolerance resistors |
| I2C errors | Missing pull-ups | Add 4.7kΩ resistors |
| Touch not working | Wrong touch driver | Identify IC and update driver |
| ESP32 resets | Brownout | Check 5V supply stability |
