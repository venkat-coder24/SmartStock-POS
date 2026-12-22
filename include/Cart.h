#ifndef CART_H
#define CART_H

#include "Inventory.h"
#include <unordered_map>
#include <string>

using namespace std;

class Cart {
private:
    unordered_map<string, int> items;

public:
    bool addItem(Inventory& inventory,
                 const string& barcode, int quantity);

    bool removeItem(const string& barcode);

    void clearCart();

    bool isEmpty() const;

    const unordered_map<string, int>& getItems() const;

    void displayCart(const Inventory& inventory) const;
};

#endif