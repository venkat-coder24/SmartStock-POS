
#ifndef REORDERMANAGER_H
#define REORDERMANAGER_H

#include "Inventory.h"
#include <queue>
#include <string>

using namespace std;

class ReorderManager {

private:
    struct ReorderAlert {
        string barcode;
        string description;
        int currentStock;
        int reorderQuantity;
    };

    struct ComparePriority {
        bool operator()(const ReorderAlert& a,
                        const ReorderAlert& b) const {
            return a.currentStock > b.currentStock;
        }
    };

public:
    void displayAlerts(
        const Inventory& inventory,
        int threshold = 20,
        int targetStock = 50
    ) const;
};

#endif
