#include "Product.h"
#include "Inventory.h"
#include "Cart.h"
#include "Billing.h"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;
namespace fs = std::filesystem;

string readFile(const string& path) {
    ifstream file(path);
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main() {
    fs::create_directories("tests/tmp");
    const string salesPath = "data/sales.csv";
    const string backupPath = "tests/tmp/sales_backup.csv";
    const bool hadSalesFile = fs::exists(salesPath);
    if (hadSalesFile) fs::copy_file(salesPath, backupPath, fs::copy_options::overwrite_existing);

    Billing billing;

    // 1. Exact available stock can be added and checked out.
    {
        Inventory inventory;
        inventory.addProduct(Product("T100", "Exact Stock Item", 100.0, 2, 0.0, 0.0));
        Cart cart;
        assert(cart.addItem(inventory, "T100", 2));
        assert(billing.checkout(inventory, cart, "tests/tmp/exact_stock_invoice.txt"));
        assert(inventory.binarySearch("T100")->getStock() == 0);
        assert(cart.isEmpty());
        string invoice = readFile("tests/tmp/exact_stock_invoice.txt");
        assert(invoice.find("Invoice Number:") != string::npos);
        assert(invoice.find("Date:") != string::npos);
        assert(invoice.find("Time:") != string::npos);
        cout << "PASS: exact stock checkout and invoice metadata\n";
    }

    // 2. A 0% discount is calculated correctly.
    {
        Inventory inventory;
        inventory.addProduct(Product("T200", "Zero Discount Item", 100.0, 3, 0.0, 0.0));
        Cart cart;
        assert(cart.addItem(inventory, "T200", 1));
        assert(billing.checkout(inventory, cart, "tests/tmp/zero_discount_invoice.txt"));
        string invoice = readFile("tests/tmp/zero_discount_invoice.txt");
        assert(invoice.find("Total Discount: Rs. 0.00") != string::npos);
        assert(invoice.find("Grand Total: Rs. 100.00") != string::npos);
        cout << "PASS: 0% discount checkout\n";
    }

    // 3. A 100% discount produces a zero grand total.
    {
        Inventory inventory;
        inventory.addProduct(Product("T300", "Full Discount Item", 250.0, 2, 100.0, 18.0));
        Cart cart;
        assert(cart.addItem(inventory, "T300", 1));
        assert(billing.checkout(inventory, cart, "tests/tmp/full_discount_invoice.txt"));
        string invoice = readFile("tests/tmp/full_discount_invoice.txt");
        assert(invoice.find("Total Discount: Rs. 250.00") != string::npos);
        assert(invoice.find("Grand Total: Rs. 0.00") != string::npos);
        cout << "PASS: 100% discount checkout\n";
    }

    // 4. Empty cart checkout must fail.
    {
        Inventory inventory;
        Cart cart;
        assert(!billing.checkout(inventory, cart, "tests/tmp/empty_cart_invoice.txt"));
        assert(!fs::exists("tests/tmp/empty_cart_invoice.txt"));
        cout << "PASS: empty cart checkout rejected\n";
    }

    // 5. Rejected add must not create a cart entry; checkout remains rejected.
    {
        Inventory inventory;
        inventory.addProduct(Product("T500", "Limited Stock Item", 50.0, 1, 0.0, 0.0));
        Cart cart;
        assert(!cart.addItem(inventory, "T500", 2));
        assert(cart.isEmpty());
        assert(cart.getItems().find("T500") == cart.getItems().end());
        assert(!billing.checkout(inventory, cart, "tests/tmp/rejected_add_invoice.txt"));
        assert(inventory.binarySearch("T500")->getStock() == 1);
        cout << "PASS: rejected add followed by checkout\n";
    }

    // Restore the user's original sales history after the tests.
    if (hadSalesFile) {
        fs::copy_file(backupPath, salesPath, fs::copy_options::overwrite_existing);
        fs::remove(backupPath);
    } else if (fs::exists(salesPath)) {
        fs::remove(salesPath);
    }

    for (const string invoicePath : {
             "tests/tmp/exact_stock_invoice.txt",
             "tests/tmp/zero_discount_invoice.txt",
             "tests/tmp/full_discount_invoice.txt"}) {
        if (fs::exists(invoicePath)) fs::remove(invoicePath);
    }
    if (fs::exists("tests/tmp")) fs::remove("tests/tmp");

    cout << "ALL 5 CHECKOUT TESTS PASSED\n";
    return 0;
}
