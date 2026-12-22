import csv, math, collections
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

data = collections.defaultdict(list)
for r in csv.DictReader(open("results.csv")):
    data[r["input"]].append(r)

fig, ax = plt.subplots(1, 3, figsize=(15, 4.5))
for kind, rows in data.items():
    n = [int(r["n"]) for r in rows]
    t = [float(r["bitonic_ns"]) for r in rows]
    ax[0].loglog(n, t, marker="o", ms=3, label=kind)
    ax[1].semilogx(n, [y / int(r["comparisons"]) for y, r in zip(t, rows)], marker="o", ms=3, label=kind)
rows = data["random"]
n = [int(r["n"]) for r in rows]
for col, label in [("bitonic_ns", "bitonic"), ("std_sort_ns", "std::sort")]:
    ax[2].loglog(n, [float(r[col]) for r in rows], marker="o", ms=3, label=label)
for a, title, y in zip(ax, ["Bitonic sort time", "Time per comparator", "Random input"],
                       ["ns", "ns / comparison", "ns"]):
    a.set(title=title, xlabel="n", ylabel=y)
    a.legend()
    a.grid(alpha=.3)
fig.tight_layout()
fig.savefig("bitonic_plots.png", dpi=150)
