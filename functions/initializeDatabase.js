const admin = require('firebase-admin');

// Initialize Firebase Admin
admin.initializeApp();
const db = admin.firestore();

/**
 * Initialize database with sample data
 */
async function initializeDatabase() {
  try {
    console.log('🚀 Initializing Smart Shopping Cart Database...');

    // Sample items with updated structure (Item_ID, Item_Name, Price, Quantity)
    const sampleItems = [
      {
        Item_ID: 'item_001',
        Item_Name: 'Organic Bananas',
        Price: 349.00,
        Quantity: 150, // Available quantity in stock
        rfidTag: 'RF001234567890',
        category: 'Fruits',
        barcode: '1234567890123',
        description: 'Fresh organic bananas from local farms',
        status: 'active',
        location: 'Aisle 3',
        managedBy: 'admin_001', // Relationship to Admin
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Item_ID: 'item_002',
        Item_Name: 'Whole Wheat Bread',
        Price: 499.00,
        Quantity: 45,
        rfidTag: 'RF001234567891',
        category: 'Bakery',
        barcode: '1234567890124',
        description: 'Fresh whole wheat bread',
        status: 'active',
        location: 'Bakery Section',
        managedBy: 'admin_001',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Item_ID: 'item_003',
        Item_Name: 'Whole Milk (1L)',
        Price: 349.00,
        Quantity: 45,
        rfidTag: 'RF001234567892',
        category: 'Dairy',
        barcode: '1234567890125',
        description: 'Fresh whole milk',
        status: 'active',
        location: 'Dairy Section',
        managedBy: 'admin_001',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Item_ID: 'item_004',
        Item_Name: 'Greek Yogurt',
        Price: 549.00,
        Quantity: 0,
        rfidTag: 'RF001234567893',
        category: 'Dairy',
        barcode: '1234567890126',
        description: 'Creamy Greek yogurt',
        status: 'out_of_stock',
        location: 'Dairy Section',
        managedBy: 'admin_001',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Item_ID: 'item_005',
        Item_Name: 'Basmati Rice 5kg',
        Price: 1850.00,
        Quantity: 25,
        rfidTag: 'RF001234567894',
        category: 'Grains',
        barcode: '1234567890127',
        description: 'Premium basmati rice',
        status: 'active',
        location: 'Aisle 5',
        managedBy: 'admin_001',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Item_ID: 'item_006',
        Item_Name: 'Ceylon Tea 200g',
        Price: 450.00,
        Quantity: 60,
        rfidTag: 'RF001234567895',
        category: 'Beverages',
        barcode: '1234567890128',
        description: 'Premium Ceylon black tea',
        status: 'active',
        location: 'Aisle 2',
        managedBy: 'admin_001',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Item_ID: 'item_007',
        Item_Name: 'Coconut Oil 500ml',
        Price: 680.00,
        Quantity: 30,
        rfidTag: 'RF001234567896',
        category: 'Cooking',
        barcode: '1234567890129',
        description: 'Pure coconut oil',
        status: 'active',
        location: 'Aisle 4',
        managedBy: 'admin_001',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Item_ID: 'item_008',
        Item_Name: 'Red Rice 2kg',
        Price: 890.00,
        Quantity: 23,
        rfidTag: 'RF001234567897',
        category: 'Grains',
        barcode: '1234567890130',
        description: 'Nutritious red rice',
        status: 'low_stock',
        location: 'Aisle 5',
        managedBy: 'admin_001',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      }
    ];

    // Add items to Firestore
    const batch = db.batch();
    
    for (const item of sampleItems) {
      const itemRef = db.collection('items').doc(item.Item_ID);
      batch.set(itemRef, item);
    }

    await batch.commit();
    console.log('✅ Sample items added successfully');

    // Create sample users (Base User table with inheritance support)
    const sampleUsers = [
      {
        User_ID: 'user_0771238434',
        Email: 'nuwan.perera@gmail.com',
        Phone_No: '0771238434',
        Name: 'Nuwan Perera',
        userType: 'Customer', // Inheritance: Customer subtype
        status: 'active',
        createdAt: admin.firestore.FieldValue.serverTimestamp(),
        lastSeen: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        User_ID: 'user_0771234567',
        Email: 'sachini.fernando@gmail.com',
        Phone_No: '0771234567',
        Name: 'Sachini Fernando',
        userType: 'Customer', // Inheritance: Customer subtype
        status: 'active',
        createdAt: admin.firestore.FieldValue.serverTimestamp(),
        lastSeen: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        User_ID: 'user_0763456789',
        Email: 'kasun.rajapaksa@yahoo.com',
        Phone_No: '0763456789',
        Name: 'Kasun Rajapaksa',
        userType: 'Customer', // Inheritance: Customer subtype
        status: 'inactive',
        lastSeen: new Date(Date.now() - 86400000), // 1 day ago
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        User_ID: 'admin_001',
        Email: 'admin@smartmart.lk',
        Phone_No: '0112345678',
        Name: 'System Administrator',
        userType: 'Admin', // Inheritance: Admin subtype
        status: 'active',
        adminLevel: 'super',
        createdAt: admin.firestore.FieldValue.serverTimestamp(),
        lastSeen: admin.firestore.FieldValue.serverTimestamp()
      }
    ];

    // Add users to Firestore
    for (const user of sampleUsers) {
      await db.collection('users').doc(user.User_ID).set(user);
    }
    console.log('✅ Sample users added successfully');

    // Create Customer-specific data (subtype of User)
    const customerData = [
      {
        User_ID: 'user_0771238434',
        totalPurchases: 45,
        totalSpent: 23405.00,
        loyaltyPoints: 234,
        preferredPaymentMethod: 'credit_card',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        User_ID: 'user_0771234567',
        totalPurchases: 67,
        totalSpent: 45678.90,
        loyaltyPoints: 456,
        preferredPaymentMethod: 'mobile_pay',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        User_ID: 'user_0763456789',
        totalPurchases: 23,
        totalSpent: 12346.70,
        loyaltyPoints: 123,
        preferredPaymentMethod: 'cash',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      }
    ];

    // Add customer data to Firestore
    for (const customer of customerData) {
      await db.collection('customers').doc(customer.User_ID).set(customer);
    }
    console.log('✅ Customer data added successfully');

    // Create demo carts (updated structure)
    const demoCarts = [
      {
        Cart_ID: 'CART-001',
        Status: 'Unlock', // Lock/Unlock status as specified
        User_ID: 'user_0771238434', // Relationship to User
        items: [
          {
            Item_ID: 'item_001',
            Item_Name: 'Organic Bananas',
            Price: 349.00,
            Quantity: 2,
            rfidTag: 'RF001234567890',
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          },
          {
            Item_ID: 'item_002',
            Item_Name: 'Whole Wheat Bread',
            Price: 499.00,
            Quantity: 1,
            rfidTag: 'RF001234567891',
            automated: false,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        total: 1197.00,
        location: 'Aisle 3',
        lastActivity: admin.firestore.FieldValue.serverTimestamp(),
        lastSync: admin.firestore.FieldValue.serverTimestamp(),
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Cart_ID: 'CART-002',
        Status: 'Lock', // Locked for checkout
        User_ID: 'user_0771234567',
        items: [
          {
            Item_ID: 'item_003',
            Item_Name: 'Whole Milk (1L)',
            Price: 349.00,
            Quantity: 2,
            rfidTag: 'RF001234567892',
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          },
          {
            Item_ID: 'item_005',
            Item_Name: 'Basmati Rice 5kg',
            Price: 1850.00,
            Quantity: 1,
            rfidTag: 'RF001234567894',
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        total: 2548.00,
        location: 'Checkout Lane 2',
        lastActivity: admin.firestore.FieldValue.serverTimestamp(),
        lastSync: admin.firestore.FieldValue.serverTimestamp(),
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Cart_ID: 'CART-003',
        Status: 'Unlock',
        User_ID: 'user_0763456789',
        items: [
          {
            Item_ID: 'item_006',
            Item_Name: 'Ceylon Tea 200g',
            Price: 450.00,
            Quantity: 1,
            rfidTag: 'RF001234567895',
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        total: 450.00,
        location: 'Aisle 7',
        lastActivity: new Date(Date.now() - 7200000), // 2 hours ago
        lastSync: admin.firestore.FieldValue.serverTimestamp(),
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      }
    ];

    // Add carts to Firestore
    for (const cart of demoCarts) {
      await db.collection('carts').doc(cart.Cart_ID).set(cart);
    }
    console.log('✅ Demo carts created successfully');

    // Create sample Transaction_Reports (Transaction_ID, Amount, Transaction_time)
    const sampleTransactionReports = [
      {
        Transaction_ID: 'TXN-001',
        Amount: 1197.00,
        Transaction_time: admin.firestore.FieldValue.serverTimestamp(),
        Cart_ID: 'CART-001', // Relationship to Cart
        User_ID: 'user_0771238434', // Relationship to User
        items: demoCarts[0].items,
        paymentMethod: 'credit_card',
        status: 'completed',
        paymentVerifiedAt: admin.firestore.FieldValue.serverTimestamp(),
        paymentVerificationCode: 'CC_PAID_001',
        receiptSent: true,
        receiptMethod: 'email',
        receiptDestination: 'nuwan.perera@gmail.com',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Transaction_ID: 'TXN-002',
        Amount: 2548.00,
        Transaction_time: admin.firestore.FieldValue.serverTimestamp(),
        Cart_ID: 'CART-002',
        User_ID: 'user_0771234567',
        items: demoCarts[1].items,
        paymentMethod: 'mobile_pay',
        status: 'completed',
        paymentVerifiedAt: admin.firestore.FieldValue.serverTimestamp(),
        paymentVerificationCode: 'MP_PAID_002',
        receiptSent: true,
        receiptMethod: 'email',
        receiptDestination: 'sachini.fernando@gmail.com',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Transaction_ID: 'TXN-003',
        Amount: 680.00,
        Transaction_time: admin.firestore.FieldValue.serverTimestamp(),
        Cart_ID: 'CART-003',
        User_ID: 'user_0763456789',
        items: [
          {
            Item_ID: 'item_007',
            Item_Name: 'Coconut Oil 500ml',
            Price: 680.00,
            Quantity: 1,
            rfidTag: 'RF001234567896',
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        paymentMethod: 'qr_code',
        status: 'pending',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        Transaction_ID: 'TXN-004',
        Amount: 890.00,
        Transaction_time: admin.firestore.FieldValue.serverTimestamp(),
        Cart_ID: 'CART-004', // New cart for this transaction
        User_ID: 'user_0771238434',
        items: [
          {
            Item_ID: 'item_008',
            Item_Name: 'Red Rice 2kg',
            Price: 890.00,
            Quantity: 1,
            rfidTag: 'RF001234567897',
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        paymentMethod: 'credit_card',
        status: 'failed',
        failureReason: 'Insufficient funds',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      }
    ];

    // Add Transaction_Reports to Firestore
    for (const transactionReport of sampleTransactionReports) {
      await db.collection('transaction_reports').doc(transactionReport.Transaction_ID).set(transactionReport);
    }
    console.log('✅ Sample Transaction_Reports created successfully');

    // Create admin configuration
    const adminConfig = {
      settings: {
        maxItemsPerCart: 50,
        sessionTimeout: 1800000, // 30 minutes
        syncInterval: 30000, // 30 seconds
        rfidScanInterval: 1000, // 1 second
        debounceTime: 2000, // 2 seconds
        autoRemoveThreshold: 5000, // 5 seconds
        currency: 'LKR',
        currencySymbol: 'Rs.',
        storeName: 'SmartMart Downtown',
        storeId: 'STORE-001',
        timezone: 'Asia/Colombo'
      },
      lastUpdated: admin.firestore.FieldValue.serverTimestamp()
    };

    await db.collection('admin').doc('config').set(adminConfig);
    console.log('✅ Admin configuration created successfully');

    console.log('\n🎉 Database initialization completed!');
    console.log(`📊 Created ${sampleItems.length} items`);
    console.log(`👥 Created ${sampleUsers.length} users`);
    console.log(`👤 Created ${customerData.length} customers`);
    console.log(`🛒 Created ${demoCarts.length} demo carts`);
    console.log(`💳 Created ${sampleTransactionReports.length} transaction reports`);
    console.log('⚙️  Created admin configuration');
    console.log('\n🏪 Store: SmartMart Downtown (Sri Lanka)');
    console.log('💰 Currency: Sri Lankan Rupees (Rs.)');
    
  } catch (error) {
    console.error('❌ Error initializing database:', error);
    throw error;
  }
}

/**
 * Clear all collections
 */
async function clearDatabase() {
  try {
    console.log('🧹 Clearing database...');
    
    const collections = ['items', 'carts', 'transaction_reports', 'users', 'customers', 'admin'];
    
    for (const collectionName of collections) {
      const snapshot = await db.collection(collectionName).get();
      const batch = db.batch();
      
      snapshot.docs.forEach(doc => {
        batch.delete(doc.ref);
      });
      
      if (!snapshot.empty) {
        await batch.commit();
        console.log(`✅ Cleared ${collectionName} collection (${snapshot.docs.length} docs)`);
      }
    }
    
    console.log('🧹 Database cleared successfully');
  } catch (error) {
    console.error('❌ Error clearing database:', error);
    throw error;
  }
}

// Command line interface
if (require.main === module) {
  const command = process.argv[2];
  
  switch (command) {
    case 'init':
      initializeDatabase()
        .then(() => process.exit(0))
        .catch(() => process.exit(1));
      break;
    case 'clear':
      clearDatabase()
        .then(() => process.exit(0))
        .catch(() => process.exit(1));
      break;
    case 'reset':
      clearDatabase()
        .then(() => initializeDatabase())
        .then(() => process.exit(0))
        .catch(() => process.exit(1));
      break;
    default:
      console.log('Usage:');
      console.log('  node initializeDatabase.js init  - Initialize with sample data');
      console.log('  node initializeDatabase.js clear - Clear all data');
      console.log('  node initializeDatabase.js reset - Clear and reinitialize');
      process.exit(1);
  }
}

module.exports = { initializeDatabase, clearDatabase };
