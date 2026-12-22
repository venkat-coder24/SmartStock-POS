
#include "Analytics.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>

using namespace std;

bool Analytics::loadSales(const string& filename) {

    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Sales history file not found!\n";
        return false;
    }

    productSales.clear();

    string line;
    int recordsLoaded = 0;

    while (getline(file, line)) {

        stringstream ss(line);

        string dateTime;
        string barcode;
        string description;
        string quantityText;
        string priceText;
        string discountText;
        string taxText;
        string amountText;

        if (!getline(ss, dateTime, ',') ||
            !getline(ss, barcode, ',') ||
            !getline(ss, description, ',') ||
            !getline(ss, quantityText, ',') ||
            !getline(ss, priceText, ',') ||
            !getline(ss, discountText, ',') ||
            !getline(ss, taxText, ',') ||
            !getline(ss, amountText, ',')) {
            continue;
        }

        try {

            int quantity = stoi(quantityText);
            double amount = stod(amountText);

            if (quantity <= 0 || amount < 0) {
                continue;
            }

            SalesData& data = productSales[barcode];

            data.description = description;
            data.quantity += quantity;
            data.revenue += amount;

            recordsLoaded++;
        }
        catch (...) {
            continue;
        }
    }

    file.close();

    cout << "Sales records loaded: "
         << recordsLoaded << '\n';

    return true;
}

// Daily revenue report
void Analytics::generateDailyReport(const string& date) {

    ifstream file("data/sales.csv");

    if (!file.is_open()) {
        cout << "Sales history not available!\n";
        return;
    }

    string line;
    int totalItems = 0;
    int transactions = 0;
    double revenue = 0;

    while (getline(file, line)) {

        stringstream ss(line);

        string dateTime, barcode, description;
        string quantityText, priceText;
        string discountText, taxText, amountText;

        if (!getline(ss, dateTime, ',') ||
            !getline(ss, barcode, ',') ||
            !getline(ss, description, ',') ||
            !getline(ss, quantityText, ',') ||
            !getline(ss, priceText, ',') ||
            !getline(ss, discountText, ',') ||
            !getline(ss, taxText, ',') ||
            !getline(ss, amountText, ',')) {
            continue;
        }

        if (dateTime.substr(0, 10) != date) {
            continue;
        }

        try {
            int quantity = stoi(quantityText);
            double amount = stod(amountText);

            totalItems += quantity;
            revenue += amount;
            transactions++;
        }
        catch (...) {
            continue;
        }
    }

    file.close();

    cout << fixed << setprecision(2);

    cout << "\n========== DAILY SALES REPORT ==========\n";
    cout << "Date: " << date << '\n';
    cout << "Sales records: " << transactions << '\n';
    cout << "Items sold: " << totalItems << '\n';
    cout << "Total revenue: Rs. " << revenue << '\n';
    cout << "========================================\n";
}

// Most popular products
void Analytics::displayPopularProducts() {

    vector<pair<string, SalesData>> sorted(
        productSales.begin(),
        productSales.end()
    );

    sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b) {
            return a.second.quantity > b.second.quantity;
        }
    );

    cout << "\n========== POPULAR PRODUCTS ==========\n";

    int limit = min(5, static_cast<int>(sorted.size()));

    for (int i = 0; i < limit; i++) {

        cout << i + 1 << ". "
             << sorted[i].second.description
             << " | Sold: "
             << sorted[i].second.quantity
             << " | Revenue: Rs. "
             << fixed << setprecision(2)
             << sorted[i].second.revenue
             << '\n';
    }

    cout << "======================================\n";
}

// Overall sales summary
void Analytics::displayOverallSummary() {

    int totalQuantity = 0;
    double totalRevenue = 0;

    for (const auto& item : productSales) {
        totalQuantity += item.second.quantity;
        totalRevenue += item.second.revenue;
    }

    cout << fixed << setprecision(2);

    cout << "\n========== OVERALL SALES ==========\n";
    cout << "Unique products sold: "
         << productSales.size() << '\n';

    cout << "Total quantity sold: "
         << totalQuantity << '\n';

    cout << "Total revenue: Rs. "
         << totalRevenue << '\n';

    cout << "===================================\n";
}
