
import csv
import random

random.seed(42)

categories = {
    "Electronics": [
        "Wireless Mouse", "Keyboard", "USB Cable",
        "Bluetooth Speaker", "Headphones", "Webcam",
        "Power Bank", "USB Hub"
    ],
    "Groceries": [
        "Rice Bag", "Cooking Oil", "Sugar",
        "Wheat Flour", "Tea Powder", "Coffee Powder"
    ],
    "Stationery": [
        "Notebook", "Pen Pack", "Pencil Box",
        "Marker", "Eraser Pack", "Stapler"
    ],
    "Home Appliances": [
        "Electric Kettle", "Mixer Grinder",
        "Table Fan", "LED Bulb", "Iron Box"
    ],
    "Personal Care": [
        "Shampoo", "Soap Pack", "Toothpaste",
        "Face Wash", "Body Lotion"
    ]
}

with open("data/products.csv", "w", newline="") as file:
    writer = csv.writer(file)

    writer.writerow([
        "barcode",
        "description",
        "price",
        "stock",
        "discount",
        "tax"
    ])

    barcode_number = 100000000001

    for i in range(10000):
        category = random.choice(list(categories.keys()))
        product_name = random.choice(categories[category])

        description = f"{product_name} - {category} Model {i + 1}"
        price = round(random.uniform(20, 5000), 2)
        stock = random.randint(0, 500)
        discount = random.choice([0, 5, 10, 15, 20])
        tax = random.choice([5, 12, 18, 28])

        writer.writerow([
            str(barcode_number),
            description,
            price,
            stock,
            discount,
            tax
        ])

        barcode_number += 1

print("Successfully generated 10,000 products!")
print("File: data/products.csv")
