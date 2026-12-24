
#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <filesystem>

#include "Product.h"
#include "Inventory.h"
#include "Cart.h"
#include "Billing.h"
#include "Analytics.h"
#include "ReorderManager.h"

using namespace std;

// Generate a unique invoice filename
string generateInvoiceFilename() {

    auto now = chrono::system_clock::now();

    time_t currentTime =
        chrono::system_clock::to_time_t(now);

    tm* localTime = localtime(&currentTime);

    auto milliseconds =
        chrono::duration_cast<chrono::milliseconds>(
            now.time_since_epoch()
        ).count() % 1000;

    stringstream filename;

    filename << "results/invoices/invoice_"
             << put_time(localTime, "%Y%m%d_%H%M%S")
             << "_" << milliseconds
             << ".txt";

    return filename.str();
}


// Billing submenu
void billingMenu(Inventory& inventory) {

    Cart cart;
    Billing billing;

    int choice;

    do {

        cout << "\n========== PRODUCT BILLING ==========\n";
        cout << "1. Add Product to Cart\n";
        cout << "2. Remove Product from Cart\n";
        cout << "3. View Cart\n";
        cout << "4. Checkout\n";
        cout << "5. Back to Main Menu\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1: {

                string barcode;
                int quantity;

                cout << "\nEnter product barcode: ";
                cin >> barcode;

                cout << "Enter quantity: ";
                cin >> quantity;

                if (cart.addItem(inventory, barcode, quantity)) {
                    cout << "Product added to cart successfully!\n";
                }
                else {
                    cout << "Unable to add product. Check barcode, quantity and stock.\n";
                }

                break;
            }

            case 2: {

                string barcode;

                cout << "\nEnter barcode to remove: ";
                cin >> barcode;

                if (cart.removeItem(barcode)) {
                    cout << "Product removed from cart!\n";
                }
                else {
                    cout << "Product not found in cart!\n";
                }

                break;
            }

            case 3: {

                cout << "\n========== YOUR CART ==========\n";
                cart.displayCart(inventory);

                break;
            }

            case 4: {

                if (cart.isEmpty()) {
                    cout << "Cart is empty!\n";
                    break;
                }

                // Ensure invoice directory exists
                filesystem::create_directories("results/invoices");

                string invoiceFilename = generateInvoiceFilename();

                if (billing.checkout(inventory, cart, invoiceFilename)) {

                    if (inventory.saveToCSV("data/products.csv")) {
                        cout << "Inventory updated successfully!\n";
                    }
                    else {
                        cout << "WARNING: Could not save updated inventory!\n";
                    }

                    cout << "Invoice saved at: "
                         << invoiceFilename << "\n";
                }

                break;
            }

            case 5:
                cout << "Returning to main menu...\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 5);
}


// Sales analytics menu
void analyticsMenu() {

    Analytics analytics;

    cout << "\n========== SALES ANALYTICS ==========\n";

    if (!analytics.loadSales("data/sales.csv")) {
        cout << "No sales data available!\n";
        return;
    }

    int choice;

    cout << "\n1. Daily Sales Report\n";
    cout << "2. Popular Products\n";
    cout << "3. Overall Sales Summary\n";

    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {

        case 1: {

            string date;

            cout << "Enter date (YYYY-MM-DD): ";
            cin >> date;

            analytics.generateDailyReport(date);

            break;
        }

        case 2:

            analytics.displayPopularProducts();
            break;

        case 3:

            analytics.displayOverallSummary();
            break;

        default:

            cout << "Invalid choice!\n";
    }
}


// Smart reorder recommendations
void reorderMenu(const Inventory& inventory) {

    ReorderManager reorderManager;

    cout << "\n========== SMART REORDER RECOMMENDATIONS ==========\n";

    reorderManager.displayAlerts(inventory, 20, 50);
}


// Main function
int main() {

    Inventory inventory;

    // Load product dataset
    cout << "Loading product inventory...\n";

    if (!inventory.loadFromCSV("data/products.csv")) {
        cout << "Unable to load product inventory!\n";
        return 1;
    }

    cout << "Inventory loaded successfully!\n";
    cout << "Total products: " << inventory.getProductCount() << "\n";

    int choice;

    do {

        cout << "\n========================================\n";
        cout << "             SMARTSTOCK POS             \n";
        cout << " Intelligent Retail Billing & Inventory\n";
        cout << "========================================\n";

        cout << "1. Product Billing and Checkout\n";
        cout << "2. Sales Analytics\n";
        cout << "3. Smart Reorder Recommendations\n";
        cout << "4. Display Inventory\n";
        cout << "5. Exit\n";

        cout << "========================================\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {

            case 1:

                billingMenu(inventory);
                break;

            case 2:

                analyticsMenu();
                break;

            case 3:

                reorderMenu(inventory);
                break;

            case 4:

                inventory.displayInventory();
                break;

            case 5:

                cout << "\nThank you for using SmartStock POS!\n";
                cout << "Exiting application...\n";
                break;

            default:

                cout << "Invalid choice! Please enter 1-5.\n";
        }

    } while (choice != 5);

    return 0;
}
