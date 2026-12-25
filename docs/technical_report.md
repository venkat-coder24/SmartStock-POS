# SMARTSTOCK POS
## Intelligent Retail Billing and Inventory Management System

**Subject:** Data Structures Using C++  
**Project:** Retail Billing and Inventory Management  
**Language:** C++17  
**Dataset Size:** 10,000 Products  
**Project Type:** Modular Console-Based Application

---

# 1. Abstract

SmartStock POS is an intelligent retail billing and inventory management system developed using C++17 and fundamental data structures. The system is designed to simplify retail store operations by providing product registration, inventory management, barcode-based product searching, cart management, billing, invoice generation, sales analytics and smart reorder recommendations.

The project uses a sorted vector for product storage, an unordered map for cart management and a priority queue for reorder recommendations. Linear search and binary search are implemented and experimentally compared using a dataset containing 10,000 products.

The experimental results demonstrate that binary search provides significantly faster product retrieval than linear search for the tested dataset. The system also includes automated testing and memory analysis to evaluate correctness and performance.

---

# 2. Problem Statement

Retail stores need an efficient system to manage large numbers of products, process customer purchases and monitor stock availability.

Traditional manual billing and inventory management can result in:
- Slow product searching.
- Incorrect billing calculations.
- Inventory inconsistencies.
- Overselling when stock is insufficient.
- Difficulty identifying popular products.
- Delays in identifying products that need restocking.

SmartStock POS addresses these problems through an organized data structure-based solution.

## 2.1 Objectives

The main objectives are:

1. Register and maintain product information.
2. Search products using unique barcodes.
3. Add and remove products from the shopping cart.
4. Calculate discounts, GST and final billing amounts.
5. Prevent purchases exceeding available stock.
6. Automatically update inventory after successful checkout.
7. Generate and save customer invoices.
8. Analyse sales records and identify popular products.
9. Generate reorder recommendations for low-stock products.
10. Compare linear and binary search performance.

## 2.2 Functional Requirements

Each product contains the following information:

| Field | Description |
|---|---|
| Barcode | Unique product identifier |
| Description | Product name and details |
| Price | Product unit price |
| Stock | Available quantity |
| Discount | Discount percentage |
| Tax | Applicable tax percentage |

The application provides product billing, checkout, sales analytics, inventory display, reorder recommendations, product registration (menu option 6) and barcode product search (menu option 7). Numeric menu and quantity inputs are validated so non-numeric entries are rejected and re-prompted.

---

# 3. Data Structure Selection and Justification

Different data structures were considered based on the operations required by the application.

## 3.1 Vector for Inventory

A vector is used to store product records.

**Reasons for selection:**
- Dynamic storage for a large number of products.
- Efficient sequential traversal.
- Supports sorting by barcode.
- Allows binary search using sorted data.
- Provides constant-time access using an index.

Products are maintained in sorted barcode order. When a new product is registered, its appropriate position is determined using binary search.

**Complexities:**

- Access by index: O(1)
- Linear search: O(n)
- Binary search: O(log n)
- Insertion into a sorted vector: O(n) due to element shifting.

## 3.2 Unordered Map for Shopping Cart

An unordered map stores the barcode and quantity of each product in the cart.

**Reasons for selection:**
- Fast average-case insertion and lookup.
- Prevents duplicate cart entries for repeated scans.
- Makes quantity updates convenient.

Repeated barcode scans increase the quantity of the existing cart entry instead of creating separate entries.

**Average-case complexities:**

- Insertion: O(1)
- Lookup: O(1)
- Removal: O(1)

Worst-case operations can take O(n).

## 3.3 Priority Queue for Reorder Management

A priority queue is used to organize products requiring restocking.

Products with lower current stock receive higher priority.

The system classifies products as:
- CRITICAL: Stock is zero.
- HIGH: Stock is between 1 and 5.
- LOW: Stock is between 6 and the configured threshold.

The default reorder threshold is 20 units and the target stock level is 50 units.

The recommended reorder quantity is calculated as:

Reorder Quantity = Target Stock - Current Stock

**Complexities:**

- Insertion: O(log n)
- Removal of highest-priority element: O(log n)
- Access to highest-priority element: O(1)


## 3.4 Candidate Data Structures and Comparison

Before selecting the final data structures, different alternatives were considered based on the operations performed by the application.

| Operation | Candidate Data Structure | Advantages | Limitations |
|---|---|---|---|
| Inventory storage | Array | Simple and direct access | Fixed size and less flexible |
| Inventory storage | Linked List | Dynamic insertion and deletion | Sequential searching is slower |
| Inventory storage | Vector | Dynamic storage, indexing and sorting | Insertion may require shifting elements |
| Shopping cart | Vector | Simple storage and traversal | Searching and updating quantities require traversal |
| Shopping cart | Unordered Map | Fast average-case lookup and insertion | Does not maintain sorted order |
| Reorder management | Sorted Vector | Easy to display ordered products | Insertion may require shifting elements |
| Reorder management | Priority Queue | Efficient priority-based retrieval | Does not support direct access to every element |

### Final Selection

The following data structures were selected:

1. **Vector:** Selected for inventory because it supports dynamic storage, efficient indexing and binary search after sorting products by barcode.
2. **Unordered Map:** Selected for shopping cart management because barcode-based lookup and quantity updates take O(1) average time.
3. **Priority Queue:** Selected for reorder management because products requiring urgent restocking can be retrieved according to priority efficiently.

These selections provide a suitable balance between searching, updating, storage and prioritization operations.

## 3.5 Pseudocode of Major Operations

### A. Inventory Search

**Binary Search**

```text
BEGIN
    INPUT barcode
    SET low = 0
    SET high = inventory size - 1

    WHILE low <= high
        SET mid = (low + high) / 2

        IF inventory[mid].barcode == barcode
            RETURN product
        ELSE IF inventory[mid].barcode < barcode
            SET low = mid + 1
        ELSE
            SET high = mid - 1
        END IF
    END WHILE

    RETURN NOT FOUND
END
```

**Time Complexity:** O(log n)

### B. Shopping Cart Management

```text
BEGIN
    INPUT barcode and quantity

    SEARCH product in inventory

    IF product does not exist
        DISPLAY invalid barcode
        STOP
    END IF

    IF quantity <= 0
        DISPLAY invalid quantity
        STOP
    END IF

    CHECK available stock

    IF requested quantity exceeds available stock
        DISPLAY insufficient stock
        STOP
    END IF

    IF barcode already exists in cart
        INCREASE existing cart quantity
    ELSE
        INSERT barcode and quantity into cart
    END IF

    DISPLAY updated cart
END
```
**Average Time Complexity:**
- Inventory product lookup: O(log n)
- Cart lookup and quantity update: O(1) average case.
- Overall cart addition: O(log n) average case.

### C. Reorder Prioritization

```text
BEGIN
    CREATE an empty priority queue
    FOR EACH product in inventory

        IF product stock is below reorder threshold

            CALCULATE reorder quantity
            SET priority based on current stock

            INSERT product and priority
            INTO priority queue

        END IF

    END FOR

    WHILE priority queue is not empty

        GET highest-priority product
        DISPLAY product details and reorder quantity
        REMOVE highest-priority product

    END WHILE
END
```
**Time Complexity:**
- Inventory traversal: O(n)
- Priority queue insertion and removal: O(k log k), where k is the number of products requiring reorder.
- Overall: O(n + k log k), with O(n log n) worst-case complexity.

---

## 3.6 Data Structure Summary

| Data Structure | Application | Purpose |
|---|---|---|
| Vector | Inventory | Store product records |
| Unordered Map | Shopping cart | Store barcode and quantity |
| Priority Queue | Reorder management | Prioritize low-stock products |

---

# 4. System Architecture and Implementation

SmartStock POS follows a modular programming approach. Each major operation is implemented in a separate class with corresponding header and source files.

## 4.1 Module Description

### Product Module

Files:
- include/Product.h
- src/Product.cpp

Responsibilities:
- Store product information.
- Initialize product objects.
- Provide getter methods.
- Update stock.
- Display product details.

### Inventory Module

Files:
- include/Inventory.h
- src/Inventory.cpp

Responsibilities:
- Add products.
- Prevent duplicate barcodes.
- Perform linear and binary searches.
- Update stock quantities.
- Load products from CSV.
- Save inventory to CSV.

### Cart Module

Files:
- include/Cart.h
- src/Cart.cpp

Responsibilities:
- Add products to the cart.
- Validate product availability.
- Consolidate repeated barcode scans.
- Remove cart items.
- Clear the cart.
- Display cart details.

### Billing Module

Files:
- include/Billing.h
- src/Billing.cpp

Responsibilities:
- Validate cart contents.
- Calculate product discounts.
- Calculate applicable GST.
- Generate invoices.
- Record successful sales.
- Deduct purchased quantities from stock.

### Analytics Module

Files:
- include/Analytics.h
- src/Analytics.cpp

Responsibilities:
- Load saved sales records.
- Generate daily sales reports.
- Identify popular products.
- Calculate overall sales summaries.

### Reorder Manager Module

Files:
- include/ReorderManager.h
- src/ReorderManager.cpp

Responsibilities:
- Identify low-stock products.
- Calculate recommended reorder quantities.
- Prioritize products according to stock levels.
- Display reorder alerts.

## 4.2 Application Workflow

1. The application loads product records from products.csv.
2. The user selects an operation from the main menu.
3. For billing, products are searched using their barcodes.
4. Selected products are added to the shopping cart.
5. The cart validates quantities against available stock.
6. During checkout, discounts and taxes are calculated.
7. An invoice is generated and sales information is recorded.
8. Inventory stock is updated.
9. Sales analytics and reorder recommendations can be accessed through the main menu.
10. Product registration validates all six product fields, rejects commas in CSV text fields, prevents duplicate barcodes and saves the updated inventory.
11. Product search uses the inventory binary-search implementation and displays the matching product.

## 4.3 Dataset Generation

A Python script is used to generate the product dataset.

Dataset file: data/products.csv

Total product records: 10,000.

The dataset contains products from categories such as:
- Electronics
- Groceries
- Stationery
- Home Appliances
- Personal Care

The generated records contain barcodes, descriptions, prices, stock quantities, discounts and tax rates.

The dataset is synthetic and is intended for development and performance testing.

---

# 5. Testing and Validation

Testing was performed to verify the correctness of the application and its major operations.

## 5.1 Automated Core Tests

The automated core test program tests product creation, inventory operations, searching and cart management. A separate checkout regression test verifies stock boundaries, discount edge cases and empty/rejected cart behaviour.

| Test Case | Expected Behaviour | Result |
|---|---|---|
| Product creation | Create a valid product | PASS |
| Product insertion | Add products to inventory | PASS |
| Duplicate barcode | Reject duplicate product | PASS |
| Linear search | Find product by barcode | PASS |
| Binary search | Find product by barcode | PASS |
| Stock update | Update valid stock | PASS |
| Cart addition | Add product to cart | PASS |
| Repeated scans | Consolidate quantities | PASS |
| Invalid quantity | Reject invalid quantity | PASS |
| Overselling | Prevent insufficient-stock purchase | PASS |
| Invalid barcode | Reject unknown product | PASS |
| Cart removal | Remove selected item | PASS |
| Empty cart validation | Validate empty cart | PASS |
| Cart clearing | Clear all cart items | PASS |

**Automated core test result: 14 out of 14 tests passed in the existing core test suite.**

## 5.2 Checkout Regression Tests

The additional checkout test program covers the following cases:

| Test Case | Expected Behaviour | Result |
|---|---|---|
| Exact available stock | Accept purchase equal to available stock and reduce stock to zero | PASS |
| 0% discount | Apply no discount and calculate the full amount | PASS |
| 100% discount | Apply full discount and produce zero taxable amount | PASS |
| Empty cart | Reject checkout without creating an invoice | PASS |
| Rejected add then checkout | Reject over-stock cart addition and reject checkout of the still-empty cart | PASS |

The invoice now records a generated invoice number, transaction date and time.


## 5.3 Reorder Management Test

The reorder management module was tested using three sample products.

| Product | Current Stock | Reorder Quantity | Priority |
|---|---:|---:|---|
| Wireless Mouse | 0 | 50 | CRITICAL |
| Keyboard | 3 | 47 | HIGH |
| USB Cable | 15 | 35 | LOW |

Total products requiring reorder: 3.

The results confirm that products are identified and prioritized according to their stock levels.

## 5.4 Billing and Sales Analytics Test

A successful checkout was performed using the Wireless Mouse product.

The recorded sales information was:

| Metric | Value |
|---|---:|
| Quantity purchased | 2 |
| Unit price | Rs. 3712.92 |
| Discount | 5% |
| GST | 12% |
| Final bill amount | Rs. 7901.09 |

The sales record was saved successfully, and the inventory quantity was reduced after checkout.

The sales analytics module was also verified.

Overall sales results from the recorded test data:

| Metric | Value |
|---|---:|
| Unique products sold | 1 |
| Total quantity sold | 3 |
| Total revenue | Rs. 11851.64 |

The popular products report correctly identified Wireless Mouse as the most popular product in the recorded sales data.

---

# 6. Performance Analysis

The project compares the actual `Inventory::linearSearch()` and `Inventory::binarySearch()` methods using the same inventory dataset and identical queries.

## 6.1 Experimental Setup

- Number of products: 10,000
- Total search queries: 6,000
- Both algorithms were tested using the same query set.
- Binary search was performed on the sorted inventory.
- The benchmark was compiled using C++17 with optimization enabled.

## 6.2 Search Performance Results

| Measurement | Linear Search | Binary Search |
|---|---:|---:|
| Number of products | 10,000 | 10,000 |
| Total queries | 6,000 | 6,000 |
| Total time (microseconds) | 410715 | 2367.9 |
| Average time (microseconds) | 68.4525 | 0.39465 |
| Time complexity | O(n) | O(log n) |
| Auxiliary space | O(1) | O(1) |

## 6.3 Performance Comparison

The measured total execution times were:

Linear Search = 410715 microseconds

Binary Search = 2367.9 microseconds

Speedup:

Speedup = Linear Search Time / Binary Search Time

Speedup = 410715 / 2367.9

Speedup ≈ 173.4

Binary search was approximately 173.4 times faster than linear search in this experiment.

This demonstrates the advantage of maintaining sorted inventory records and using binary search for barcode-based retrieval.

The benchmark values are experimental measurements and may vary depending on hardware, compiler settings and system load.

**Benchmark graph (logarithmic Y-axis):** results/search_performance.png

---

# 7. Memory Analysis

Memory analysis was performed using a dataset containing 10,000 products.

## 7.1 Measured Results

| Metric | Memory Usage |
|---|---:|
| Inventory vector element storage | 1536 KB |
| Linear search auxiliary memory | 0 bytes |
| Binary search auxiliary memory | 0 bytes |

The estimated vector element storage is 1536 KB.

Both linear search and binary search use constant auxiliary space in the implemented iterative algorithms.

## 7.2 Space Complexity

| Operation | Space Complexity |
|---|---|
| Linear Search | O(1) |
| Binary Search | O(1) |

**Note:** The inventory memory estimate includes Product object storage only. It excludes dynamically allocated string buffers, vector capacity overhead, container metadata and other process memory. The auxiliary memory figures describe the search algorithms, not the complete application's memory usage.

**Memory comparison graph:** results/memory_analysis.png

**Memory results file:** results/memory_analysis.csv

---

# 8. Advantages and Limitations

## 8.1 Advantages

- Supports a dataset of 10,000 products.
- Provides efficient barcode-based product searching.
- Prevents duplicate product registration.
- Prevents overselling through stock validation.
- Consolidates repeated barcode scans.
- Automatically calculates discounts and GST.
- Generates invoice files.
- Maintains sales records for analytics.
- Identifies popular products.
- Prioritizes products requiring restocking.
- Uses modular C++ programming and reusable classes.

## 8.2 Limitations

- The application currently uses a console-based interface.
- The product and sales data are stored in CSV files.
- The generated dataset is synthetic.
- The reorder recommendation uses fixed stock thresholds rather than machine-learning-based demand forecasting.
- Benchmark results depend on the execution environment.
- The current memory analysis estimates object storage rather than total process memory.
- The application does not provide multi-user or concurrent transaction support.

---

# 9. Future Enhancements

The following improvements can be introduced in future versions:

1. Develop a graphical user interface for easier interaction.
2. Integrate a relational database for persistent storage.
3. Implement advanced demand forecasting using historical sales.
4. Add supplier management and automatic purchase order generation.
5. Introduce role-based access for administrators and cashiers.
6. Add barcode scanner hardware integration.
7. Improve transaction recovery and data consistency.
8. Generate graphical sales trend reports.

---

# 10. Conclusion

SmartStock POS demonstrates the practical application of data structures and algorithms in retail billing and inventory management.

The system successfully integrates vectors, unordered maps and priority queues to support inventory storage, cart operations and reorder recommendations.

The implementation includes automated core tests, checkout regression tests, billing operations, sales analytics and reorder management. The core suite contains 14 tests; the checkout suite adds five cases for exact stock, discount boundaries, empty carts and rejected additions. The reorder test checks product prioritization.

The search benchmark using 10,000 products showed that binary search was approximately 173.4 times faster than linear search in the measured experiment.

The project highlights the importance of selecting suitable data structures to improve application efficiency, scalability and reliability in real-world retail systems.
