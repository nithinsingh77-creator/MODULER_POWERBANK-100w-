/**
 * @file main.cpp
 * @brief Main entry point for 4S2P 100W Smart Power Bank Firmware
 * 
 * This firmware provides:
 * - Real-time cell voltage monitoring via ADS1115
 * - Power telemetry from IP2368 or INA226
 * - LVGL-based touchscreen UI with 9 screens
 * - Wi-Fi connectivity for remote monitoring
 * - OTA update support
 * - Comprehensive safety monitoring
 */

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <ArduinoOTA.h>

// LVGL Graphics Library
#include <lvgl.h>
#include <TFT_eSPI.h>

// Sensor Libraries
#include <Adafruit_ADS1X15.h>
#include <ArduinoJson.h>

// Local Includes
#include "config.h"
#include "sensors/ads1115_driver.h"
#include "sensors/ip2368_driver.h"
#include "ui/ui_manager.h"
#include "system/power_manager.h"
#include "system/safety_monitor.h"
#include "connectivity/wifi_manager.h"

// ============================================================================
// GLOBAL OBJECTS
// ============================================================================

// Display driver
TFT_eSPI tft = TFT_eSPI();

// ADS1115 ADC (differential mode for cell voltages)
Adafruit_ADS1115 ads;

// System state
typedef struct {
    float cell_voltages[CELL_COUNT];
    float pack_voltage;
    float pack_current;
    float input_watts;
    float output_watts;
    float soc_percent;
    float remaining_mah;
    uint32_t cycle_count;
    float temperature;
    uint32_t uptime_seconds;
    bool charging;
    bool discharging;
    system_state_t state;
} system_data_t;

system_data_t sys_data;

// Task handles
TaskHandle_t task_ui_handle;
TaskHandle_t task_sensors_handle;
TaskHandle_t task_safety_handle;
TaskHandle_t task_connectivity_handle;

// Mutexes for shared data
SemaphoreHandle_t xDataMutex;
SemaphoreHandle_t xDisplayMutex;

// ============================================================================
// FORWARD DECLARATIONS
// ============================================================================

void task_ui_loop(void *pvParameters);
void task_sensors_loop(void *pvParameters);
void task_safety_loop(void *pvParameters);
void task_connectivity_loop(void *pvParameters);

void init_hardware();
void init_sensors();
void init_display();
void init_lvgl();
void init_wifi();
void init_ota();

// ============================================================================
// ARDUINO SETUP
// ============================================================================

void setup() {
    // Initialize serial for debugging
    Serial.begin(SERIAL_BAUD);
    while (!Serial) {
        delay(10);
    }
    
    LOG_I("========================================");
    LOG_I("4S2P 100W Smart Power Bank Firmware");
    LOG_I("Version: 1.0.0");
    LOG_I("========================================");
    
    // Initialize hardware peripherals
    init_hardware();
    
    // Initialize sensors
    init_sensors();
    
    // Initialize display and LVGL
    init_display();
    init_lvgl();
    
    // Initialize Wi-Fi and network services
    init_wifi();
    
    // Initialize OTA updates
    init_ota();
    
    // Create mutexes
    xDataMutex = xSemaphoreCreateMutex();
    xDisplayMutex = xSemaphoreCreateMutex();
    
    if (xDataMutex == NULL || xDisplayMutex == NULL) {
        LOG_E("Failed to create mutexes!");
        while (1) delay(1000);
    }
    
    // Create FreeRTOS tasks
    LOG_I("Creating FreeRTOS tasks...");
    
    xTaskCreatePinnedToCore(
        task_ui_loop,
        "UI_Task",
        8192,
        NULL,
        5,  // High priority for smooth UI
        &task_ui_handle,
        1   // Run on core 1
    );
    
    xTaskCreatePinnedToCore(
        task_sensors_loop,
        "Sensors_Task",
        4096,
        NULL,
        3,
        &task_sensors_handle,
        0   // Run on core 0
    );
    
    xTaskCreatePinnedToCore(
        task_safety_loop,
        "Safety_Task",
        4096,
        NULL,
        4,  // High priority for safety
        &task_safety_handle,
        0
    );
    
    xTaskCreatePinnedToCore(
        task_connectivity_loop,
        "Connectivity_Task",
        6144,
        NULL,
        2,
        &task_connectivity_handle,
        1
    );
    
    LOG_I("All tasks created successfully!");
    LOG_I("System initialization complete.");
}

// ============================================================================
// ARDUINO LOOP
// ============================================================================

void loop() {
    // Main loop is idle - all work done in FreeRTOS tasks
    // Handle OTA updates
    if (OTA_ENABLED) {
        ArduinoOTA.handle();
    }
    
    // Feed watchdog (if using one)
    // ESP.wdtFeed();
    
    delay(10);
}

// ============================================================================
// INITIALIZATION FUNCTIONS
// ============================================================================

void init_hardware() {
    LOG_I("Initializing hardware...");
    
    // Initialize I2C bus
    Wire.begin(SENSOR_SDA, SENSOR_SCL);
    
    // Initialize status LED
    if (LED_STATUS_PIN >= 0) {
        pinMode(LED_STATUS_PIN, OUTPUT);
        digitalWrite(LED_STATUS_PIN, LOW);
    }
    
    // Initialize BMS alert pin
    if (BMS_ALERT_PIN >= 0) {
        pinMode(BMS_ALERT_PIN, INPUT_PULLUP);
    }
    
    LOG_I("Hardware initialization complete.");
}

void init_sensors() {
    LOG_I("Initializing sensors...");
    
    // Initialize ADS1115
    if (!ads.begin(ADS1115_ADDRESS, &Wire)) {
        LOG_E("ADS1115 not found! Check wiring.");
        // Continue anyway - we'll handle errors in sensor task
    } else {
        ads.setGain(ADC_GAIN);
        ads.setDataRate(ADC_DATA_RATE);
        LOG_I("ADS1115 initialized successfully.");
    }
    
    // Initialize IP2368 (will retry in sensor task if not found)
    ip2368_init();
    
    LOG_I("Sensor initialization complete.");
}

void init_display() {
    LOG_I("Initializing display...");
    
    // Initialize TFT
    tft.init();
    tft.setRotation(TFT_ROTATION);
    tft.fillScreen(TFT_BLACK);
    
    // Set initial brightness
    if (TFT_BL >= 0) {
        ledcSetup(0, 5000, 8);
        ledcAttachPin(TFT_BL, 0);
        ledcWrite(0, DISPLAY_BRIGHTNESS_DEFAULT);
    }
    
    LOG_I("Display initialization complete.");
}

void init_lvgl() {
    LOG_I("Initializing LVGL...");
    
    lv_init();
    
    // Initialize LVGL display driver
    ui_init_display(&tft);
    
    // Create main UI screens
    ui_create_screens();
    
    LOG_I("LVGL initialization complete.");
}

void init_wifi() {
    LOG_I("Initializing Wi-Fi...");
    
    wifi_init();
    
    LOG_I("Wi-Fi initialization complete.");
}

void init_ota() {
    if (!OTA_ENABLED) {
        return;
    }
    
    LOG_I("Initializing OTA...");
    
    ArduinoOTA.setPort(OTA_PORT);
    ArduinoOTA.setHostname("powerbank-100w");
    ArduinoOTA.setPassword(OTA_PASSWORD);
    
    ArduinoOTA.onStart([]() {
        String type;
        if (ArduinoOTA.getCommand() == U_FLASH) {
            type = "sketch";
        } else {
            type = "filesystem";
        }
        LOG_I("OTA Start: %s", type.c_str());
    });
    
    ArduinoOTA.onEnd([]() {
        LOG_I("OTA Complete");
    });
    
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        LOG_I("OTA Progress: %u%%", (progress / (total / 100)));
    });
    
    ArduinoOTA.onError([](ota_error_t error) {
        LOG_E("OTA Error: %u", error);
    });
    
    ArduinoOTA.begin();
    
    LOG_I("OTA initialization complete.");
}

// ============================================================================
// FREE_RTOS TASKS
// ============================================================================

/**
 * @brief UI Task - Handles LVGL rendering and touch input
 */
void task_ui_loop(void *pvParameters) {
    LOG_I("UI Task started on core %d", xPortGetCoreID());
    
    uint32_t last_touch_check = 0;
    
    while (1) {
        // Process LVGL tasks
        lv_task_handler();
        
        // Check touch input (every 50ms)
        uint32_t now = millis();
        if (now - last_touch_check >= 50) {
            last_touch_check = now;
            
            if (xSemaphoreTake(xDisplayMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
                ui_process_touch();
                xSemaphoreGive(xDisplayMutex);
            }
        }
        
        // Delay to allow other tasks to run
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

/**
 * @brief Sensors Task - Reads all sensor data
 */
void task_sensors_loop(void *pvParameters) {
    LOG_I("Sensors Task started on core %d", xPortGetCoreID());
    
    uint32_t last_voltage_read = 0;
    uint32_t last_power_read = 0;
    uint32_t last_soc_update = 0;
    
    while (1) {
        uint32_t now = millis();
        
        // Read cell voltages (every 1s)
        if (now - last_voltage_read >= UPDATE_INTERVAL_VOLTAGE) {
            last_voltage_read = now;
            
            if (xSemaphoreTake(xDataMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
                ads1115_read_cells(sys_data.cell_voltages);
                
                // Calculate pack voltage
                sys_data.pack_voltage = 0;
                for (int i = 0; i < CELL_COUNT; i++) {
                    sys_data.pack_voltage += sys_data.cell_voltages[i];
                }
                
                xSemaphoreGive(xDataMutex);
            }
        }
        
        // Read power data (every 500ms)
        if (now - last_power_read >= UPDATE_INTERVAL_POWER) {
            last_power_read = now;
            
            if (xSemaphoreTake(xDataMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
                ip2368_read_power(
                    &sys_data.pack_current,
                    &sys_data.input_watts,
                    &sys_data.output_watts
                );
                
                // Determine charging/discharging state
                sys_data.charging = (sys_data.pack_current < 0);
                sys_data.discharging = (sys_data.pack_current > 0);
                
                xSemaphoreGive(xDataMutex);
            }
        }
        
        // Update SOC (every 5s)
        if (now - last_soc_update >= UPDATE_INTERVAL_SOC) {
            last_soc_update = now;
            
            if (xSemaphoreTake(xDataMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
                power_update_soc(&sys_data);
                xSemaphoreGive(xDataMutex);
            }
        }
        
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

/**
 * @brief Safety Task - Monitors system safety parameters
 */
void task_safety_loop(void *pvParameters) {
    LOG_I("Safety Task started on core %d", xPortGetCoreID());
    
    while (1) {
        if (xSemaphoreTake(xDataMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
            safety_check_cells(sys_data.cell_voltages);
            safety_check_current(sys_data.pack_current);
            safety_check_temperature(sys_data.temperature);
            
            xSemaphoreGive(xDataMutex);
        }
        
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/**
 * @brief Connectivity Task - Handles Wi-Fi and network services
 */
void task_connectivity_loop(void *pvParameters) {
    LOG_I("Connectivity Task started on core %d", xPortGetCoreID());
    
    while (1) {
        wifi_loop();
        
        // Reconnect if needed
        if (WiFi.isConnected()) {
            // Update web interface data
            wifi_update_telemetry(&sys_data);
        }
        
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
