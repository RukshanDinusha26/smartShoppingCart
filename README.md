
## 📋 Setup Instructions

### 1. Firebase Setup

```bash
# Install Firebase CLI
npm install -g firebase-tools

# Login and initialize project
firebase login
firebase init

# Deploy Firestore rules and functions
firebase deploy --only firestore:rules
cd functions && npm install && cd ..
firebase deploy --only functions

# Initialize database with sample data (creates all collections)
cd functions
node initializeDatabase.js init

# Clear all database collections
node initializeDatabase.js clear

# Reset database (clear and reinitialize)
node initializeDatabase.js reset
```

### 2. ESP32 Setup

**Install Required Arduino Libraries:**
- WiFi (ESP32 Core)
- HTTPClient (ESP32 Core)  
- ArduinoJson (by Benoit Blanchon)
- MFRC522 (by GithubCommunity)

**Configure the sketch:**
```cpp
// Update WiFi credentials in smart_shopping_cart.ino
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Update Firebase project details
const String FIREBASE_PROJECT_ID = "your-project-id";
const String FIREBASE_REGION = "us-central1";
```

**Upload the sketch:**
1. Open `smart_shopping_cart.ino` in Arduino IDE
2. Select ESP32 board and correct port
3. Upload the sketch

### 3. Hardware Assembly

1. Connect MFRC522 RFID reader to ESP32 using SPI pins
2. Connect LEDs with appropriate resistors (220Ω recommended)
3. Connect piezo buzzer to GPIO 17
4. Connect push buttons with pull-up resistors
5. Power the system with 5V supply

## 📡 Firebase Functions API

### Core Cart Functions

#### `getItemByRFID`
Get item details by RFID tag
```json
POST /getItemByRFID
{
  "rfidTag": "RF001234567890"
}
```

#### `addItemToCart`
Add item to cart with automated detection
```json
POST /addItemToCart
{
  "cartId": "cart_esp32_abc123",
  "rfidTag": "RF001234567890",
  "quantity": 1,
  "automated": true
}
```

#### `removeItemFromCart`
Remove item from cart
```json
POST /removeItemFromCart
{
  "cartId": "cart_esp32_abc123",
  "rfidTag": "RF001234567890",
  "quantity": 1
}
```

#### `getCartContents`
Get cart contents with sync status
```json
POST /getCartContents
{
  "cartId": "cart_esp32_abc123"
}
```

#### `processCheckout`
Initiate checkout process
```json
POST /processCheckout
{
  "cartId": "cart_esp32_abc123",
  "paymentMethod": "qr_code"
}
```

#### `verifyPayment`
Verify payment and unlock cart
```json
POST /verifyPayment
{
  "transactionId": "txn_1234567890_abc",
  "paymentVerificationCode": "PAID"
}
```

### Admin Panel Functions

#### `getAllProducts`
Get all products for admin dashboard
```json
POST /getAllProducts
{
  "limit": 50,
  "offset": 0,
  "category": "Fruits",
  "status": "active"
}
```

#### `getAllCarts`
Get all carts for monitoring
```json
POST /getAllCarts
{
  "limit": 50,
  "offset": 0,
  "status": "active"
}
```

#### `getAllTransactions`
Get transaction reports history
```json
POST /getAllTransactions
{
  "limit": 50,
  "offset": 0,
  "status": "completed",
  "startDate": "2024-01-01",
  "endDate": "2024-12-31"
}

Response:
{
  "success": true,
  "transactions": [
    {
      "Transaction_ID": "TXN-001",
      "Amount": 1197.00,
      "formattedAmount": "Rs. 1,197.00",
      "Transaction_time": "timestamp",
      "Cart_ID": "CART-001",
      "User_ID": "user_0771238434",
      "status": "completed"
    }
  ],
  "total": 1
}
```

#### `getDashboardStats`
Get dashboard statistics
```json
POST /getDashboardStats
{}
```

#### `updateItemDetails`
Update item details (admin only)
```json
POST /updateItemDetails
{
  "itemId": "item_001",
  "updates": {
    "Price": 450.00,
    "Quantity": 75,
    "Item_Name": "Updated Product Name"
  },
  "adminToken": "admin123"
}
```

### Mobile App Functions

#### `verifyMobileNumber`
Check if mobile number has an existing account
```json
POST /verifyMobileNumber
{
  "mobileNumber": "0771234567"
}

Response:
{
  "success": true,
  "userExists": true/false,
  "user": {...}, // if exists
  "message": "User account found" / "No account found. Please create an account to receive receipt."
}
```

#### `createUserAccount`
Create new user account (creates both User and Customer records)
```json
POST /createUserAccount
{
  "mobileNumber": "0771234567",
  "fullName": "John Doe",
  "email": "john@example.com"
}

Response:
{
  "success": true,
  "user": {
    "User_ID": "user_0771234567",
    "Phone_No": "0771234567",
    "Name": "John Doe",
    "Email": "john@example.com",
    "userType": "Customer",
    "status": "active"
  },
  "message": "Account created successfully"
}
```

#### `processCheckout` (Updated)
Process checkout with optional receipt
```json
POST /processCheckout
{
  "cartId": "cart_esp32_abc123",
  "paymentMethod": "qr_code",
  "mobileNumber": "0771234567", // Optional - only if wants receipt
  "wantsReceipt": true // Optional - default false
}

Response:
{
  "success": true,
  "transactionId": "TXN-001",
  "qrCode": "data:image/png;base64...",
  "total": 1500.00,
  "formattedTotal": "Rs. 1,500.00",
  "isAnonymous": false,
  "receiptInfo": { // Only if mobileNumber provided
    "mobileNumber": "0771234567",
    "hasAccount": true/false,
    "needsAccountCreation": false/true
  }
}
```

#### `sendReceipt`
Send receipt via email or SMS
```json
POST /sendReceipt
{
  "transactionId": "TXN-001",
  "email": "customer@example.com",
  "mobileNumber": "0771234567",
  "method": "email"
}
```

#### `getCartSyncStatus`
Get cart synchronization status
```json
POST /getCartSyncStatus
{
  "cartId": "cart_esp32_abc123"
}
```

## ⚙️ Configuration Parameters

### RFID Settings
```cpp
#define RFID_SCAN_INTERVAL     1000    // Scan every 1 second
#define RFID_DEBOUNCE_TIME     2000    // 2 second debounce
#define AUTO_REMOVE_THRESHOLD  5000    // 5 seconds for auto-remove
```

### Network Settings
```cpp
#define CART_SYNC_INTERVAL     30000   // Sync every 30 seconds
#define HTTP_TIMEOUT           10000   // 10 second HTTP timeout
```

### Cart Limits
```cpp
#define MAX_ITEMS_PER_CART     50      // Maximum 50 items
#define SESSION_TIMEOUT        1800000 // 30 minute session timeout
```

## 🔐 Security Rules

Firestore security rules configured for:
- **Items Collection**: Public read, admin write only
- **Users Collection**: Public read/write (demo purposes)
- **Customers Collection**: User-specific access, admin read
- **Carts Collection**: Public read/write (demo purposes)
- **Transaction_Reports Collection**: User-specific access, admin read
- **Admin Collection**: Admin access only

## 📊 Database Schema

### Conceptual Database Design

The database implements a structured design with proper inheritance and relationships:

#### User (Base Table)
- **Attributes**: `Email`, `Phone_No`, `Name`
- **Inheritance**: Users can be either Customers or Admins
- **Relationships**: Users can view multiple Transaction_Reports

#### Customer (Subtype of User)
- **Inheritance**: Extends User with additional customer-specific attributes
- **Relationships**: Manage Carts, Use the system

#### Admin (Subtype of User)  
- **Inheritance**: Extends User with administrative privileges
- **Relationships**: Manage Items

#### Cart
- **Attributes**: `Cart_ID`, `Status` (Lock/Unlock)
- **Relationships**: Managed by Customers, Contains Items

#### Item
- **Attributes**: `Item_ID`, `Item_Name`, `Price`, `Quantity`
- **Relationships**: Contained in Cart, Managed by Admin

#### Transaction_Report
- **Attributes**: `Transaction_ID`, `Amount`, `Transaction_time`
- **Relationships**: Links to Users and Carts

### Database Collections

### Users Collection
```json
{
  "User_ID": "user_0771238434",
  "Email": "nuwan.perera@gmail.com",
  "Phone_No": "0771238434",
  "Name": "Nuwan Perera",
  "userType": "Customer", // "Customer" or "Admin"
  "status": "active",
  "createdAt": "timestamp",
  "lastSeen": "timestamp"
}
```

### Customers Collection (Customer Subtype)
```json
{
  "User_ID": "user_0771238434", // Reference to User
  "totalPurchases": 45,
  "totalSpent": 23405.00,
  "loyaltyPoints": 234,
  "preferredPaymentMethod": "credit_card",
  "createdAt": "timestamp"
}
```

### Items Collection
```json
{
  "Item_ID": "item_001",
  "Item_Name": "Organic Bananas",
  "Price": 349.00,
  "Quantity": 150, // Available stock
  "rfidTag": "RF001234567890",
  "category": "Fruits",
  "barcode": "1234567890123",
  "description": "Fresh organic bananas from local farms",
  "status": "active",
  "location": "Aisle 3",
  "managedBy": "admin_001", // Reference to Admin User_ID
  "createdAt": "timestamp"
}
```

### Carts Collection
```json
{
  "Cart_ID": "CART-001",
  "Status": "Unlock", // "Lock" or "Unlock"
  "User_ID": "user_0771238434", // Reference to User
  "items": [
    {
      "Item_ID": "item_001",
      "Item_Name": "Organic Bananas",
      "Price": 349.00,
      "Quantity": 2,
      "rfidTag": "RF001234567890",
      "automated": true,
      "addedAt": "timestamp"
    }
  ],
  "total": 698.00,
  "location": "Aisle 3",
  "lastActivity": "timestamp",
  "lastSync": "timestamp",
  "createdAt": "timestamp"
}
```

### Transaction_Reports Collection
```json
{
  "Transaction_ID": "TXN-001",
  "Amount": 1197.00,
  "Transaction_time": "timestamp",
  "Cart_ID": "CART-001", // Reference to Cart
  "User_ID": "user_0771238434", // Reference to User
  "items": [...], // Cart items at time of transaction
  "paymentMethod": "credit_card",
  "status": "completed",
  "paymentVerifiedAt": "timestamp",
  "paymentVerificationCode": "CC_PAID_001",
  "receiptSent": true,
  "receiptMethod": "email",
  "receiptDestination": "nuwan.perera@gmail.com",
  "createdAt": "timestamp"
}
```

## 🎯 How It Works

### Automatic Item Detection

1. **RFID Scanning**: ESP32 scans for RFID tags every 1 second
2. **Item Recognition**: Tags are looked up in Firebase database
3. **Physical Tracking**: System tracks which items are physically present
4. **Auto-Add Logic**: Items present for >1 second are automatically added
5. **Auto-Remove Logic**: Items absent for >5 seconds are automatically removed

### Cart Synchronization

1. **Local Cache**: ESP32 maintains local copy of cart contents
2. **Periodic Sync**: Cart syncs with Firebase every 30 seconds
3. **Conflict Resolution**: Physical state takes precedence over digital state
4. **Status Indicators**: LEDs show WiFi, sync, and error status

### Anonymous Shopping Flow

1. **No Login Required**: Users can shop without creating accounts
2. **Add Items**: Items are automatically detected and added to cart
3. **Anonymous Checkout**: Users can checkout without providing any details
4. **Optional Receipt**: Users can enter mobile number if they want a receipt
5. **Account Check**: System checks if mobile number has existing account
6. **Account Creation**: If no account exists, user can create one to receive receipt

### Mobile App Receipt Flow

```
User adds items to cart
         ↓
User proceeds to checkout
         ↓
App asks: "Want a receipt?" 
         ↓
    [No] → Anonymous checkout (no mobile number)
         ↓
    [Yes] → "Enter mobile number"
         ↓
System checks: verifyMobileNumber()
         ↓
[Account exists] → Receipt sent to existing email
         ↓
[No account] → "Create account to receive receipt"
         ↓
User fills form → createUserAccount() → Receipt sent
```

### Checkout Process

1. **Initiate Checkout**: Call `processCheckout` function (with optional mobile number)
2. **QR Code Generation**: System generates payment QR code
3. **Payment Processing**: External payment verification
4. **Cart Unlock**: Successful payment unlocks the cart
5. **Receipt Delivery**: If user provided mobile number and has account, receipt is sent

## 🔧 Troubleshooting

### Common Issues

**WiFi Connection Failed**
- Check SSID and password
- Ensure 2.4GHz network
- Verify signal strength

**RFID Not Reading**
- Check wiring connections
- Verify 3.3V power to MFRC522
- Test with known compatible tags

**Firebase Connection Issues**
- Verify project ID and region
- Check function deployment
- Review Firebase console logs

**Cart Sync Problems**
- Monitor serial output for errors
- Check internet connectivity
- Verify function URLs

### Debug Information

Enable debug output in serial monitor (115200 baud):
```cpp
#define DEBUG_ENABLED true
```

Debug info includes:
- WiFi connection status
- Physical items detected
- Cart contents and totals
- Sync status and timing
- System uptime

### LED Status Indicators

- **Power LED (GPIO 2)**: Always on when system running
- **RFID LED (GPIO 4)**: Blinks when scanning tags
- **Sync LED (GPIO 16)**: Solid when synced, blinks when overdue
- **Error LED (GPIO 5)**: Blinks when WiFi or RFID errors

### Audio Feedback

- **1 Beep**: Item successfully added
- **2 Beeps**: Item removed or system ready
- **3 Beeps**: Error (unknown item, connection failed)

### Database Relationships

The system implements proper database relationships as per the conceptual design:

1. **User Inheritance**:
   - `users` collection contains base user data
   - `customers` collection extends user data for customer-specific attributes
   - Admins are identified by `userType: "Admin"` in users collection

2. **Cart Management**:
   - Carts reference `User_ID` for customer association
   - Cart status (`Lock`/`Unlock`) controls access during checkout
   - Items within carts maintain structured data with `Item_ID`, `Item_Name`, `Price`, `Quantity`

3. **Transaction Tracking**:
   - `transaction_reports` link to both `User_ID` and `Cart_ID`
   - Provides complete audit trail of purchases
   - Supports both anonymous and registered user transactions

4. **Item Management**:
   - Items are managed by Admin users through `managedBy` field
   - Proper inventory tracking with `Quantity` field
   - Support for RFID-based identification

## 📈 Future Enhancements

- [ ] Mobile app for cart monitoring and management
- [ ] Weight sensors for item verification
- [ ] Barcode scanner integration as backup to RFID
- [ ] Voice command support for accessibility
- [ ] Machine learning for shopping pattern analysis
- [ ] Multi-language support for international use
- [ ] Real-time inventory management with low-stock alerts
- [ ] Advanced analytics dashboard with customer insights
- [ ] Integration with loyalty programs
- [ ] Support for promotional codes and discounts
- [ ] Multi-store deployment and management
- [ ] Enhanced security with biometric authentication

## 🛠️ Development

### File Structure
```
smart-shopping-cart/
├── firestore.rules              # Firestore security rules
├── firestore.indexes.json       # Database indexes
├── firebase.json                # Firebase configuration
├── functions/
│   ├── package.json            # Function dependencies
│   ├── index.js                # Cloud Functions
│   └── initializeDatabase.js   # Database setup
├── hardware_config.h           # Hardware definitions
├── smart_shopping_cart.ino     # ESP32 Arduino sketch
└── README.md                   # This file
```

### Required Libraries

**ESP32 Arduino:**
- WiFi
- HTTPClient
- ArduinoJson
- SPI
- MFRC522

**Firebase Functions:**
- firebase-functions
- firebase-admin
- qrcode

### Commands

**Initialize database:**
```bash
cd functions
node initializeDatabase.js init    # Create all collections with sample data
node initializeDatabase.js clear   # Clear all collections  
node initializeDatabase.js reset   # Clear and reinitialize
```

**Database Collections Created:**
- `users` - Base user table with inheritance support
- `customers` - Customer subtype with purchase history
- `items` - Product catalog with admin management
- `carts` - Shopping carts with lock/unlock status
- `transaction_reports` - Transaction history and receipts
- `admin` - System configuration

**Deploy functions:**
```bash
firebase deploy --only functions
```

**Test locally:**
```bash
firebase emulators:start
```

## 📄 License

This project is licensed under the MIT License.

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests if applicable
5. Submit a pull request

## 📞 Support

For support and questions:
- Check the troubleshooting section
- Monitor ESP32 serial output
- Review Firebase console logs
- Open an issue on GitHub

---

**⚠️ Note**: This is a demonstration system. For production use, implement proper authentication, error handling, and security measures.