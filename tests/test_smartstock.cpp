
#include "Product.h"
#include "Inventory.h"
#include "Cart.h"

#include <iostream>
#include <cassert>

using namespace std;

int main() {

    cout << "===== SMARTSTOCK AUTOMATED TESTS =====\n\n";

    // TEST 1: Product creation
    Product p1("1001", "Wireless Mouse", 599.00, 10, 10, 18);

    assert(p1.getBarcode() == "1001");
    assert(p1.getStock() == 10);

    cout << "TEST 1 PASSED: Product creation\n";

    // TEST 2: Add products to inventory
    Inventory inventory;

    assert(inventory.addProduct(p1));

    Product p2("1003", "Keyboard", 999.00, 5, 5, 18);
    Product p3("1002", "USB Cable", 199.00, 20, 0, 18);

    assert(inventory.addProduct(p2));
    assert(inventory.addProduct(p3));

    cout << "TEST 2 PASSED: Products added to inventory\n";

    // TEST 3: Duplicate product rejection
    assert(!inventory.addProduct(p1));

    cout << "TEST 3 PASSED: Duplicate barcode rejected\n";

    // TEST 4: Linear search
    assert(inventory.linearSearch("1001") != nullptr);
    assert(inventory.linearSearch("9999") == nullptr);

    cout << "TEST 4 PASSED: Linear search\n";

    // TEST 5: Binary search
    assert(inventory.binarySearch("1002") != nullptr);
    assert(inventory.binarySearch("9999") == nullptr);

    cout << "TEST 5 PASSED: Binary search\n";

    // TEST 6: Inventory stock update
    assert(inventory.updateStock("1001", 15));
    assert(inventory.binarySearch("1001")->getStock() == 15);

    assert(!inventory.updateStock("1001", -5));

    cout << "TEST 6 PASSED: Stock update and validation\n";

    // TEST 7: Cart addition
    Cart cart;

    assert(cart.addItem(inventory, "1001", 2));

    cout << "TEST 7 PASSED: Product added to cart\n";

    // TEST 8: Duplicate scans consolidate quantity
    assert(cart.addItem(inventory, "1001", 3));

    assert(cart.getItems().at("1001") == 5);

    cout << "TEST 8 PASSED: Repeated scans consolidated\n";

    // TEST 9: Invalid quantity
    assert(!cart.addItem(inventory, "1001", 0));
    assert(!cart.addItem(inventory, "1001", -2));

    cout << "TEST 9 PASSED: Invalid quantities rejected\n";

    // TEST 10: Overselling prevention
    assert(!cart.addItem(inventory, "1001", 11));

    cout << "TEST 10 PASSED: Overselling prevented\n";

    // TEST 11: Invalid barcode
    assert(!cart.addItem(inventory, "9999", 1));

    cout << "TEST 11 PASSED: Invalid barcode rejected\n";

    // TEST 12: Remove cart item
    assert(cart.removeItem("1001"));
    assert(cart.isEmpty());

    cout << "TEST 12 PASSED: Cart item removed\n";

    // TEST 13: Empty cart
    assert(cart.isEmpty());

    cout << "TEST 13 PASSED: Empty cart validation\n";

    // TEST 14: Clear cart
    cart.addItem(inventory, "1002", 2);
    cart.clearCart();

    assert(cart.isEmpty());

    cout << "TEST 14 PASSED: Cart cleared\n";

    cout << "\n====================================\n";
    cout << "ALL 14 AUTOMATED TESTS PASSED!\n";
    cout << "====================================\n";

    return 0;
}
