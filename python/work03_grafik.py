import sys
import pandas as pd
import matplotlib.pyplot as plt

plt.style.use("seaborn-v0_8-whitegrid")

NAMES = {
    "omp_outer":   "Внешний цикл (static)",
    "omp_dynamic": "Внешний цикл, dynamic(8)",
}
STYLE = {
    "omp_outer":   dict(color="#2a6fdb", marker="o"),
    "omp_dynamic": dict(color="#9c36b5", marker="D"),
}


def load(path):
    """Читает CSV, считает ускорение двумя способами."""
    df = pd.read_csv(path, sep=";")
    seq = df.loc[df.method == "seq", "avg_s"].iloc[0]
    omp = df[df.method != "seq"].copy()
    # ускорение относительно последовательной версии (как в задании)
    omp["speedup"] = seq / omp["avg_s"]
    # ускорение относительно этого же варианта на одном потоке
    base1 = omp[omp.threads == 1].set_index("method")["avg_s"]
    omp["speedup_own"] = omp.apply(lambda r: base1[r.method] / r.avg_s, axis=1)
    return seq, omp


def draw(ax_s, ax_t, path, title):
    seq, omp = load(path)
    threads = sorted(omp["threads"].unique())

    for m, name in NAMES.items():
        g = omp[omp.method == m].sort_values("threads")
        ax_s.plot(g.threads, g.speedup, "-", lw=2, ms=7, label=name, **STYLE[m])
        ax_s.plot(g.threads, g.speedup_own, ":", lw=1.3, alpha=0.8,
                  color=STYLE[m]["color"], label=f"{name}, база: 1 поток OpenMP")
        ax_t.plot(g.threads, g.avg_s, "-", lw=2, ms=7, label=name, **STYLE[m])

    ax_s.plot(threads, threads, "--", color="gray", label="Идеальное ускорение")
    ax_t.axhline(seq, ls=":", color="black", label="Последовательная версия")

    ax_s.set_title(f"{title}: ускорение")
    ax_s.set_ylabel("Ускорение, раз")
    ax_t.set_title(f"{title}: время выполнения")
    ax_t.set_ylabel("Время, с")
    for ax in (ax_s, ax_t):
        ax.set_xticks(threads)
        ax.set_xlabel("Число потоков")
    ax_s.legend(fontsize=7, loc="upper left")
    ax_t.legend(fontsize=8, loc="center right")


if len(sys.argv) != 3:
    sys.exit("Использование: python work03_grafik.py results_debug3.csv results_release3.csv")

fig, axes = plt.subplots(2, 2, figsize=(12, 9))
draw(axes[0, 0], axes[1, 0], sys.argv[1], "Debug")
draw(axes[0, 1], axes[1, 1], sys.argv[2], "Release")
fig.suptitle("Двумерное интегрирование, метод трапеций, OpenMP", fontsize=15)
fig.tight_layout()
fig.savefig("speedup3.png", dpi=200)
plt.show()