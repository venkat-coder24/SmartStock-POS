
#include "Inventory.h"

#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

int main() {

    Inventory inventory;

    if (!inventory.loadFromCSV("data/products.csv")) {
        cout << "Unable to load inventory!\n";
        return 1;
    }

    const vector<Product>& products = inventory.getProducts();

    // Estimate memory used by vector element storage.
    size_t inventoryMemory =
        products.capacity() * sizeof(Product);

    // Both search algorithms use the same inventory.
    size_t linearAuxiliaryMemory = 0;
    size_t binaryAuxiliaryMemory = 0;

    cout << "===== SMARTSTOCK MEMORY ANALYSIS =====\n\n";

    cout << "Number of products: "
         << products.size() << "\n";

    cout << fixed << setprecision(2);

    cout << "\nInventory memory estimate:\n";
    cout << "Vector element storage: "
         << inventoryMemory / 1024.0 << " KB\n";

    cout << "\nAuxiliary memory comparison:\n";

    cout << "Linear Search: "
         << linearAuxiliaryMemory << " additional bytes\n";

    cout << "Binary Search: "
         << binaryAuxiliaryMemory << " additional bytes\n";

    cout << "\nSpace complexity:\n";
    cout << "Linear Search: O(1)\n";
    cout << "Binary Search: O(1)\n";

    cout << "\nNote: Inventory estimate includes Product object "
         << "storage only.\n";
    cout << "It excludes dynamically allocated string buffers, "
         << "container metadata and other process memory.\n";

    // Save results.
    ofstream output("results/memory_analysis.csv");

    if (!output.is_open()) {
        cout << "\nUnable to save memory results!\n";
        return 1;
    }

    output << "Metric,Memory_KB\n";
    output << "Inventory vector element storage,"
           << inventoryMemory / 1024.0 << "\n";
    output << "Linear Search auxiliary memory,0\n";
    output << "Binary Search auxiliary memory,0\n";

    output.close();

    cout << "\nResults saved to results/memory_analysis.csv\n";

    return 0;
}
