#ifndef ONLINE_SHOP_SYSTEM_H
#define ONLINE_SHOP_SYSTEM_H

#include <vector>
#include "Product.h"
#include "ShoppingCart.h"

class OnlineShopSystem {
private:
    std::vector<Product> products;
    ShoppingCart cart;

    int findProductIndexById(int productId);
    int generateProductId();

    // Admin operations
    void adminMenu();
    void adminAddProduct();
    void adminViewProducts();
    void adminUpdateProductStock();
    void adminUpdateProductPrice();

    // Customer operations
    void customerMenu();
    void customerViewProducts();
    void customerAddToCart();
    void customerRemoveFromCart();
    void customerUpdateCartQuantity();
    void customerViewCart();
    void customerCheckout();

public:
    OnlineShopSystem();
    void run();
};

#endif
