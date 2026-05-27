#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

class Product {
private:
    int id;
    std::string name;
    double price;
    int stockQuantity;

public:
    Product();
    Product(int id, std::string name, double price, int stockQuantity);

    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getStockQuantity() const;

    void setName(const std::string &name);
    void setPrice(double price);
    void setStockQuantity(int quantity);

    void display() const;
};

#endif
