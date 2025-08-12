#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <MFRC522.h>
#include <map>
#include <set>
#include "hardware_config.h"

// WiFi Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Firebase Configuration
const String FIREBASE_PROJECT_ID = "your-project-id";
const String FIREBASE_REGION = "us-central1";
const String FIREBASE_BASE_URL = "https://" + FIREBASE_REGION + "-" + FIREBASE_PROJECT_ID + ".cloudfunctions.net";

// Cart Configuration
String cartId = "cart_esp32_" + String(ESP.getEfuseMac(), HEX);

// RFID Setup
MFRC522 mfrc522(RFID_SS_PIN, RFID_RST_PIN);

// Data Structures
struct ItemInfo {
  String rfidTag;
  String name;
  float price;
  unsigned long lastSeen;
  bool inCart;
  int quantity;
};

std::map<String, ItemInfo> physicalItems;  // Items physically detected
std::map<String, ItemInfo> cartItems;     // Items in digital cart
std::set<String> recentlyProcessed;       // Recently processed tags

// Timing Variables
unsigned long lastRFIDScan = 0;
unsigned long lastCartSync = 0;
unsigned long lastDebugPrint = 0;
unsigned long lastSyncTime = 0;

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);
  Serial.println("🚀 Smart Shopping Cart System Starting...");
  
  // Initialize pins
  pinMode(LED_POWER_PIN, OUTPUT);
  pinMode(LED_RFID_PIN, OUTPUT);
  pinMode(LED_ERROR_PIN, OUTPUT);
  pinMode(LED_SYNC_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_SYNC_PIN, INPUT_PULLUP);
  pinMode(BUTTON_RESET_PIN, INPUT_PULLUP);
  
  // Initialize SPI and RFID
  SPI.begin();
  mfrc522.PCD_Init();
  
  // Test RFID reader
  if (!mfrc522.PCD_PerformSelfTest()) {
    Serial.println("❌ RFID reader failed self-test");
    digitalWrite(LED_ERROR_PIN, HIGH);
    beep(3);
  } else {
    Serial.println("✅ RFID reader initialized");
    digitalWrite(LED_RFID_PIN, HIGH);
  }
  
  // Connect to WiFi
  connectToWiFi();
  
  // Initialize cart
  Serial.println("Cart ID: " + cartId);
  syncCartContents();
  
  // Startup sequence
  digitalWrite(LED_POWER_PIN, HIGH);
  beep(2);
  
  Serial.println("✅ System ready!");
}

void loop() {
  unsigned long currentTime = millis();
  
  // Scan for RFID tags
  if (currentTime - lastRFIDScan >= RFID_SCAN_INTERVAL) {
    scanRFIDTags();
    lastRFIDScan = currentTime;
  }
  
  // Process cart differences
  processCartDifferences();
  
  // Sync cart periodically
  if (currentTime - lastCartSync >= CART_SYNC_INTERVAL) {
    syncCartContents();
    lastCartSync = currentTime;
  }
  
  // Cleanup old entries
  cleanupOldEntries(currentTime);
  
  // Debug output
  if (DEBUG_ENABLED && currentTime - lastDebugPrint >= DEBUG_INTERVAL) {
    printDebugInfo();
    lastDebugPrint = currentTime;
  }
  
  // Handle manual sync button
  if (digitalRead(BUTTON_SYNC_PIN) == LOW) {
    handleManualSync();
    delay(1000); // Debounce
  }
  
  // Handle reset button
  if (digitalRead(BUTTON_RESET_PIN) == LOW) {
    handleCartReset();
    delay(1000); // Debounce
  }
  
  // Update LED status
  updateStatusLEDs();
  
  delay(100);
}

void connectToWiFi() {
  Serial.print("📶 Connecting to WiFi");
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < WIFI_MAX_RETRIES) {
    delay(WIFI_RETRY_INTERVAL);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("✅ WiFi connected!");
    Serial.println("IP: " + WiFi.localIP().toString());
    digitalWrite(LED_SYNC_PIN, HIGH);
  } else {
    Serial.println();
    Serial.println("❌ WiFi connection failed!");
    digitalWrite(LED_ERROR_PIN, HIGH);
  }
}

void scanRFIDTags() {
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }
  
  // Build RFID tag string
  String rfidTag = TAG_PREFIX;
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    rfidTag += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    rfidTag += String(mfrc522.uid.uidByte[i], HEX);
  }
  rfidTag.toUpperCase();
  
  Serial.println("🏷️  RFID Detected: " + rfidTag);
  digitalWrite(LED_RFID_PIN, HIGH);
  
  // Update physical item tracking
  updatePhysicalItem(rfidTag);
  
  // Halt card and stop encryption
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  
  // Brief LED off to show activity
  delay(100);
  digitalWrite(LED_RFID_PIN, LOW);
  delay(100);
  digitalWrite(LED_RFID_PIN, HIGH);
}

void updatePhysicalItem(String rfidTag) {
  unsigned long currentTime = millis();
  
  // Skip if recently processed
  if (recentlyProcessed.count(rfidTag) > 0) {
    return;
  }
  
  // Get item info if not cached
  if (physicalItems.find(rfidTag) == physicalItems.end()) {
    ItemInfo itemInfo = getItemByRFID(rfidTag);
    if (itemInfo.rfidTag != "") {
      physicalItems[rfidTag] = itemInfo;
      Serial.println("📦 Item cached: " + itemInfo.name + " ($" + String(itemInfo.price, 2) + ")");
    } else {
      Serial.println("❓ Unknown item: " + rfidTag);
      beep(3);
      return;
    }
  }
  
  // Update last seen time
  physicalItems[rfidTag].lastSeen = currentTime;
  
  // Add to recently processed
  recentlyProcessed.insert(rfidTag);
  
  Serial.println("👁️  Item seen: " + physicalItems[rfidTag].name);
}

void processCartDifferences() {
  unsigned long currentTime = millis();
  
  // Check for items to add (physically present but not in cart)
  for (auto& pair : physicalItems) {
    String rfidTag = pair.first;
    ItemInfo& physicalItem = pair.second;
    
    // Skip if item is too old
    if (currentTime - physicalItem.lastSeen > AUTO_REMOVE_THRESHOLD) {
      continue;
    }
    
    // Check if item is in digital cart
    bool inDigitalCart = (cartItems.find(rfidTag) != cartItems.end());
    
    if (!inDigitalCart && (currentTime - physicalItem.lastSeen >= AUTO_ADD_THRESHOLD)) {
      if (addItemToCart(rfidTag)) {
        Serial.println("➕ Auto-added: " + physicalItem.name);
        beep(1);
      }
    }
  }
  
  // Check for items to remove (in cart but not physically present)
  for (auto& pair : cartItems) {
    String rfidTag = pair.first;
    ItemInfo& cartItem = pair.second;
    
    bool physicallyPresent = false;
    
    if (physicalItems.find(rfidTag) != physicalItems.end()) {
      unsigned long timeSinceLastSeen = currentTime - physicalItems[rfidTag].lastSeen;
      physicallyPresent = (timeSinceLastSeen <= AUTO_REMOVE_THRESHOLD);
    }
    
    if (!physicallyPresent) {
      if (removeItemFromCart(rfidTag)) {
        Serial.println("➖ Auto-removed: " + cartItem.name);
        beep(2);
      }
    }
  }
}

ItemInfo getItemByRFID(String rfidTag) {
  ItemInfo itemInfo;
  itemInfo.rfidTag = "";
  
  if (!IS_WIFI_CONNECTED()) {
    Serial.println("📶 No WiFi - cannot fetch item info");
    return itemInfo;
  }
  
  HTTPClient http;
  http.begin(FIREBASE_BASE_URL + "/getItemByRFID");
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(HTTP_TIMEOUT);
  
  StaticJsonDocument<200> doc;
  doc["rfidTag"] = rfidTag;
  
  String jsonString;
  serializeJson(doc, jsonString);
  
  int httpResponseCode = http.POST(jsonString);
  
  if (httpResponseCode == 200) {
    String response = http.getString();
    
    StaticJsonDocument<1024> responseDoc;
    DeserializationError error = deserializeJson(responseDoc, response);
    
    if (!error && responseDoc["success"]) {
      JsonObject item = responseDoc["item"];
      itemInfo.rfidTag = item["rfidTag"];
      itemInfo.name = item["name"];
      itemInfo.price = item["price"];
      itemInfo.lastSeen = millis();
      itemInfo.inCart = false;
      itemInfo.quantity = 0;
    }
  } else {
    Serial.println("🌐 HTTP Error: " + String(httpResponseCode));
  }
  
  http.end();
  return itemInfo;
}

bool addItemToCart(String rfidTag) {
  if (!IS_WIFI_CONNECTED()) {
    Serial.println("📶 No WiFi - cannot add to cart");
    return false;
  }
  
  HTTPClient http;
  http.begin(FIREBASE_BASE_URL + "/addItemToCart");
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(HTTP_TIMEOUT);
  
  StaticJsonDocument<300> doc;
  doc["cartId"] = cartId;
  doc["rfidTag"] = rfidTag;
  doc["quantity"] = 1;
  doc["automated"] = true;
  
  String jsonString;
  serializeJson(doc, jsonString);
  
  int httpResponseCode = http.POST(jsonString);
  bool success = false;
  
  if (httpResponseCode == 200) {
    String response = http.getString();
    
    StaticJsonDocument<512> responseDoc;
    DeserializationError error = deserializeJson(responseDoc, response);
    
    if (!error && responseDoc["success"]) {
      success = true;
      
      // Update local cart items
      if (physicalItems.find(rfidTag) != physicalItems.end()) {
        cartItems[rfidTag] = physicalItems[rfidTag];
        cartItems[rfidTag].inCart = true;
        cartItems[rfidTag].quantity = 1;
      }
    }
  }
  
  http.end();
  return success;
}

bool removeItemFromCart(String rfidTag) {
  if (!IS_WIFI_CONNECTED()) {
    Serial.println("📶 No WiFi - cannot remove from cart");
    return false;
  }
  
  HTTPClient http;
  http.begin(FIREBASE_BASE_URL + "/removeItemFromCart");
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(HTTP_TIMEOUT);
  
  StaticJsonDocument<300> doc;
  doc["cartId"] = cartId;
  doc["rfidTag"] = rfidTag;
  doc["quantity"] = 1;
  
  String jsonString;
  serializeJson(doc, jsonString);
  
  int httpResponseCode = http.POST(jsonString);
  bool success = false;
  
  if (httpResponseCode == 200) {
    String response = http.getString();
    
    StaticJsonDocument<512> responseDoc;
    DeserializationError error = deserializeJson(responseDoc, response);
    
    if (!error && responseDoc["success"]) {
      success = true;
      cartItems.erase(rfidTag);
    }
  }
  
  http.end();
  return success;
}

void syncCartContents() {
  if (!IS_WIFI_CONNECTED()) {
    Serial.println("📶 No WiFi - cannot sync cart");
    return;
  }
  
  HTTPClient http;
  http.begin(FIREBASE_BASE_URL + "/getCartContents");
  http.addHeader("Content-Type", "application/json");
  http.setTimeout(HTTP_TIMEOUT);
  
  StaticJsonDocument<200> doc;
  doc["cartId"] = cartId;
  
  String jsonString;
  serializeJson(doc, jsonString);
  
  int httpResponseCode = http.POST(jsonString);
  
  if (httpResponseCode == 200) {
    String response = http.getString();
    
    StaticJsonDocument<2048> responseDoc;
    DeserializationError error = deserializeJson(responseDoc, response);
    
    if (!error && responseDoc["success"]) {
      JsonObject cart = responseDoc["cart"];
      JsonArray items = cart["items"];
      
      // Clear and update cart items
      cartItems.clear();
      
      for (JsonObject item : items) {
        String rfidTag = item["rfidTag"];
        ItemInfo itemInfo;
        itemInfo.rfidTag = rfidTag;
        itemInfo.name = item["name"];
        itemInfo.price = item["price"];
        itemInfo.quantity = item["quantity"];
        itemInfo.inCart = true;
        itemInfo.lastSeen = millis();
        
        cartItems[rfidTag] = itemInfo;
      }
      
      JsonObject syncStatus = cart["syncStatus"];
      bool isSynced = syncStatus["isSynced"];
      lastSyncTime = millis();
      
      Serial.println("🔄 Cart synced - Items: " + String(items.size()) + 
                    ", Total: $" + String(cart["total"].as<float>(), 2) + 
                    ", Sync: " + String(isSynced ? "OK" : "OUT_OF_SYNC"));
      
    }
  } else if (httpResponseCode == 404) {
    Serial.println("🛒 New cart - will be created on first item add");
  } else {
    Serial.println("🌐 HTTP Error syncing: " + String(httpResponseCode));
  }
  
  http.end();
}

void cleanupOldEntries(unsigned long currentTime) {
  // Clean up old physical items
  for (auto it = physicalItems.begin(); it != physicalItems.end();) {
    if (currentTime - it->second.lastSeen > PRESENCE_TIMEOUT) {
      it = physicalItems.erase(it);
    } else {
      ++it;
    }
  }
  
  // Clean up recently processed set
  if (recentlyProcessed.size() > TAG_HISTORY_SIZE) {
    recentlyProcessed.clear();
  }
}

void handleManualSync() {
  Serial.println("🔄 Manual sync triggered");
  syncCartContents();
  beep(1);
}

void handleCartReset() {
  Serial.println("🔄 Cart reset triggered");
  physicalItems.clear();
  cartItems.clear();
  recentlyProcessed.clear();
  syncCartContents();
  beep(2);
}

void updateStatusLEDs() {
  // Power LED - always on when system is running
  digitalWrite(LED_POWER_PIN, HIGH);
  
  // WiFi/Sync LED
  if (IS_WIFI_CONNECTED()) {
    unsigned long timeSinceSync = millis() - lastSyncTime;
    if (timeSinceSync < CART_SYNC_INTERVAL * 2) {
      digitalWrite(LED_SYNC_PIN, HIGH);
    } else {
      // Blink if sync is overdue
      digitalWrite(LED_SYNC_PIN, (millis() / LED_BLINK_SLOW_PERIOD) % 2);
    }
  } else {
    digitalWrite(LED_SYNC_PIN, LOW);
  }
  
  // Error LED
  if (!IS_WIFI_CONNECTED() || !mfrc522.PCD_PerformSelfTest()) {
    digitalWrite(LED_ERROR_PIN, (millis() / LED_BLINK_FAST_PERIOD) % 2);
  } else {
    digitalWrite(LED_ERROR_PIN, LOW);
  }
}

void printDebugInfo() {
  Serial.println("==================== DEBUG INFO ====================");
  Serial.println("Cart ID: " + cartId);
  Serial.println("WiFi: " + String(IS_WIFI_CONNECTED() ? "Connected" : "Disconnected"));
  Serial.println("Uptime: " + String(UPTIME_MS() / 1000) + " seconds");
  Serial.println("Physical Items: " + String(physicalItems.size()));
  Serial.println("Cart Items: " + String(cartItems.size()));
  Serial.println("Recently Processed: " + String(recentlyProcessed.size()));
  
  if (cartItems.size() > 0) {
    Serial.println("Cart Contents:");
    float total = 0;
    for (auto& pair : cartItems) {
      ItemInfo& item = pair.second;
      float itemTotal = item.price * item.quantity;
      total += itemTotal;
      Serial.println("  - " + item.name + " x" + String(item.quantity) + 
                    " = $" + String(itemTotal, 2));
    }
    Serial.println("  Total: $" + String(total, 2));
  }
  
  Serial.println("====================================================");
}

void beep(int count) {
  for (int i = 0; i < count; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(BEEP_SUCCESS_DURATION);
    digitalWrite(BUZZER_PIN, LOW);
    if (i < count - 1) {
      delay(BEEP_INTERVAL);
    }
  }
}
