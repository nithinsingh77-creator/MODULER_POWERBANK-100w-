/**
 * @file config.h
 * @brief Configuration file for 4S2P 100W Smart Power Bank
 * 
 * Contains all user-configurable parameters including pin assignments,
 * calibration values, and system settings.
 */

#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// HARDWARE CONFIGURATION
// ============================================================================

// Display Configuration (SPI)
#define TFT_MOSI            11
#define TFT_SCLK            12
#define TFT_CS              10
#define TFT_DC              9
#define TFT_RST             8
#define TFT_BL              7
#define TFT_WIDTH           240
#define TFT_HEIGHT          320
#define TFT_ROTATION        1  // 0-3 for different orientations

// Touch Configuration (I2C)
#define TOUCH_SDA           18
#define TOUCH_SCL           19
#define TOUCH_RST           -1  // -1 if not connected
#define TOUCH_INT           -1  // -1 if not connected

// Sensor I2C (shared bus with touch)
#define SENSOR_SDA          18
#define SENSOR_SCL          19

// Additional GPIOs
#define BMS_ALERT_PIN       5
#define LED_STATUS_PIN      6
#define BUTTON_INPUT_PIN    -1  // Optional physical button

// ============================================================================
// BATTERY CONFIGURATION
// ============================================================================

#define CELL_COUNT          4
#define CELL_TYPE           "21700"
#define CELL_CAPACITY_MAH   5000
#define CELL_PARALLEL       2
#define TOTAL_CAPACITY_MAH  (CELL_CAPACITY_MAH * CELL_PARALLEL)  // 10000mAh

// Voltage thresholds
#define CELL_VOLTAGE_MAX    4.20f  // Max charge voltage per cell
#define CELL_VOLTAGE_MIN    2.50f  // Min discharge voltage per cell
#define CELL_NOMINAL        3.70f  // Nominal voltage per cell
#define PACK_VOLTAGE_MAX    (CELL_VOLTAGE_MAX * CELL_COUNT)  // 16.8V
#define PACK_VOLTAGE_MIN    (CELL_VOLTAGE_MIN * CELL_COUNT)  // 10.0V
#define PACK_NOMINAL        (CELL_NOMINAL * CELL_COUNT)      // 14.8V

// SOC calculation
#define SOC_CALIBRATED_CAPACITY  (TOTAL_CAPACITY_MAH / 1000.0f * 0.95f)  // 9.5Ah usable

// ============================================================================
// ADS1115 VOLTAGE DIVIDER CONFIGURATION
// ============================================================================

// Top resistor values for each cell (in ohms)
#define VOLTAGE_DIVIDER_R1  {680000, 470000, 330000, 220000}

// Bottom resistor value (common for all dividers, in ohms)
#define VOLTAGE_DIVIDER_R2  100000

// Series protection resistor (in ohms)
#define VOLTAGE_DIVIDER_RS  10000

// ADS1115 gain setting
// GAIN_TWOTHIRDS  = ±6.144V (default, best for our divider)
// GAIN_ONE        = ±4.096V
// GAIN_TWO        = ±2.048V
// GAIN_FOUR       = ±1.024V
// GAIN_EIGHT      = ±0.512V
// GAIN_SIXTEEN    = ±0.256V
#define ADC_GAIN            GAIN_TWOTHIRDS

// ADS1115 data rate
// DR_8SPS     = 8 samples per second
// DR_16SPS    = 16 SPS
// DR_32SPS    = 32 SPS
// DR_64SPS    = 64 SPS
// DR_128SPS   = 128 SPS (default)
// DR_250SPS   = 250 SPS
// DR_475SPS   = 475 SPS
// DR_860SPS   = 860 SPS
#define ADC_DATA_RATE       DR_128SPS

// Calibration offsets (volts) - adjust per cell after measurement
// Positive value adds to reading, negative subtracts
#define CALIBRATION_OFFSET  {0.00f, 0.00f, 0.00f, 0.00f}

// ============================================================================
// IP2368 CONFIGURATION
// ============================================================================

#define IP2368_I2C_ADDR     0x58  // Common IP2368 I2C address
// Alternative: 0x59

// Current shunt resistor (if using INA226)
#define INA226_SHUNT_OHMS   0.001f  // 1 milliohm
#define INA226_I2C_ADDR     0x40

// ============================================================================
// SYSTEM CONFIGURATION
// ============================================================================

// Update intervals (milliseconds)
#define UPDATE_INTERVAL_VOLTAGE     1000   // Read cell voltages every 1s
#define UPDATE_INTERVAL_POWER       500    // Read power data every 500ms
#define UPDATE_INTERVAL_SOC         5000   // Update SOC every 5s
#define UPDATE_INTERVAL_DISPLAY     50     // Refresh display every 50ms

// Screen timeout
#define SCREEN_TIMEOUT_MS       60000   // Turn off backlight after 60s idle
#define SCREEN_DIM_PERCENT      20      // Dim to 20% before timeout

// Wi-Fi Configuration
#define WIFI_SSID               ""      // Set via web UI or leave empty
#define WIFI_PASSWORD           ""      // Set via web UI or leave empty
#define WIFI_AP_MODE            true    // Start as Access Point if no SSID
#define AP_SSID                 "PowerBank-Setup"
#define AP_PASSWORD             "setup123"

// OTA Update
#define OTA_ENABLED             true
#define OTA_PORT                3232
#define OTA_PASSWORD            "ota123"

// ============================================================================
// SAFETY THRESHOLDS
// ============================================================================

// Cell voltage warnings
#define CELL_WARNING_HIGH       4.15f   // Warn when cell > 4.15V
#define CELL_WARNING_LOW        3.00f   // Warn when cell < 3.00V
#define CELL_CRITICAL_HIGH      4.25f   // Critical - stop charging
#define CELL_CRITICAL_LOW       2.70f   // Critical - stop discharging

// Cell imbalance warning (max difference between cells)
#define CELL_IMBALANCE_WARN     0.05f   // Warn if delta > 50mV
#define CELL_IMBALANCE_CRIT     0.10f   // Critical if delta > 100mV

// Temperature thresholds (if sensors available)
#define TEMP_WARNING_HIGH       45.0f   // Warn at 45°C
#define TEMP_CRITICAL_HIGH      60.0f   // Critical at 60°C
#define TEMP_WARNING_LOW        0.0f    // Warn at 0°C
#define TEMP_CRITICAL_LOW       -10.0f  // Critical at -10°C

// Current limits
#define CURRENT_LIMIT_CHARGE    5.0f    // Max charge current (A) from USB-C
#define CURRENT_LIMIT_DISCHARGE 5.0f    // Max discharge current (A) per port
#define CURRENT_LIMIT_TOTAL     8.0f    // Max total discharge current

// ============================================================================
// LOGGING & DEBUG
// ============================================================================

#define DEBUG_SERIAL_ENABLE     1       // 0=disabled, 1=enabled
#define LOG_LEVEL               3       // 0=NONE, 1=ERROR, 2=WARN, 3=INFO, 4=DEBUG
#define LOG_TO_SD_CARD          0       // 0=disabled, 1=enabled (requires SD card)

// Serial baud rate
#define SERIAL_BAUD             115200

// ============================================================================
// UI CONFIGURATION
// ============================================================================

// Theme colors (RGB565)
#define COLOR_PRIMARY           0x07E0  // Green
#define COLOR_SECONDARY         0x001F  // Blue
#define COLOR_BACKGROUND        0x0000  // Black
#define COLOR_TEXT              0xFFFF  // White
#define COLOR_WARNING           0xFFE0  // Yellow
#define COLOR_ERROR             0xF800  // Red
#define COLOR_SUCCESS           0x07E0  // Green

// Default brightness (0-255)
#define DISPLAY_BRIGHTNESS_DEFAULT  200

// Language
#define DEFAULT_LANGUAGE        "en"    // "en", "zh", "es", etc.

// ============================================================================
// HELPER MACROS
// ============================================================================

#define ARRAY_SIZE(arr)         (sizeof(arr) / sizeof((arr)[0]))
#define CONSTRAIN(amt,low,high) ((amt)<(low)?(low):((amt)>(high)?(high):(amt)))
#define MAP(x,in_min,in_max,out_min,out_max) (((x)-(in_min))*((out_max)-(out_min))/((in_max)-(in_min))+(out_min))

#endif // CONFIG_H
