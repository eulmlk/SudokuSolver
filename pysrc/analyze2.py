import numpy as np
import seaborn as sns
import matplotlib.pyplot as plt
from collections import defaultdict


def parse_data(file_path):
    data = []
    with open(file_path, "r") as file:
        # Skip header
        next(file)
        for line in file:
            parts = line.split()
            try:
                n = int(parts[0])
                k = int(parts[1])
                ratio = float(parts[4])
                data.append((n, k, ratio))
            except ValueError:
                print(f"Skipping invalid line: {line.strip()}")
    print(f"Parsed data (first 10 rows): {data[:10]}")
    return data


def average_ratios(data):
    if not data:
        return np.nan

    return sum(data) / len(data)


def standard_deviation(data):
    if not data:
        return np.nan

    avg = average_ratios(data)
    return np.sqrt(sum((x - avg) ** 2 for x in data) / len(data))


def max_ratios(data):
    if not data:
        return np.nan

    return max(data)


def prepare_heatmap_data(data):
    heatmap_dict = defaultdict(lambda: defaultdict(list))
    for n, k, ratio in data:
        heatmap_dict[n][k].append(ratio)

    n_values = sorted(heatmap_dict.keys())
    k_values = sorted(set(k for ratios in heatmap_dict.values() for k in ratios.keys()))

    heatmap_array = np.full((len(n_values), len(k_values)), np.nan)
    for i, n in enumerate(n_values):
        for j, k in enumerate(k_values):
            heatmap_array[i, j] = average_ratios(heatmap_dict[n][k])
            # heatmap_array[i, j] = standard_deviation(heatmap_dict[n][k])
            # heatmap_array[i, j] = max_ratios(heatmap_dict[n][k])

    print(f"n_values: {n_values}")
    print(f"k_values: {k_values}")
    print(f"Heatmap array:\n{heatmap_array}")
    return n_values, k_values, heatmap_array


def plot_heatmap(n_values, k_values, heatmap_array):
    plt.figure(figsize=(10, 8))
    sns.heatmap(
        heatmap_array,
        annot=True,
        fmt=".2f",
        cmap="coolwarm",
        mask=np.isnan(heatmap_array),
        xticklabels=k_values,
        yticklabels=n_values,
        cbar_kws={"label": "Ratio (Observed/Expected)"},
    )
    plt.xlabel("k (Combinations)")
    plt.ylabel("n Values")
    plt.title("Heatmap of Ratios (Observed/Expected)")
    plt.show()


if __name__ == "__main__":
    file_path = "HT_analysis.txt"
    data = parse_data(file_path)
    n_values, k_values, heatmap_array = prepare_heatmap_data(data)
    plot_heatmap(n_values, k_values, heatmap_array)
