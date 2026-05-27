#ifndef CART_ITEM_H
#define CART_ITEM_H

#include "Product.h"

class CartItem {
private:
    Product product;
    int quantity;

public:
    CartItem();
    CartItem(const Product &product, int quantity);

    Product getProduct() const;
    int getQuantity() const;
    void setQuantity(int quantity);

    double getTotalPrice() const;
    void display() const;
};

#endif
