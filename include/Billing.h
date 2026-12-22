
#ifndef BILLING_H
#define BILLING_H

#include "Cart.h"
#include <string>

using namespace std;

class Billing {
public:
    bool checkout(
        Inventory& inventory,
        Cart& cart,
        const string& invoiceFilename
    );
};

#endif
