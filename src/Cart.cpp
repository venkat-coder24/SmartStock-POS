
#include "Cart.h"
#include <iostream>
#include <algorithm>

using namespace std;

bool Cart::addItem(
    Inventory& inventory,
    const string& barcode,
    int quantity) {

    if (quantity <= 0) {
        return false;
    }

    Product* product = inventory.binarySearch(barcode);

    if (product == nullptr) {
        cout << "Product not found!\n";
        return false;
    }

    auto existing = items.find(barcode);
    int currentQuantity = existing == items.end() ? 0 : existing->second;

    if (currentQuantity + quantity > product->getStock()) {
        cout << "Insufficient stock!\n";
        return false;
    }

    items[barcode] += quantity;

    cout << product->getDescription()
         << " added to cart successfully!\n";

    return true;
}

bool Cart::removeItem(const string& barcode) {
    auto it = items.find(barcode);

    if (it == items.end()) {
        return false;
    }

    items.erase(it);
    return true;
}

void Cart::clearCart() {
    items.clear();
}

bool Cart::isEmpty() const {
    return items.empty();
}

const unordered_map<string, int>& Cart::getItems() const {
    return items;
}

void Cart::displayCart(const Inventory& inventory) const {

    cout << "\n========== SHOPPING CART ==========\n";

    if (items.empty()) {
        cout << "Cart is empty!\n";
        return;
    }

    for (const auto& item : items) {

        auto it = find_if(
            inventory.getProducts().begin(),
            inventory.getProducts().end(),
            [&](const Product& p) {
                return p.getBarcode() == item.first;
            }
        );

        if (it != inventory.getProducts().end()) {
            cout << it->getDescription()
                 << " | Quantity: " << item.second
                 << " | Price: Rs. " << it->getPrice()
                 << '\n';
        }
    }

    cout << "===================================\n";
}
