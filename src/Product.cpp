#include "Product.h"

Product::Product() {
    id = 0;
    name = "";
    price = 0.0;
    stockQuantity = 0;
}

Product::Product(int id, std::string name, double price, int stockQuantity) {
    this->id = id;
    this->name = name;
    this->price = price;
    this->stockQuantity = stockQuantity;
}

int Product::getId() const {
    return id;
}

std::string Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}

int Product::getStockQuantity() const {
    return stockQuantity;
}

void Product::setName(const std::string &name) {
    this->name = name;
}

void Product::setPrice(double price) {
    this->price = price;
}

void Product::setStockQuantity(int quantity) {
    this->stockQuantity = quantity;
}

void Product::display() const {
    std::cout << "Product ID: " << id << "\n";
    std::cout << "Name: " << name << "\n";
    std::cout << "Price: " << price << "\n";
    std::cout << "In Stock: " << stockQuantity << "\n";
}
