import numpy as np
import matplotlib.pyplot as plt
import polars as pl

transpose_path = "data/block_transpose.csv"
data = pl.read_csv(transpose_path)

types = data["type"].unique(maintain_order=True).to_list()
n_col = 4
n_row = int(np.ceil(len(types) / n_col))

# Fix 1: layout="constrained" stops all text/legend/title overlaps
fig, axes = plt.subplots(n_row, n_col, figsize=(16, 4.2 * n_row), layout="constrained")
axes = axes.flatten()

for ax, typename in zip(axes, types):
    subtable = data.filter(pl.col("type") == typename).sort(["B", "N"])

    # Fix 2: .unique(maintain_order=True) so each B is plotted ONCE
    for b in subtable["B"].unique(maintain_order=True).to_list():
        line = subtable.filter(pl.col("B") == b)
        ax.plot(
            line["N"].to_list(),
            line["ms"].to_list(),
            marker="o",
            markersize=4,
            label=f"B={b}",
        )

    ax.set_title(typename)
    ax.set_xlabel("N (matrix dim)")
    ax.set_ylabel("Time (ms)")
    ax.set_xscale("log", base=2)
    ax.set_yscale("log")
    ax.grid(True, which="both", alpha=0.3)

for ax in axes[len(types) :]:
    ax.set_visible(False)

handles, labels = axes[0].get_legend_handles_labels()
fig.legend(
    handles,
    labels,
    loc="outside upper center",
    ncol=len(labels),
    frameon=False,
    fontsize=11,
)

fig.suptitle(
    "In-Place Blocked Transpose: Runtime vs. N by Type & Block Size B",
    fontsize=14,
)

winners = data.sort("ms").group_by(["type", "N"]).first().sort(["type", "N"])
print(winners)

top_b_per_type = (
    winners.group_by(["type", "B"])
    .len()  # number of N values where this B won
    .rename({"len": "wins"})
    .sort(["type", "wins"], descending=[False, True])
)
print(top_b_per_type)
with_ratio = data.with_columns(
    (pl.col("ms") / pl.col("ms").min().over(["type", "N"])).alias("ratio_to_best")
)
summary = (
    with_ratio.filter(pl.col("N") >= 512)
    .group_by(["type", "B"])
    .agg(
        [
            pl.col("ratio_to_best").mean().alias("avg_slowdown"),
            pl.col("ratio_to_best").max().alias("worst_slowdown"),
        ]
    )
    .sort(["type", "avg_slowdown"])
)

with pl.Config(tbl_rows=-1):
    print(summary)
plt.savefig("build/transpose_sweep.png", dpi=150)
plt.show()
