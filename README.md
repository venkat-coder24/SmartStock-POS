# SmartStock POS
## Intelligent Retail Billing and Inventory Management System

SmartStock POS is a C++17-based retail billing and inventory management application designed to manage products, process customer purchases, generate invoices, analyse sales and recommend stock replenishment.

The application uses efficient data structures and algorithms to support retail operations with a dataset of 10,000 products.

## Features

- Product registration and inventory management.
- Numeric input validation and recovery from non-numeric menu input.
- Barcode-based product searching.
- Linear search and binary search.
- Shopping cart management.
- Duplicate barcode scan consolidation.
- Discount and GST calculation.
- Overselling prevention.
- Automatic inventory stock updates.
- Invoice generation.
- Daily sales reports.
- Popular product identification.
- Overall sales summary.
- Smart reorder recommendations.
- Search performance benchmarking.
- Memory analysis.

## Technologies Used

- C++17
- Python 3
- STL (Standard Template Library)
- CSV file handling
- GitHub Codespaces
- Matplotlib for benchmark visualization

## Data Structures Used

| Data Structure | Application |
|---|---|
| Vector | Product inventory |
| Unordered Map | Shopping cart |
| Priority Queue | Reorder recommendations |

## Project Structure

```text
SmartStock-POS/
│
├── include/
│   ├── Product.h
│   ├── Inventory.h
│   ├── Cart.h
│   ├── Billing.h
│   ├── Analytics.h
│   └── ReorderManager.h
│
├── src/
│   ├── main.cpp
│   ├── Product.cpp
│   ├── Inventory.cpp
│   ├── Cart.cpp
│   ├── Billing.cpp
│   ├── Analytics.cpp
│   └── ReorderManager.cpp
│
├── data/
│   ├── generate_products.py
│   ├── products.csv
│   └── sales.csv
│
├── tests/
│   ├── test_smartstock.cpp
│   ├── test_reorder.cpp
│   └── test_cases.md
│
├── benchmarks/
│   ├── search_benchmark.cpp
│   ├── memory_analysis.cpp
│   ├── benchmark.cpp
│   └── plot_benchmark.py
│
├── results/
│   ├── invoices/
│   ├── search_benchmark.csv
│   ├── memory_analysis.csv
│   └── search_performance.png
│
├── docs/
│   └── technical_report.md
│
└── README.md
```

## Requirements

- C++ compiler supporting C++17.
- Python 3 (for dataset generation and graph plotting).
- Matplotlib Python package (for benchmark visualization).

## Dataset Generation

To generate the product dataset:

```bash
python3 data/generate_products.py
```

This generates 10,000 synthetic product records in `data/products.csv`.

**Note:** Regenerating the dataset resets its product stock values. Back up the existing dataset first if you want to preserve stock changes from checkout testing.

## Compilation

Compile the complete application using:

```bash
g++ -std=c++17 -O2 -Iinclude src/main.cpp src/Product.cpp src/Inventory.cpp src/Cart.cpp src/Billing.cpp src/Analytics.cpp src/ReorderManager.cpp -o smartstock
```

## Execution

Run the application:

```bash
./smartstock
```

## Main Menu

The application provides the following operations:

1. Product Billing and Checkout
2. Sales Analytics
3. Smart Reorder Recommendations
4. Display Inventory
5. Exit
6. Register Product
7. Search Product

## Automated Testing

Compile the core automated test program:

```bash
g++ -std=c++17 -Iinclude tests/test_smartstock.cpp src/Product.cpp src/Inventory.cpp src/Cart.cpp -o test_smartstock
```

Run:

```bash
./test_smartstock
```

Compile the reorder test:

```bash
g++ -std=c++17 -Iinclude tests/test_reorder.cpp src/Product.cpp src/Inventory.cpp src/ReorderManager.cpp -o test_reorder
```

Run:

```bash
./test_reorder
```

Compile the checkout regression tests:

```bash
g++ -std=c++17 -Iinclude tests/test_checkout.cpp src/Product.cpp src/Inventory.cpp src/Cart.cpp src/Billing.cpp -o test_checkout
```

Run:

```bash
./test_checkout
```

The checkout tests cover exact-stock purchases, 0% and 100% discounts, empty-cart checkout, and a rejected cart addition followed by checkout. Temporary invoice files are written under `tests/tmp/`; the original sales history is restored after the test run.

## Performance Benchmark

Compile the search benchmark:

```bash
g++ -std=c++17 -O2 -Iinclude benchmarks/search_benchmark.cpp src/Product.cpp src/Inventory.cpp -o search_benchmark
```

Run:

```bash
./search_benchmark
```

The benchmark calls the `Inventory::linearSearch()` and `Inventory::binarySearch()` implementations directly using the same 10,000-product dataset and query set. Results are saved in `results/search_benchmark.csv`.

Generate the performance graph:

```bash
python3 benchmarks/plot_benchmark.py
```

## Memory Analysis

Compile:

```bash
g++ -std=c++17 -O2 -Iinclude benchmarks/memory_analysis.cpp src/Product.cpp src/Inventory.cpp -o memory_analysis
```

Run:

```bash
./memory_analysis
```

The results are saved in `results/memory_analysis.csv`.

## Experimental Results

The recorded search benchmark produced the following results:

| Metric | Linear Search | Binary Search |
|---|---:|---:|
| Total execution time | 311584 µs | 1692.36 µs |
| Average execution time | 51.9307 µs | 0.28206 µs |
| Time complexity | O(n) | O(log n) |
| Auxiliary space | O(1) | O(1) |

Binary search was approximately 184 times faster in the recorded experiment.

The inventory memory analysis estimated 1536 KB for vector element storage, excluding dynamically allocated string buffers and other overhead.

## Documentation

Refer to `docs/technical_report.md` for the detailed project report, including architecture, data structure selection, testing, performance analysis and memory analysis.

## Author

SmartStock POS  
Data Structures Using C++ Project  
C++17 Implementation
