
import csv
import matplotlib.pyplot as plt

algorithms = []
execution_times = []

with open("results/search_benchmark.csv", "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        algorithms.append(row["Algorithm"])
        execution_times.append(float(row["TotalTime_us"]))

plt.figure(figsize=(9, 5))

bars = plt.bar(algorithms, execution_times)

plt.title("Linear Search vs Binary Search Performance")
plt.xlabel("Searching Algorithm")
plt.ylabel("Total Execution Time (microseconds)")

plt.bar_label(
    bars,
    labels=[f"{value:,.2f} µs" for value in execution_times],
    padding=5
)

plt.tight_layout()
plt.savefig("results/search_performance.png", dpi=300)

print("Graph saved to results/search_performance.png")

plt.show()
