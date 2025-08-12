/**
 * Hardware Configuration for ESP32 Smart Shopping Cart
 * 
 * This file contains all hardware definitions, pin mappings,
 * and RFID parameters for the smart shopping cart system.
 */

#ifndef HARDWARE_CONFIG_H
#define HARDWARE_CONFIG_H

// ============================================================================
// PIN DEFINITIONS
// ============================================================================

// RFID Reader (MFRC522) Pins
#define RFID_RST_PIN        22    // Reset pin
#define RFID_SS_PIN         21    // SPI Slave Select
#define RFID_SCK_PIN        18    // SPI Clock (default)
#define RFID_MOSI_PIN       23    // SPI MOSI (default)
#define RFID_MISO_PIN       19    // SPI MISO (default)

// Status LEDs
#define LED_POWER_PIN       2     // Built-in LED (power indicator)
#define LED_RFID_PIN        4     // RFID activity LED
#define LED_ERROR_PIN       5     // Error indicator LED
#define LED_SYNC_PIN        16    // Sync status LED

// Audio Feedback
#define BUZZER_PIN          17    // Piezo buzzer

// User Interface
#define BUTTON_SYNC_PIN     0     // Manual sync button (boot button)
#define BUTTON_RESET_PIN    15    // Cart reset button

// Optional Sensors
#define WEIGHT_SENSOR_DOUT  25    // Load cell data pin
#define WEIGHT_SENSOR_SCK   26    // Load cell clock pin

// ============================================================================
// RFID CONFIGURATION PARAMETERS
// ============================================================================

// Scan Timing
#define RFID_SCAN_INTERVAL     1000    // RFID scan interval (ms)
#define RFID_DEBOUNCE_TIME     2000    // Debounce time to prevent duplicates (ms)
#define RFID_RETRY_DELAY       500     // Delay between retries (ms)
#define RFID_MAX_RETRIES       3       // Maximum read retries

// Detection Thresholds
#define AUTO_ADD_THRESHOLD     1000    // Time before auto-adding item (ms)
#define AUTO_REMOVE_THRESHOLD  5000    // Time before auto-removing item (ms)
#define PRESENCE_TIMEOUT       10000   // Max time to consider item present (ms)

// RFID Processing
#define MAX_RFID_TAGS          50      // Maximum unique tags to track
#define TAG_HISTORY_SIZE       100     // Recent tags to remember
#define TAG_PREFIX             "RF"    // Prefix for RFID data

// ============================================================================
// NETWORK CONFIGURATION
// ============================================================================

// WiFi Settings
#define WIFI_CONNECT_TIMEOUT   30000   // WiFi connection timeout (ms)
#define WIFI_RETRY_INTERVAL    5000    // Retry interval (ms)
#define WIFI_MAX_RETRIES       5       // Maximum connection attempts

// HTTP Settings
#define HTTP_TIMEOUT           10000   // HTTP request timeout (ms)
#define HTTP_RETRY_DELAY       2000    // Delay between retries (ms)
#define HTTP_MAX_RETRIES       3       // Maximum HTTP retries
#define HTTP_BUFFER_SIZE       2048    // JSON buffer size

// ============================================================================
// CART OPERATION PARAMETERS
// ============================================================================

// Synchronization
#define CART_SYNC_INTERVAL     30000   // Cart sync interval (ms)
#define FORCED_SYNC_INTERVAL   300000  // Force sync every 5 minutes
#define SYNC_RETRY_DELAY       5000    // Delay between sync retries
#define MAX_SYNC_RETRIES       3       // Maximum sync retries

// Cart Limits
#define MAX_ITEMS_PER_CART     50      // Maximum items in cart
#define MAX_CART_VALUE         500.00  // Maximum cart value ($)
#define SESSION_TIMEOUT        1800000 // Session timeout (30 min)

// ============================================================================
// AUDIO FEEDBACK
// ============================================================================

// Beep Durations
#define BEEP_SUCCESS_DURATION   100    // Success beep (ms)
#define BEEP_ERROR_DURATION     200    // Error beep (ms)
#define BEEP_WARNING_DURATION   150    // Warning beep (ms)
#define BEEP_INTERVAL           100    // Interval between beeps (ms)

// ============================================================================
// LED PATTERNS
// ============================================================================

#define LED_OFF                 0      // LED off
#define LED_ON                  1      // LED solid on
#define LED_BLINK_SLOW          2      // Slow blink (1 Hz)
#define LED_BLINK_FAST          3      // Fast blink (5 Hz)

#define LED_BLINK_SLOW_PERIOD   1000   // Slow blink period (ms)
#define LED_BLINK_FAST_PERIOD   200    // Fast blink period (ms)

// ============================================================================
// DEBUG CONFIGURATION
// ============================================================================

#define SERIAL_BAUD_RATE       115200  // Serial baud rate
#define DEBUG_ENABLED          true    // Enable debug output
#define DEBUG_INTERVAL         10000   // Debug output interval (ms)

// ============================================================================
// SYSTEM BUFFERS
// ============================================================================

#define JSON_BUFFER_SIZE       2048    // JSON document buffer
#define STRING_BUFFER_SIZE     256     // General string buffer
#define RFID_TAG_LENGTH        16      // RFID tag string length
#define ITEM_NAME_LENGTH       64      // Item name length

// ============================================================================
// ERROR CODES
// ============================================================================

#define ERROR_NONE             0       // No error
#define ERROR_WIFI_FAILED      1       // WiFi connection failed
#define ERROR_HTTP_FAILED      2       // HTTP request failed
#define ERROR_RFID_FAILED      3       // RFID reader failed
#define ERROR_CART_FULL        4       // Cart is full
#define ERROR_ITEM_NOT_FOUND   5       // Item not found
#define ERROR_SYNC_FAILED      6       // Sync failed
#define ERROR_TIMEOUT          10      // Operation timeout

// ============================================================================
// UTILITY MACROS
// ============================================================================

#define ARRAY_SIZE(x)          (sizeof(x) / sizeof(x[0]))
#define MIN(a, b)              ((a) < (b) ? (a) : (b))
#define MAX(a, b)              ((a) > (b) ? (a) : (b))

// Time conversion
#define SECONDS_TO_MS(s)       ((s) * 1000UL)
#define MINUTES_TO_MS(m)       ((m) * 60UL * 1000UL)

// Status checks
#define IS_WIFI_CONNECTED()    (WiFi.status() == WL_CONNECTED)
#define UPTIME_MS()            millis()

#endif // HARDWARE_CONFIG_H