
#include "Product.h"
#include <iostream>
using namespace std;

Product::Product()
    : price(0), stock(0), discount(0), tax(0) {}

Product::Product(string barcode, string description,
                 double price, int stock,
                 double discount, double tax) {
    this->barcode = barcode;
    this->description = description;
    this->price = price;
    this->stock = stock;
    this->discount = discount;
    this->tax = tax;
}

string Product::getBarcode() const {
    return barcode;
}

string Product::getDescription() const {
    return description;
}

double Product::getPrice() const {
    return price;
}

int Product::getStock() const {
    return stock;
}

double Product::getDiscount() const {
    return discount;
}

double Product::getTax() const {
    return tax;
}

void Product::setStock(int quantity) {
    if (quantity >= 0) {
        stock = quantity;
    }
}

void Product::displayProduct() const {
    cout << "\nBarcode: " << barcode;
    cout << "\nProduct: " << description;
    cout << "\nPrice: Rs. " << price;
    cout << "\nStock: " << stock;
    cout << "\nDiscount: " << discount << "%";
    cout << "\nTax: " << tax << "%\n";
}
