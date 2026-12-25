
# SmartStock POS - Test Cases

## 1. Normal Test Cases

| Test ID | Test Description | Expected Result |
|---|---|---|
| TC01 | Add a valid product | Product added successfully |
| TC02 | Search using an existing barcode | Correct product displayed |
| TC03 | Add product to cart | Quantity added successfully |
| TC04 | Add same product multiple times | Quantities consolidated |
| TC05 | Complete checkout | Invoice generated successfully |
| TC06 | Generate daily sales report | Revenue and items displayed |

## 2. Invalid and Empty Test Cases

| Test ID | Test Description | Expected Result |
|---|---|---|
| TC07 | Search for unavailable barcode | Product not found |
| TC08 | Add zero quantity | Operation rejected |
| TC09 | Add negative quantity | Operation rejected |
| TC10 | Checkout with empty cart | Checkout rejected |
| TC11 | Load unavailable CSV file | Error message displayed |
| TC12 | Add duplicate product barcode | Duplicate rejected |

## 3. Boundary Test Cases

| Test ID | Test Description | Expected Result |
|---|---|---|
| TC13 | Purchase exact available stock | Checkout successful |
| TC14 | Purchase more than available stock | Checkout rejected |
| TC15 | Product with zero stock | Purchase rejected |
| TC16 | Product with 0% discount | No discount applied |
| TC17 | Product with 100% discount | Full discount applied |

## 4. Stress Test Cases

| Test ID | Test Description | Expected Result |
|---|---|---|
| TC18 | Load 10,000 products | All valid products loaded |
| TC19 | Search 10,000 products using linear search | Correct search result |
| TC20 | Search 10,000 products using binary search | Correct search result |
| TC21 | Perform 6,000 benchmark queries | Execution times recorded |
| TC22 | Generate analytics for sales history | Summary generated successfully |

## 5. Checkout Regression Test Results

| Test ID | Test Description | Expected Result | Actual Result |
|---|---|---|---|
| TC23 | Purchase exact available stock and checkout | Checkout succeeds and stock becomes zero | PASS |
| TC24 | Checkout with 0% discount | No discount; correct total | PASS |
| TC25 | Checkout with 100% discount | Full discount; grand total is zero | PASS |
| TC26 | Checkout with empty cart | Checkout rejected; no invoice created | PASS |
| TC27 | Reject an over-stock add, then checkout | Add rejected; cart remains empty; checkout rejected | PASS |

**Checkout regression result: 5 out of 5 tests passed.**

## 6. Performance Test Results

Dataset size: 10,000 products

Total queries per algorithm: 6,000

| Algorithm | Execution Time |
|---|---:|
| Linear Search | 311584 µs |
| Binary Search | 1692.36 µs |

Binary search performed approximately 184.1 times faster than linear search in this experiment.

## 7. Conclusion

The test plan covers normal operations, invalid inputs, boundary conditions and large datasets. The benchmark demonstrates the performance advantage of binary search for the sorted product inventory.
