#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <filesystem>
#include <limits>
#include <cstdlib>
#include <algorithm>
#include <cmath>

#include "Product.h"
#include "Inventory.h"
#include "Cart.h"
#include "Billing.h"
#include "Analytics.h"
#include "ReorderManager.h"

using namespace std;

template <typename T>
T readNumber(const string& prompt) {
    T value{};
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number.\n";
    }
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin >> ws, value);
    return value;
}

bool hasComma(const string& value) {
    return value.find(',') != string::npos;
}

string generateInvoiceFilename() {
    auto now = chrono::system_clock::now();
    time_t currentTime = chrono::system_clock::to_time_t(now);
    tm* localTime = localtime(&currentTime);
    auto milliseconds = chrono::duration_cast<chrono::milliseconds>(now.time_since_epoch()).count() % 1000;
    stringstream filename;
    filename << "results/invoices/invoice_" << put_time(localTime, "%Y%m%d_%H%M%S") << "_" << milliseconds << ".txt";
    return filename.str();
}

void billingMenu(Inventory& inventory) {
    Cart cart;
    Billing billing;
    int choice;
    do {
        cout << "\n========== PRODUCT BILLING ==========\n"
             << "1. Add Product to Cart\n2. Remove Product from Cart\n3. View Cart\n4. Checkout\n5. Back to Main Menu\n";
        choice = readNumber<int>("Enter your choice: ");
        switch (choice) {
            case 1: {
                string barcode = readText("Enter product barcode: ");
                int quantity = readNumber<int>("Enter quantity: ");
                if (cart.addItem(inventory, barcode, quantity)) cout << "Product added to cart successfully!\n";
                else cout << "Unable to add product. Check barcode, quantity and stock.\n";
                break;
            }
            case 2: {
                string barcode = readText("Enter barcode to remove: ");
                if (cart.removeItem(barcode)) cout << "Product removed from cart!\n";
                else cout << "Product not found in cart!\n";
                break;
            }
            case 3: cart.displayCart(inventory); break;
            case 4: {
                if (cart.isEmpty()) { cout << "Cart is empty!\n"; break; }
                filesystem::create_directories("results/invoices");
                string invoiceFilename = generateInvoiceFilename();
                if (billing.checkout(inventory, cart, invoiceFilename)) {
                    if (inventory.saveToCSV("data/products.csv")) cout << "Inventory updated successfully!\n";
                    else cout << "WARNING: Could not save updated inventory!\n";
                    cout << "Invoice saved at: " << invoiceFilename << "\n";
                }
                break;
            }
            case 5: cout << "Returning to main menu...\n"; break;
            default: cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 5);
}

void analyticsMenu() {
    Analytics analytics;
    cout << "\n========== SALES ANALYTICS ==========\n";
    if (!analytics.loadSales("data/sales.csv")) { cout << "No sales data available!\n"; return; }
    cout << "\n1. Daily Sales Report\n2. Popular Products\n3. Overall Sales Summary\n";
    int choice = readNumber<int>("Enter your choice: ");
    switch (choice) {
        case 1: analytics.generateDailyReport(readText("Enter date (YYYY-MM-DD): ")); break;
        case 2: analytics.displayPopularProducts(); break;
        case 3: analytics.displayOverallSummary(); break;
        default: cout << "Invalid choice!\n";
    }
}

void reorderMenu(const Inventory& inventory) {
    ReorderManager reorderManager;
    cout << "\n========== SMART REORDER RECOMMENDATIONS ==========\n";
    reorderManager.displayAlerts(inventory, 20, 50);
}

void registerProduct(Inventory& inventory) {
    cout << "\n========== REGISTER PRODUCT ==========\n";
    string barcode = readText("Barcode (no commas): ");
    string description = readText("Description (no commas): ");
    if (barcode.empty() || description.empty() || hasComma(barcode) || hasComma(description)) {
        cout << "Invalid barcode or description. Fields cannot be empty or contain commas.\n";
        return;
    }
    double price = readNumber<double>("Price: ");
    int stock = readNumber<int>("Stock quantity: ");
    double discount = readNumber<double>("Discount percentage (0-100): ");
    double tax = readNumber<double>("Tax percentage (0 or greater): ");
    if (!isfinite(price) || !isfinite(discount) || !isfinite(tax) ||
        price < 0 || stock < 0 || discount < 0 || discount > 100 || tax < 0) {
        cout << "Invalid values. Price/stock/tax must be non-negative and discount must be 0-100.\n";
        return;
    }
    Product product(barcode, description, price, stock, discount, tax);
    if (!inventory.addProduct(product)) {
        cout << "Product registration failed. Barcode may already exist.\n";
        return;
    }
    if (!inventory.saveToCSV("data/products.csv")) {
        cout << "Product added in memory, but saving data/products.csv failed.\n";
        return;
    }
    cout << "Product registered and saved successfully!\n";
}

void searchProduct(Inventory& inventory) {
    string barcode = readText("Enter barcode to search: ");
    Product* product = inventory.binarySearch(barcode);
    if (product) product->displayProduct();
    else cout << "Product not found!\n";
}

int main() {
    Inventory inventory;
    cout << "Loading product inventory...\n";
    if (!inventory.loadFromCSV("data/products.csv")) { cout << "Unable to load product inventory!\n"; return 1; }
    cout << "Inventory loaded successfully!\nTotal products: " << inventory.getProductCount() << "\n";
    int choice;
    do {
        cout << "\n========================================\n             SMARTSTOCK POS             \n Intelligent Retail Billing & Inventory\n========================================\n"
             << "1. Product Billing and Checkout\n2. Sales Analytics\n3. Smart Reorder Recommendations\n4. Display Inventory\n5. Exit\n6. Register Product\n7. Search Product\n========================================\n";
        choice = readNumber<int>("Enter your choice: ");
        switch (choice) {
            case 1: billingMenu(inventory); break;
            case 2: analyticsMenu(); break;
            case 3: reorderMenu(inventory); break;
            case 4: inventory.displayInventory(); break;
            case 5: cout << "\nThank you for using SmartStock POS!\nExiting application...\n"; break;
            case 6: registerProduct(inventory); break;
            case 7: searchProduct(inventory); break;
            default: cout << "Invalid choice! Please enter 1-7.\n";
        }
    } while (choice != 5);
    return 0;
}
