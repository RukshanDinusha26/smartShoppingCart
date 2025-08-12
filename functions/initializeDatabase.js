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

    // Sample items with RFID tags (Sri Lankan pricing)
    const sampleItems = [
      {
        id: 'item_001',
        rfidTag: 'RF001234567890',
        name: 'Organic Bananas',
        price: 349.00,
        category: 'Fruits',
        stock: 150,
        barcode: '1234567890123',
        description: 'Fresh organic bananas from local farms',
        status: 'active',
        location: 'Aisle 3',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'item_002',
        rfidTag: 'RF001234567891',
        name: 'Whole Wheat Bread',
        price: 499.00,
        category: 'Bakery',
        stock: 45,
        barcode: '1234567890124',
        description: 'Fresh whole wheat bread',
        status: 'active',
        location: 'Bakery Section',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'item_003',
        rfidTag: 'RF001234567892',
        name: 'Whole Milk (1L)',
        price: 349.00,
        category: 'Dairy',
        stock: 45,
        barcode: '1234567890125',
        description: 'Fresh whole milk',
        status: 'active',
        location: 'Dairy Section',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'item_004',
        rfidTag: 'RF001234567893',
        name: 'Greek Yogurt',
        price: 549.00,
        category: 'Dairy',
        stock: 0,
        barcode: '1234567890126',
        description: 'Creamy Greek yogurt',
        status: 'out_of_stock',
        location: 'Dairy Section',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'item_005',
        rfidTag: 'RF001234567894',
        name: 'Basmati Rice 5kg',
        price: 1850.00,
        category: 'Grains',
        stock: 25,
        barcode: '1234567890127',
        description: 'Premium basmati rice',
        status: 'active',
        location: 'Aisle 5',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'item_006',
        rfidTag: 'RF001234567895',
        name: 'Ceylon Tea 200g',
        price: 450.00,
        category: 'Beverages',
        stock: 60,
        barcode: '1234567890128',
        description: 'Premium Ceylon black tea',
        status: 'active',
        location: 'Aisle 2',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'item_007',
        rfidTag: 'RF001234567896',
        name: 'Coconut Oil 500ml',
        price: 680.00,
        category: 'Cooking',
        stock: 30,
        barcode: '1234567890129',
        description: 'Pure coconut oil',
        status: 'active',
        location: 'Aisle 4',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'item_008',
        rfidTag: 'RF001234567897',
        name: 'Red Rice 2kg',
        price: 890.00,
        category: 'Grains',
        stock: 23,
        barcode: '1234567890130',
        description: 'Nutritious red rice',
        status: 'low_stock',
        location: 'Aisle 5',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      }
    ];

    // Add items to Firestore
    const batch = db.batch();
    
    for (const item of sampleItems) {
      const itemRef = db.collection('items').doc(item.id);
      batch.set(itemRef, item);
    }

    await batch.commit();
    console.log('✅ Sample items added successfully');

    // Create sample users
    const sampleUsers = [
      {
        id: 'user_0771238434',
        mobileNumber: '0771238434',
        fullName: 'Nuwan Perera',
        email: 'nuwan.perera@gmail.com',
        status: 'active',
        totalPurchases: 45,
        totalSpent: 23405.00,
        lastSeen: admin.firestore.FieldValue.serverTimestamp(),
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'user_0771234567',
        mobileNumber: '0771234567',
        fullName: 'Sachini Fernando',
        email: 'sachini.fernando@gmail.com',
        status: 'active',
        totalPurchases: 67,
        totalSpent: 45678.90,
        lastSeen: admin.firestore.FieldValue.serverTimestamp(),
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'user_0763456789',
        mobileNumber: '0763456789',
        fullName: 'Kasun Rajapaksa',
        email: 'kasun.rajapaksa@yahoo.com',
        status: 'inactive',
        totalPurchases: 23,
        totalSpent: 12346.70,
        lastSeen: new Date(Date.now() - 86400000), // 1 day ago
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      }
    ];

    // Add users to Firestore
    for (const user of sampleUsers) {
      await db.collection('users').doc(user.id).set(user);
    }
    console.log('✅ Sample users added successfully');

    // Create demo carts
    const demoCarts = [
      {
        id: 'CART-001',
        userId: 'user_0771238434',
        user: {
          name: 'John Doe',
          id: 'USER-123'
        },
        items: [
          {
            itemId: 'item_001',
            rfidTag: 'RF001234567890',
            name: 'Organic Bananas',
            price: 349.00,
            quantity: 2,
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          },
          {
            itemId: 'item_002',
            rfidTag: 'RF001234567891',
            name: 'Whole Wheat Bread',
            price: 499.00,
            quantity: 1,
            automated: false,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        total: 1197.00,
        status: 'active',
        location: 'Aisle 3',
        lastActivity: admin.firestore.FieldValue.serverTimestamp(),
        lastSync: admin.firestore.FieldValue.serverTimestamp(),
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'CART-002',
        userId: 'user_0771234567',
        user: {
          name: 'Jane Smith',
          id: 'USER-124'
        },
        items: [
          {
            itemId: 'item_003',
            rfidTag: 'RF001234567892',
            name: 'Whole Milk (1L)',
            price: 349.00,
            quantity: 2,
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          },
          {
            itemId: 'item_005',
            rfidTag: 'RF001234567894',
            name: 'Basmati Rice 5kg',
            price: 1850.00,
            quantity: 1,
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        total: 2548.00,
        status: 'checkout',
        location: 'Checkout Lane 2',
        lastActivity: admin.firestore.FieldValue.serverTimestamp(),
        lastSync: admin.firestore.FieldValue.serverTimestamp(),
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'CART-003',
        userId: 'user_0763456789',
        user: {
          name: 'Mike Johnson',
          id: 'USER-125'
        },
        items: [
          {
            itemId: 'item_006',
            rfidTag: 'RF001234567895',
            name: 'Ceylon Tea 200g',
            price: 450.00,
            quantity: 1,
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        total: 450.00,
        status: 'abandoned',
        location: 'Aisle 7',
        lastActivity: new Date(Date.now() - 7200000), // 2 hours ago
        lastSync: admin.firestore.FieldValue.serverTimestamp(),
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      }
    ];

    // Add carts to Firestore
    for (const cart of demoCarts) {
      await db.collection('carts').doc(cart.id).set(cart);
    }
    console.log('✅ Demo carts created successfully');

    // Create sample transactions
    const sampleTransactions = [
      {
        id: 'TXN-001',
        cartId: 'CART-001',
        userId: 'user_0771238434',
        user: {
          name: 'John Doe',
          id: 'USER-123'
        },
        items: demoCarts[0].items,
        total: 1197.00,
        paymentMethod: 'credit_card',
        status: 'completed',
        paymentVerifiedAt: admin.firestore.FieldValue.serverTimestamp(),
        paymentVerificationCode: 'CC_PAID_001',
        receiptSent: true,
        receiptMethod: 'email',
        receiptDestination: 'john.doe@email.com',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'TXN-002',
        cartId: 'CART-002',
        userId: 'user_0771234567',
        user: {
          name: 'Jane Smith',
          id: 'USER-124'
        },
        items: demoCarts[1].items,
        total: 2548.00,
        paymentMethod: 'mobile_pay',
        status: 'completed',
        paymentVerifiedAt: admin.firestore.FieldValue.serverTimestamp(),
        paymentVerificationCode: 'MP_PAID_002',
        receiptSent: true,
        receiptMethod: 'email',
        receiptDestination: 'jane.smith@email.com',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'TXN-003',
        cartId: 'cart_pending_123',
        userId: 'user_0763456789',
        user: {
          name: 'Kasun Rajapaksa',
          id: 'USER-126'
        },
        items: [
          {
            itemId: 'item_007',
            rfidTag: 'RF001234567896',
            name: 'Coconut Oil 500ml',
            price: 680.00,
            quantity: 1,
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        total: 680.00,
        paymentMethod: 'qr_code',
        status: 'pending',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      },
      {
        id: 'TXN-004',
        cartId: 'cart_failed_456',
        userId: 'user_0771238434',
        user: {
          name: 'Nuwan Perera',
          id: 'USER-127'
        },
        items: [
          {
            itemId: 'item_008',
            rfidTag: 'RF001234567897',
            name: 'Red Rice 2kg',
            price: 890.00,
            quantity: 1,
            automated: true,
            addedAt: admin.firestore.FieldValue.serverTimestamp()
          }
        ],
        total: 890.00,
        paymentMethod: 'credit_card',
        status: 'failed',
        failureReason: 'Insufficient funds',
        createdAt: admin.firestore.FieldValue.serverTimestamp()
      }
    ];

    // Add transactions to Firestore
    for (const transaction of sampleTransactions) {
      await db.collection('transactions').doc(transaction.id).set(transaction);
    }
    console.log('✅ Sample transactions created successfully');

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
    console.log(`🛒 Created ${demoCarts.length} demo carts`);
    console.log(`💳 Created ${sampleTransactions.length} sample transactions`);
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
    
    const collections = ['items', 'carts', 'transactions', 'users', 'admin'];
    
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
