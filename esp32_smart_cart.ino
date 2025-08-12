#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <MFRC522.h>
#include <map>
#include <set>

// Hardware Configuration
#define RST_PIN         22    // Configurable, see typical pin layout above
#define SS_PIN          21    // Configurable, see typical pin layout above
#define LED_PIN         2     // Built-in LED
#define BUZZER_PIN      4     // Buzzer pin
#define BUTTON_PIN      0     // Boot button for manual operations

// RFID Configuration
#define RFID_SCAN_INTERVAL    1000    // Scan every 1 second
#define RFID_DEBOUNCE_TIME    2000    // 2 second debounce
#define AUTO_REMOVE_THRESHOLD 5000    // 5 seconds threshold for auto-remove
#define MAX_RFID_RETRIES      3       // Max retries for RFID operations

// WiFi Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Firebase Configuration
const String FIREBASE_PROJECT_ID = "your-project-id";
const String FIREBASE_REGION = "us-central1";
const String FIREBASE_BASE_URL = "https://" + FIREBASE_REGION + "-" + FIREBASE_PROJECT_ID + ".cloudfunctions.net";

// Cart Configuration
String cartId = "cart_esp32_" + String(ESP.getEfuseMac(), HEX);
unsigned long lastSyncTime = 0;
const unsigned long SYNC_INTERVAL = 30000; // 30 seconds

// RFID Setup
MFRC522 mfrc522(SS_PIN, RST_PIN);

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
std::set<String> recentlyProcessed;       // Recently processed RFID tags

// Timing variables
unsigned long lastRFIDScan = 0;
unsigned long lastCartSync = 0;
unsigned long lastDebugPrint = 0;

void setup() {
  Serial.begin(115200);
  
  // Initialize pins
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  // Initialize SPI and RFID
  SPI.begin();
  mfrc522.PCD_Init();
  
  // Connect to WiFi
  connectToWiFi();
  
  // Initialize cart
  Serial.println("Smart Shopping Cart System Started");
  Serial.println("Cart ID: " + cartId);
  
  // Initial cart sync
  syncCartContents();
  
  // Startup beep
  beep(2);
}

void loop() {
  unsigned long currentTime = millis();
  
  // Scan for RFID tags
  if (currentTime - lastRFIDScan >= RFID_SCAN_INTERVAL) {
    scanRFIDTags();
    lastRFIDScan = currentTime;
  }
  
  // Process physical vs digital cart differences
  processCartDifferences();
  
  // Sync cart contents periodically
  if (currentTime - lastCartSync >= SYNC_INTERVAL) {
    syncCartContents();
    lastCartSync = currentTime;
  }
  
  // Clean up old entries
  cleanupOldEntries(currentTime);
  
  // Debug output every 10 seconds
  if (currentTime - lastDebugPrint >= 10000) {
    printDebugInfo();
    lastDebugPrint = currentTime;
  }
  
  // Handle manual button press (for testing)
  if (digitalRead(BUTTON_PIN) == LOW) {
    handleManualOperation();
    delay(1000); // Debounce
  }
  
  delay(100);
}

void connectToWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("WiFi connected!");
    Serial.println("IP address: " + WiFi.localIP().toString());
    digitalWrite(LED_PIN, HIGH);
  } else {
    Serial.println();
    Serial.println("WiFi connection failed!");
    // Continue anyway for offline testing
  }
}

void scanRFIDTags() {
  // Look for new cards
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }
  
  // Get RFID tag
  String rfidTag = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    rfidTag += String(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    rfidTag += String(mfrc522.uid.uidByte[i], HEX);
  }
  rfidTag.toUpperCase();
  
  // Add RF prefix to match database format
  rfidTag = "RF" + rfidTag;
  
  Serial.println("RFID Detected: " + rfidTag);
  
  // Update physical items tracking
  updatePhysicalItem(rfidTag);
  
  // Halt PICC and stop encryption
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

void updatePhysicalItem(String rfidTag) {
  unsigned long currentTime = millis();
  
  // Skip if recently processed
  if (recentlyProcessed.count(rfidTag) > 0) {
    return;
  }
  
  // Get item info from Firebase if not cached
  if (physicalItems.find(rfidTag) == physicalItems.end()) {
    ItemInfo itemInfo = getItemByRFID(rfidTag);
    if (itemInfo.rfidTag != "") {
      physicalItems[rfidTag] = itemInfo;
    } else {
      Serial.println("Unknown item: " + rfidTag);
      beep(3); // Error beep
      return;
    }
  }
  
  // Update last seen time
  physicalItems[rfidTag].lastSeen = currentTime;
  
  // Add to recently processed to avoid immediate re-processing
  recentlyProcessed.insert(rfidTag);
  
  Serial.println("Physical item updated: " + physicalItems[rfidTag].name);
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
    
    if (!inDigitalCart) {
      // Add item to cart
      if (addItemToCart(rfidTag)) {
        Serial.println("Auto-added: " + physicalItem.name);
        beep(1); // Success beep
      }
    }
  }
  
  // Check for items to remove (in cart but not physically present)
  for (auto& pair : cartItems) {
    String rfidTag = pair.first;
    ItemInfo& cartItem = pair.second;
    
    bool physicallyPresent = false;
    
    // Check if physically present and recent
    if (physicalItems.find(rfidTag) != physicalItems.end()) {
      unsigned long timeSinceLastSeen = currentTime - physicalItems[rfidTag].lastSeen;
      physicallyPresent = (timeSinceLastSeen <= AUTO_REMOVE_THRESHOLD);
    }
    
    if (!physicallyPresent) {
      // Remove item from cart
      if (removeItemFromCart(rfidTag)) {
        Serial.println("Auto-removed: " + cartItem.name);
        beep(2); // Removal beep
      }
    }
  }
}

ItemInfo getItemByRFID(String rfidTag) {
  ItemInfo itemInfo;
  itemInfo.rfidTag = "";
  
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected - cannot fetch item info");
    return itemInfo;
  }
  
  HTTPClient http;
  http.begin(FIREBASE_BASE_URL + "/getItemByRFID");
  http.addHeader("Content-Type", "application/json");
  
  // Create JSON payload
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
      
      Serial.println("Item fetched: " + itemInfo.name + " ($" + String(itemInfo.price, 2) + ")");
    } else {
      Serial.println("Error parsing item response");
    }
  } else {
    Serial.println("HTTP Error: " + String(httpResponseCode));
  }
  
  http.end();
  return itemInfo;
}

bool addItemToCart(String rfidTag) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected - cannot add item to cart");
    return false;
  }
  
  HTTPClient http;
  http.begin(FIREBASE_BASE_URL + "/addItemToCart");
  http.addHeader("Content-Type", "application/json");
  
  // Create JSON payload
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
    } else {
      Serial.println("Error adding item to cart: " + String(responseDoc["error"].as<const char*>()));
    }
  } else {
    Serial.println("HTTP Error adding item: " + String(httpResponseCode));
  }
  
  http.end();
  return success;
}

bool removeItemFromCart(String rfidTag) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected - cannot remove item from cart");
    return false;
  }
  
  HTTPClient http;
  http.begin(FIREBASE_BASE_URL + "/removeItemFromCart");
  http.addHeader("Content-Type", "application/json");
  
  // Create JSON payload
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
      
      // Update local cart items
      cartItems.erase(rfidTag);
    } else {
      Serial.println("Error removing item from cart: " + String(responseDoc["error"].as<const char*>()));
    }
  } else {
    Serial.println("HTTP Error removing item: " + String(httpResponseCode));
  }
  
  http.end();
  return success;
}

void syncCartContents() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected - cannot sync cart");
    return;
  }
  
  HTTPClient http;
  http.begin(FIREBASE_BASE_URL + "/getCartContents");
  http.addHeader("Content-Type", "application/json");
  
  // Create JSON payload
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
      
      // Clear current cart items
      cartItems.clear();
      
      // Update cart items from server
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
      
      // Update sync status
      JsonObject syncStatus = cart["syncStatus"];
      bool isSynced = syncStatus["isSynced"];
      lastSyncTime = millis();
      
      Serial.println("Cart synced - Items: " + String(items.size()) + ", Total: $" + String(cart["total"].as<float>(), 2));
      Serial.println("Sync Status: " + String(isSynced ? "OK" : "OUT_OF_SYNC"));
      
    } else {
      Serial.println("Error syncing cart contents");
    }
  } else if (httpResponseCode == 404) {
    // Cart doesn't exist yet - this is normal for new carts
    Serial.println("Cart not found - will be created on first item add");
  } else {
    Serial.println("HTTP Error syncing cart: " + String(httpResponseCode));
  }
  
  http.end();
}

void cleanupOldEntries(unsigned long currentTime) {
  // Clean up old physical items
  for (auto it = physicalItems.begin(); it != physicalItems.end();) {
    if (currentTime - it->second.lastSeen > AUTO_REMOVE_THRESHOLD * 2) {
      Serial.println("Cleaning up old physical item: " + it->second.name);
      it = physicalItems.erase(it);
    } else {
      ++it;
    }
  }
  
  // Clean up recently processed set
  if (recentlyProcessed.size() > 10) {
    recentlyProcessed.clear();
  }
}

void printDebugInfo() {
  Serial.println("=== DEBUG INFO ===");
  Serial.println("Cart ID: " + cartId);
  Serial.println("WiFi Status: " + String(WiFi.status() == WL_CONNECTED ? "Connected" : "Disconnected"));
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
      Serial.println("  - " + item.name + " x" + String(item.quantity) + " = $" + String(itemTotal, 2));
    }
    Serial.println("  Total: $" + String(total, 2));
  }
  
  Serial.println("==================");
}

void handleManualOperation() {
  Serial.println("Manual operation triggered");
  
  // Force cart sync
  syncCartContents();
  
  // Beep to indicate operation
  beep(1);
}

void beep(int count) {
  for (int i = 0; i < count; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    if (i < count - 1) {
      delay(100);
    }
  }
}

// Additional utility functions for cart status checking
bool getCartSyncStatus() {
  if (WiFi.status() != WL_CONNECTED) {
    return false;
  }
  
  HTTPClient http;
  http.begin(FIREBASE_BASE_URL + "/getCartSyncStatus");
  http.addHeader("Content-Type", "application/json");
  
  StaticJsonDocument<200> doc;
  doc["cartId"] = cartId;
  
  String jsonString;
  serializeJson(doc, jsonString);
  
  int httpResponseCode = http.POST(jsonString);
  bool isSynced = false;
  
  if (httpResponseCode == 200) {
    String response = http.getString();
    
    StaticJsonDocument<512> responseDoc;
    DeserializationError error = deserializeJson(responseDoc, response);
    
    if (!error && responseDoc["success"]) {
      JsonObject syncStatus = responseDoc["syncStatus"];
      isSynced = syncStatus["isSynced"];
      
      Serial.println("Sync Status Check - Synced: " + String(isSynced ? "YES" : "NO"));
      Serial.println("Item Count: " + String(syncStatus["itemCount"].as<int>()));
    }
  }
  
  http.end();
  return isSynced;
}
