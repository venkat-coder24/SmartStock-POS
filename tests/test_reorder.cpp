#include "Inventory.h"
#include "ReorderManager.h"
#include <iostream>

using namespace std;

int main() {

    Inventory inventory;

    inventory.addProduct(
        Product("1001", "Wireless Mouse", 599, 0, 10, 18)
    );

    inventory.addProduct(
        Product("1002", "Keyboard", 999, 3, 5, 18)
    );

    inventory.addProduct(
        Product("1003", "USB Cable", 199, 15, 0, 18)
    );

    inventory.addProduct(
        Product("1004", "Monitor", 8500, 100, 5, 18)
    );

    ReorderManager manager;

    manager.displayAlerts(inventory);

    return 0;
}
