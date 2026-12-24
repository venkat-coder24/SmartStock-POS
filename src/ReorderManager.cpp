
#include "ReorderManager.h"
#include <iostream>
#include <iomanip>

using namespace std;

void ReorderManager::displayAlerts(
    const Inventory& inventory,
    int threshold,
    int targetStock
) const {

    priority_queue<
        ReorderAlert,
        vector<ReorderAlert>,
        ComparePriority
    > alerts;

    if (threshold < 0 || targetStock <= threshold) {
        cout << "Invalid reorder settings!\n";
        return;
    }

    const vector<Product>& products = inventory.getProducts();

    // Identify products that need replenishment.
    int alertCount = 0;
    for (const Product& product : products) {
      

        if (product.getStock() <= threshold) {

            ReorderAlert alert;

            alert.barcode = product.getBarcode();
            alert.description = product.getDescription();
            alert.currentStock = product.getStock();
            alert.reorderQuantity =
                targetStock - product.getStock();

            alerts.push(alert);
            alertCount++;
        }
    }

    cout << "\n===== SMART REORDER RECOMMENDATIONS =====\n";

    if (alerts.empty()) {
        cout << "No products currently need reordering.\n";
        return;
    }

    cout << left
         << setw(16) << "Barcode"
         << setw(35) << "Product"
         << setw(15) << "Current Stock"
         << setw(18) << "Reorder Quantity"
         << "Priority\n";

    cout << string(95, '-') << "\n";

    while (!alerts.empty()) {

        ReorderAlert alert = alerts.top();
        alerts.pop();

        string priority;

        if (alert.currentStock == 0) {
            priority = "CRITICAL";
        }
        else if (alert.currentStock <= 5) {
            priority = "HIGH";
        }
        else {
            priority = "LOW";
        }

        cout << left
             << setw(16) << alert.barcode
             << setw(35) << alert.description.substr(0, 33)
             << setw(15) << alert.currentStock
             << setw(18) << alert.reorderQuantity
             << priority << "\n";
    }

    cout << "\nTotal products requiring reorder: "
     << alertCount << "\n";
}
