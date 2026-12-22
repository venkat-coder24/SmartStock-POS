
#include "Inventory.h"

#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;
using namespace chrono;

// Linear search
Product* linearSearch(const vector<Product>& products,
                      const string& barcode) {
    for (const auto& product : products) {
        if (product.getBarcode() == barcode) {
            return const_cast<Product*>(&product);
        }
    }
    return nullptr;
}

// Binary search
Product* binarySearch(const vector<Product>& products,
                      const string& barcode) {
    auto it = lower_bound(
        products.begin(),
        products.end(),
        barcode,
        [](const Product& product, const string& key) {
            return product.getBarcode() < key;
        }
    );

    if (it != products.end() && it->getBarcode() == barcode) {
        return const_cast<Product*>(&(*it));
    }

    return nullptr;
}

int main() {
    Inventory inventory;

    if (!inventory.loadFromCSV("data/products.csv")) {
        cout << "Unable to load products!\n";
        return 1;
    }

    const vector<Product>& products = inventory.getProducts();

    if (products.empty()) {
        cout << "No products available!\n";
        return 1;
    }

    cout << "===== SEARCH PERFORMANCE BENCHMARK =====\n";
    cout << "Products loaded: " << products.size() << "\n";

    // Generate identical search queries for both algorithms.
    vector<string> queries;
    mt19937 generator(42);
    uniform_int_distribution<int> distribution(
        0, static_cast<int>(products.size()) - 1
    );

    for (int i = 0; i < 100; i++) {
        queries.push_back(products[distribution(generator)].getBarcode());
    }

    // Add 20 unsuccessful searches.
    for (int i = 0; i < 20; i++) {
        queries.push_back("999999999999" + to_string(i));
    }

    const int repetitions = 50;
    volatile int foundCount = 0;

    // Benchmark linear search.
    auto linearStart = high_resolution_clock::now();

    for (int r = 0; r < repetitions; r++) {
        for (const string& barcode : queries) {
            if (linearSearch(products, barcode) != nullptr) {
                foundCount++;
            }
        }
    }

    auto linearEnd = high_resolution_clock::now();

    // Benchmark binary search.
    auto binaryStart = high_resolution_clock::now();

    for (int r = 0; r < repetitions; r++) {
        for (const string& barcode : queries) {
            if (binarySearch(products, barcode) != nullptr) {
                foundCount++;
            }
        }
    }

    auto binaryEnd = high_resolution_clock::now();

    double linearTime = duration<double, micro>(
        linearEnd - linearStart
    ).count();

    double binaryTime = duration<double, micro>(
        binaryEnd - binaryStart
    ).count();

    int totalQueries = static_cast<int>(queries.size()) * repetitions;

    cout << "\nTotal searches per algorithm: " << totalQueries << "\n";

    cout << "\nLINEAR SEARCH\n";
    cout << "Total time: " << linearTime << " microseconds\n";
    cout << "Average time: "
         << linearTime / totalQueries << " microseconds\n";

    cout << "\nBINARY SEARCH\n";
    cout << "Total time: " << binaryTime << " microseconds\n";
    cout << "Average time: "
         << binaryTime / totalQueries << " microseconds\n";

    cout << "\nFound count (both algorithms combined): "
         << foundCount << "\n";

    // Save benchmark results.
    ofstream output("results/search_benchmark.csv");

    if (!output.is_open()) {
        cout << "Unable to save benchmark results!\n";
        return 1;
    }

    output << "Algorithm,Products,TotalQueries,TotalTime_us,AverageTime_us\n";

    output << "Linear Search,"
           << products.size() << ","
           << totalQueries << ","
           << linearTime << ","
           << linearTime / totalQueries << "\n";

    output << "Binary Search,"
           << products.size() << ","
           << totalQueries << ","
           << binaryTime << ","
           << binaryTime / totalQueries << "\n";

    output.close();

    cout << "\nResults saved to results/search_benchmark.csv\n";

    return 0;
}

