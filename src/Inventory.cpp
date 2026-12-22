
#include "Inventory.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace std;

// Add a new product
bool Inventory::addProduct(const Product& product) {

    if (binarySearch(product.getBarcode()) != nullptr) {
        return false;
    }

    auto position = lower_bound(
        products.begin(),
        products.end(),
        product.getBarcode(),
        [](const Product& p, const string& barcode) {
            return p.getBarcode() < barcode;
        }
    );

    products.insert(position, product);
    return true;
}

// Linear Search
Product* Inventory::linearSearch(const string& barcode) {

    for (Product& product : products) {
        if (product.getBarcode() == barcode) {
            return &product;
        }
    }

    return nullptr;
}

// Binary Search
Product* Inventory::binarySearch(const string& barcode) {

    int left = 0;
    int right = static_cast<int>(products.size()) - 1;

    while (left <= right) {

        int mid = left + (right - left) / 2;

        if (products[mid].getBarcode() == barcode) {
            return &products[mid];
        }
        else if (products[mid].getBarcode() < barcode) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return nullptr;
}

// Update stock
bool Inventory::updateStock(const string& barcode, int newStock) {

    if (newStock < 0) {
        return false;
    }

    Product* product = binarySearch(barcode);

    if (product == nullptr) {
        return false;
    }

    product->setStock(newStock);
    return true;
}

// Display inventory
void Inventory::displayInventory() const {

    for (const Product& product : products) {
        product.displayProduct();
        cout << "----------------------\n";
    }
}

// Get product count
int Inventory::getProductCount() const {
    return static_cast<int>(products.size());
}

// Get all products
const vector<Product>& Inventory::getProducts() const {
    return products;
}

// Load products from CSV
bool Inventory::loadFromCSV(const string& filename) {

    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Unable to open CSV file!\n";
        return false;
    }

    string line;

    getline(file, line); // Skip header

    int loaded = 0;

    while (getline(file, line)) {

        stringstream ss(line);

        string barcode, description;
        string priceText, stockText;
        string discountText, taxText;

        if (!getline(ss, barcode, ',') ||
            !getline(ss, description, ',') ||
            !getline(ss, priceText, ',') ||
            !getline(ss, stockText, ',') ||
            !getline(ss, discountText, ',') ||
            !getline(ss, taxText, ',')) {
            continue;
        }

        try {

            double price = stod(priceText);
            int stock = stoi(stockText);
            double discount = stod(discountText);
            double tax = stod(taxText);

            if (barcode.empty() || description.empty() ||
                price < 0 || stock < 0 ||
                discount < 0 || discount > 100 ||
                tax < 0) {
                continue;
            }

            Product p(
                barcode, description, price,
                stock, discount, tax
            );

            if (addProduct(p)) {
                loaded++;
            }

        }
        catch (...) {
            continue;
        }
    }

    file.close();

    cout << "Products loaded: " << loaded << endl;

    return true;
}

// Save products to CSV
bool Inventory::saveToCSV(const string& filename) const {

    ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    file << "barcode,description,price,stock,discount,tax\n";

    file << fixed << setprecision(2);

    for (const Product& p : products) {

        file << p.getBarcode() << ","
             << p.getDescription() << ","
             << p.getPrice() << ","
             << p.getStock() << ","
             << p.getDiscount() << ","
             << p.getTax() << "\n";
    }

    file.close();

    return true;
}
