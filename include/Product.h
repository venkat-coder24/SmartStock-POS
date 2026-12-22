
#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
using namespace std;

class Product {
private:
    string barcode;
    string description;
    double price;
    int stock;
    double discount;
    double tax;

public:
    Product();

    Product(string barcode, string description,
            double price, int stock,
            double discount, double tax);

    string getBarcode() const;
    string getDescription() const;
    double getPrice() const;
    int getStock() const;
    double getDiscount() const;
    double getTax() const;

    void setStock(int quantity);
    void displayProduct() const;
};

#endif
