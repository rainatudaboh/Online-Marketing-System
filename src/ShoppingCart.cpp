#include "ShoppingCart.h"
#include <iostream>

int ShoppingCart::findItemIndexByProductId(int productId) {
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].getProduct().getId() == productId) {
            return i;
        }
    }
    return -1;
}

void ShoppingCart::addItem(const Product &product, int quantity) {
    if (quantity <= 0) {
        std::cout << "Quantity must be positive.\n";
        return;
    }

    int index = findItemIndexByProductId(product.getId());
    if (index == -1) {
        items.push_back(CartItem(product, quantity));
    } else {
        int newQty = items[index].getQuantity() + quantity;
        items[index].setQuantity(newQty);
    }
    std::cout << "Item added to cart.\n";
}

void ShoppingCart::removeItem(int productId) {
    int index = findItemIndexByProductId(productId);
    if (index == -1) {
        std::cout << "Item not found in cart.\n";
        return;
    }
    items.erase(items.begin() + index);
    std::cout << "Item removed from cart.\n";
}

void ShoppingCart::updateQuantity(int productId, int newQuantity) {
    int index = findItemIndexByProductId(productId);
    if (index == -1) {
        std::cout << "Item not found in cart.\n";
        return;
    }
    if (newQuantity <= 0) {
        std::cout << "Quantity must be positive.\n";
        return;
    }
    items[index].setQuantity(newQuantity);
    std::cout << "Quantity updated.\n";
}

void ShoppingCart::viewCart() const {
    if (items.empty()) {
        std::cout << "Cart is empty.\n";
        return;
    }
    std::cout << "=== Your Cart ===\n";
    for (int i = 0; i < (int)items.size(); i++) {
        items[i].display();
    }
    std::cout << "Total: " << calculateTotal() << "\n";
}

double ShoppingCart::calculateTotal() const {
    double total = 0.0;
    for (int i = 0; i < (int)items.size(); i++) {
        total += items[i].getTotalPrice();
    }
    return total;
}

bool ShoppingCart::isEmpty() const {
    return items.empty();
}

void ShoppingCart::clearCart() {
    items.clear();
    std::cout << "Cart cleared.\n";
}
