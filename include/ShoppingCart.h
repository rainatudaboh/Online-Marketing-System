#ifndef SHOPPING_CART_H
#define SHOPPING_CART_H

#include <vector>
#include "CartItem.h"

class ShoppingCart {
private:
    std::vector<CartItem> items;

    int findItemIndexByProductId(int productId);

public:
    void addItem(const Product &product, int quantity);
    void removeItem(int productId);
    void updateQuantity(int productId, int newQuantity);
    void viewCart() const;
    double calculateTotal() const;
    bool isEmpty() const;
    void clearCart();
};

#endif
