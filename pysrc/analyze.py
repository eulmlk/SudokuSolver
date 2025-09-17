import math
import os
import matplotlib.pyplot as plt


def combination(n, k):
    """Calculate C(n, k)."""
    if k > n or k < 0:
        return 0
    return math.comb(n, k)


def analyze_data(file_path="HT"):
    if not os.path.exists(file_path):
        raise FileNotFoundError(f"The file {file_path} does not exist.")

    data = []
    with open(file_path, "r") as file:
        for line in file:
            parts = line.strip().split()
            if len(parts) != 3:
                continue  # Skip malformed lines
            try:
                n, k, t = map(int, parts)
                data.append((n, k, t))
            except ValueError:
                continue

    # Analyze the data
    discrepancies = []
    for n, k, t in data:
        expected_complexity = (n * combination(n, k)) ** 2 * k
        ratio = t / expected_complexity if expected_complexity > 0 else float("inf")
        discrepancies.append((n, k, t, expected_complexity, ratio))

    # Display discrepancies
    print(f"{'n':<5} {'k':<5} {'t':<10} {'expected':<15} {'ratio':<10}")
    for n, k, t, expected, ratio in discrepancies[
        :50
    ]:  # Display first 50 entries for brevity
        print(f"{n:<5} {k:<5} {t:<10} {expected:<15.2f} {ratio:<10.2f}")

    # Plot the data
    plot_data(discrepancies)
    export_data(discrepancies)


def plot_data(discrepancies):
    ns, ks, ts, expected_values, ratios = zip(*discrepancies)
    plt.scatter(expected_values, ts, alpha=0.5)
    plt.plot(expected_values, expected_values, color="red", label="y=x (Expected)")
    plt.xlabel("Expected Complexity (n * C(n, k)^2)")
    plt.ylabel("Observed Iteration Count (t)")
    plt.legend()
    plt.title("Observed vs Expected Complexity")
    plt.show()


def export_data(discrepancies):
    with open("HT_analysis.txt", "w") as file:
        for n, k, t, expected, ratio in discrepancies:
            file.write(f"{n} {k} {t} {expected} {ratio}\n")


if __name__ == "__main__":
    analyze_data()
