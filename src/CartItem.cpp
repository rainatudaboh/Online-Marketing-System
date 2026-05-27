#include "CartItem.h"
#include <iostream>

CartItem::CartItem() : product(), quantity(0) {}

CartItem::CartItem(const Product &product, int quantity) {
    this->product = product;
    this->quantity = quantity;
}

Product CartItem::getProduct() const {
    return product;
}

int CartItem::getQuantity() const {
    return quantity;
}

void CartItem::setQuantity(int quantity) {
    this->quantity = quantity;
}

double CartItem::getTotalPrice() const {
    return product.getPrice() * quantity;
}

void CartItem::display() const {
    std::cout << "Product: " << product.getName()
              << " | Price: " << product.getPrice()
              << " | Quantity: " << quantity
              << " | Total: " << getTotalPrice() << "\n";
}
