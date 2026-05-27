#include "OnlineShopSystem.h"
#include <iostream>
#include <limits>

using namespace std;

OnlineShopSystem::OnlineShopSystem() {
    // Seed with a few products for demo
    products.push_back(Product(1, "Laptop", 1500.0, 5));
    products.push_back(Product(2, "Smartphone", 800.0, 10));
    products.push_back(Product(3, "Headphones", 150.0, 20));
}

int OnlineShopSystem::findProductIndexById(int productId) {
    for (int i = 0; i < (int)products.size(); i++) {
        if (products[i].getId() == productId) return i;
    }
    return -1;
}

int OnlineShopSystem::generateProductId() {
    return (int)products.size() + 1;
}

// ===== Admin operations =====

void OnlineShopSystem::adminAddProduct() {
    string name;
    double price;
    int stock;

    cout << "Enter product name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);
    cout << "Enter price: ";
    cin >> price;
    cout << "Enter stock quantity: ";
    cin >> stock;

    if (price <= 0 || stock < 0) {
        cout << "Invalid price or stock.\n";
        return;
    }

    int id = generateProductId();
    products.push_back(Product(id, name, price, stock));

    cout << "Product added with ID: " << id << "\n";
}

void OnlineShopSystem::adminViewProducts() {
    if (products.empty()) {
        cout << "No products available.\n";
        return;
    }
    cout << "=== Product List ===\n";
    for (int i = 0; i < (int)products.size(); i++) {
        cout << "------------------------\n";
        products[i].display();
    }
}

void OnlineShopSystem::adminUpdateProductStock() {
    int productId, newStock;
    cout << "Enter Product ID to update stock: ";
    cin >> productId;

    int index = findProductIndexById(productId);
    if (index == -1) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Enter new stock quantity: ";
    cin >> newStock;
    if (newStock < 0) {
        cout << "Stock cannot be negative.\n";
        return;
    }

    products[index].setStockQuantity(newStock);
    cout << "Stock updated.\n";
}

void OnlineShopSystem::adminUpdateProductPrice() {
    int productId;
    double newPrice;
    cout << "Enter Product ID to update price: ";
    cin >> productId;

    int index = findProductIndexById(productId);
    if (index == -1) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Enter new price: ";
    cin >> newPrice;
    if (newPrice <= 0) {
        cout << "Price must be positive.\n";
        return;
    }

    products[index].setPrice(newPrice);
    cout << "Price updated.\n";
}

void OnlineShopSystem::adminMenu() {
    int choice;
    do {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add Product\n";
        cout << "2. View Products\n";
        cout << "3. Update Product Stock\n";
        cout << "4. Update Product Price\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: adminAddProduct(); break;
            case 2: adminViewProducts(); break;
            case 3: adminUpdateProductStock(); break;
            case 4: adminUpdateProductPrice(); break;
            case 0: cout << "Returning to main menu...\n"; break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

// ===== Customer operations =====

void OnlineShopSystem::customerViewProducts() {
    adminViewProducts();
}

void OnlineShopSystem::customerAddToCart() {
    if (products.empty()) {
        cout << "No products available.\n";
        return;
    }

    int productId, quantity;
    cout << "Enter Product ID to add to cart: ";
    cin >> productId;
    int index = findProductIndexById(productId);

    if (index == -1) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Enter quantity: ";
    cin >> quantity;
    if (quantity <= 0) {
        cout << "Quantity must be positive.\n";
        return;
    }

    if (quantity > products[index].getStockQuantity()) {
        cout << "Not enough stock. Available: " << products[index].getStockQuantity() << "\n";
        return;
    }

    // Reduce stock in shop and add to cart
    products[index].setStockQuantity(products[index].getStockQuantity() - quantity);
    cart.addItem(products[index], quantity);
}

void OnlineShopSystem::customerRemoveFromCart() {
    int productId;
    cout << "Enter Product ID to remove from cart: ";
    cin >> productId;

    // Before removing, restore stock to shop
    // Find item in cart
    // We will scan cart items indirectly: call viewCart manually then remove.
    // For simplicity, we just remove without restoring stock in this minimal version,
    // or you can enhance it to restore.

    cart.removeItem(productId);
}

void OnlineShopSystem::customerUpdateCartQuantity() {
    int productId, newQty;
    cout << "Enter Product ID to update quantity in cart: ";
    cin >> productId;
    cout << "Enter new quantity: ";
    cin >> newQty;
    cart.updateQuantity(productId, newQty);
}

void OnlineShopSystem::customerViewCart() {
    cart.viewCart();
}

void OnlineShopSystem::customerCheckout() {
    if (cart.isEmpty()) {
        cout << "Cart is empty. Nothing to checkout.\n";
        return;
    }
    double total = cart.calculateTotal();
    cout << "=== Checkout ===\n";
    cart.viewCart();
    cout << "Confirm purchase? (1 = Yes, 0 = No): ";
    int confirm;
    cin >> confirm;
    if (confirm == 1) {
        cout << "Purchase successful! Total paid: " << total << "\n";
        cart.clearCart();
    } else {
        cout << "Checkout cancelled.\n";
    }
}

void OnlineShopSystem::customerMenu() {
    int choice;
    do {
        cout << "\n--- Customer Menu ---\n";
        cout << "1. View Products\n";
        cout << "2. Add to Cart\n";
        cout << "3. Remove from Cart\n";
        cout << "4. Update Cart Quantity\n";
        cout << "5. View Cart\n";
        cout << "6. Checkout\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: customerViewProducts(); break;
            case 2: customerAddToCart(); break;
            case 3: customerRemoveFromCart(); break;
            case 4: customerUpdateCartQuantity(); break;
            case 5: customerViewCart(); break;
            case 6: customerCheckout(); break;
            case 0: cout << "Returning to main menu...\n"; break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

// ===== Main run =====

void OnlineShopSystem::run() {
    int choice;
    do {
        cout << "\n=== Online Shopping System ===\n";
        cout << "1. Customer\n";
        cout << "2. Admin\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: customerMenu(); break;
            case 2: adminMenu(); break;
            case 0: cout << "Exiting system...\n"; break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 0);
}
