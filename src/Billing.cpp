
#include "Billing.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <ctime>
#include <filesystem>

using namespace std;

bool Billing::checkout(
    Inventory& inventory,
    Cart& cart,
    const string& invoiceFilename) {

    if (cart.isEmpty()) {
        cout << "Cannot checkout: Cart is empty!\n";
        return false;
    }

    struct BillItem {
        string description;
        string barcode;
        int quantity;
        double price;
        double discount;
        double tax;
        double finalAmount;
    };

    vector<BillItem> billItems;

    double subtotal = 0;
    double totalDiscount = 0;
    double totalTax = 0;
    double grandTotal = 0;

    // Validate all items before billing
    for (const auto& item : cart.getItems()) {

        Product* product = inventory.binarySearch(item.first);

        if (product == nullptr ||
            item.second <= 0 ||
            item.second > product->getStock()) {

            cout << "Checkout failed: Invalid product or insufficient stock!\n";
            return false;
        }

        double baseAmount = product->getPrice() * item.second;

        double discountAmount =
            baseAmount * product->getDiscount() / 100.0;

        double taxableAmount = baseAmount - discountAmount;

        double taxAmount =
            taxableAmount * product->getTax() / 100.0;

        double finalAmount = taxableAmount + taxAmount;

        billItems.push_back({
            product->getDescription(),
            product->getBarcode(),
            item.second,
            product->getPrice(),
            discountAmount,
            taxAmount,
            finalAmount
        });

        subtotal += baseAmount;
        totalDiscount += discountAmount;
        totalTax += taxAmount;
        grandTotal += finalAmount;
    }

    // Create invoice
    ofstream invoice(invoiceFilename);

    if (!invoice.is_open()) {
        cout << "Unable to create invoice!\n";
        return false;
    }

    invoice << fixed << setprecision(2);

    time_t invoiceTime = time(nullptr);
    tm* invoiceLocalTime = localtime(&invoiceTime);
    char dateBuffer[16];
    char timeBuffer[16];
    strftime(dateBuffer, sizeof(dateBuffer), "%Y-%m-%d", invoiceLocalTime);
    strftime(timeBuffer, sizeof(timeBuffer), "%H:%M:%S", invoiceLocalTime);
    string invoiceNumber = filesystem::path(invoiceFilename).stem().string();

    invoice << "========================================\n";
    invoice << "             SMARTSTOCK POS             \n";
    invoice << "              SALES INVOICE             \n";
    invoice << "========================================\n";
    invoice << "Invoice Number: " << invoiceNumber << "\n";
    invoice << "Date: " << dateBuffer << "\n";
    invoice << "Time: " << timeBuffer << "\n";
    invoice << "----------------------------------------\n";

    for (const auto& item : billItems) {

        invoice << "\nProduct: " << item.description;
        invoice << "\nBarcode: " << item.barcode;
        invoice << "\nQuantity: " << item.quantity;
        invoice << "\nUnit Price: Rs. " << item.price;
        invoice << "\nDiscount: Rs. " << item.discount;
        invoice << "\nGST: Rs. " << item.tax;
        invoice << "\nAmount: Rs. " << item.finalAmount;
        invoice << "\n----------------------------------------\n";
    }

    invoice << "\nSubtotal: Rs. " << subtotal;
    invoice << "\nTotal Discount: Rs. " << totalDiscount;
    invoice << "\nTotal GST: Rs. " << totalTax;
    invoice << "\nGrand Total: Rs. " << grandTotal;

    invoice << "\n========================================\n";
    invoice << "          THANK YOU! VISIT AGAIN         \n";
    invoice << "========================================\n";

    invoice.close();
    // Record successful sale in sales.csv
ofstream salesFile("data/sales.csv", ios::app);

if (!salesFile.is_open()) {
    cout << "Unable to save sales history!\n";
    return false;
}

time_t now = time(nullptr);
tm* localTime = localtime(&now);

char dateTime[20];
strftime(dateTime, sizeof(dateTime),
         "%Y-%m-%d %H:%M:%S", localTime);

salesFile << fixed << setprecision(2);

for (const auto& item : billItems) {
    salesFile << dateTime << ","
              << item.barcode << ","
              << item.description << ","
              << item.quantity << ","
              << item.price << ","
              << item.discount << ","
              << item.tax << ","
              << item.finalAmount << "\n";
}

salesFile.close();

    // Deduct stock only after successful invoice creation
    for (const auto& item : cart.getItems()) {

        Product* product = inventory.binarySearch(item.first);

        product->setStock(product->getStock() - item.second);
    }

    cout << fixed << setprecision(2);

    cout << "\n========== BILL SUMMARY ==========\n";
    cout << "Subtotal: Rs. " << subtotal << '\n';
    cout << "Discount: Rs. " << totalDiscount << '\n';
    cout << "GST: Rs. " << totalTax << '\n';
    cout << "Grand Total: Rs. " << grandTotal << '\n';
    cout << "=================================\n";

    cout << "Invoice saved: " << invoiceFilename << '\n';

    cart.clearCart();

    return true;
}
