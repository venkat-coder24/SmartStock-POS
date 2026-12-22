
#ifndef INVENTORY_H
#define INVENTORY_H

#include "Product.h"
#include <vector>
#include <string>

using namespace std;

class Inventory {
private:
    vector<Product> products;

public:
    bool addProduct(const Product& product);
    bool loadFromCSV(const string& filename);
    bool saveToCSV(const string& filename) const;

    Product* linearSearch(const string& barcode);
    Product* binarySearch(const string& barcode);

    bool updateStock(const string& barcode, int newStock);

    void displayInventory() const;

    int getProductCount() const;
    const vector<Product>& getProducts() const;
};

#endif
