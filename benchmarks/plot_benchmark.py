import csv
import matplotlib.pyplot as plt

# ---------------- SEARCH PERFORMANCE GRAPH ----------------
algorithms = []
execution_times = []

with open("results/search_benchmark.csv", "r", newline="") as file:
    reader = csv.DictReader(file)
    for row in reader:
        algorithms.append(row["Algorithm"])
        execution_times.append(float(row["TotalTime_us"]))

plt.figure(figsize=(9, 5))
bars = plt.bar(algorithms, execution_times)
plt.yscale("log")  # Makes both large and small execution times visible.
plt.title("Linear Search vs Binary Search Performance (Log Scale)")
plt.xlabel("Searching Algorithm")
plt.ylabel("Total Execution Time (microseconds, logarithmic scale)")
plt.bar_label(bars, labels=[f"{value:,.2f} µs" for value in execution_times], padding=5)
plt.tight_layout()
plt.savefig("results/search_performance.png", dpi=300)
plt.close()
print("Search performance graph saved to results/search_performance.png")

# ---------------- MEMORY COMPARISON GRAPH ----------------
metrics = []
memory_kb = []
labels = []

with open("results/memory_analysis.csv", "r", newline="") as file:
    reader = csv.DictReader(file)
    for row in reader:
        metrics.append(row["Metric"])
        value_kb = float(row["Memory_KB"])
        memory_kb.append(value_kb)
        labels.append(f"{value_kb:g} KB" if value_kb else "0 KB")

plt.figure(figsize=(10, 5.5))
bars = plt.bar(metrics, memory_kb)
plt.title("SmartStock POS Memory Usage Comparison")
plt.xlabel("Memory Metric")
plt.ylabel("Estimated Memory Usage (KB)")
plt.xticks(rotation=12, ha="right")
plt.bar_label(bars, labels=labels, padding=4)
plt.ylim(0, max(memory_kb) * 1.18 if max(memory_kb) > 0 else 1)
plt.tight_layout()
plt.savefig("results/memory_analysis.png", dpi=300)
plt.close()
print("Memory analysis graph saved to results/memory_analysis.png")
