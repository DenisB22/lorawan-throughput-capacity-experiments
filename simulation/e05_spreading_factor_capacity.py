"""E05 spreading-factor capacity projection.

This script extends the measured E05 experiment with an analytical LoRaWAN
capacity estimate. It keeps the E05 radio assumptions fixed and varies only
the LoRaWAN data-rate / spreading-factor pair.
"""

from __future__ import annotations

import csv
import math
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

from lorawan_airtime import calculate_airtime


OUTPUT_DIR = Path("05-results/2026-06-26-e05-spreading-factor/simulation")
NODE_COUNTS = [1, 10, 50, 100, 250, 500]
SCENARIOS = [
    {"dr": "DR5", "sf": 7},
    {"dr": "DR4", "sf": 8},
    {"dr": "DR3", "sf": 9},
    {"dr": "DR2", "sf": 10},
]
APP_PAYLOAD_BYTES = 12
LORAWAN_OVERHEAD_BYTES = 13
MESSAGE_PERIOD_S = 60.0
CHANNEL_COUNT = 3
PDR_THRESHOLD = 0.90


def packet_airtime_s(sf: int) -> float:
    result = calculate_airtime(
        sf=sf,
        bandwidth_hz=125_000,
        coding_rate_index=1,
        payload_bytes=APP_PAYLOAD_BYTES + LORAWAN_OVERHEAD_BYTES,
        app_payload_bytes=APP_PAYLOAD_BYTES,
        lorawan_overhead_bytes=LORAWAN_OVERHEAD_BYTES,
        de=False,
    )
    return result.packet_time_s


def pdr_from_load(offered_load_per_channel: float) -> float:
    return math.exp(-2 * offered_load_per_channel)


def max_nodes_for_pdr(airtime_s: float, threshold: float) -> int:
    nodes = -math.log(threshold) * MESSAGE_PERIOD_S * CHANNEL_COUNT / (2 * airtime_s)
    return math.floor(nodes)


def build_rows() -> list[dict[str, float | int | str]]:
    rows: list[dict[str, float | int | str]] = []
    for scenario in SCENARIOS:
        sf = int(scenario["sf"])
        airtime_s = packet_airtime_s(sf)
        max_nodes_90 = max_nodes_for_pdr(airtime_s, PDR_THRESHOLD)
        for node_count in NODE_COUNTS:
            occupancy = node_count * airtime_s / (MESSAGE_PERIOD_S * CHANNEL_COUNT)
            pdr = pdr_from_load(occupancy)
            offered_traffic_bps = node_count * APP_PAYLOAD_BYTES * 8 / MESSAGE_PERIOD_S
            rows.append(
                {
                    "data_rate": scenario["dr"],
                    "spreading_factor": f"SF{sf}",
                    "node_count": node_count,
                    "packet_airtime_ms": airtime_s * 1000,
                    "occupancy_per_channel_percent": occupancy * 100,
                    "pdr_percent": pdr * 100,
                    "offered_traffic_bps": offered_traffic_bps,
                    "goodput_bps": offered_traffic_bps * pdr,
                    "max_nodes_for_pdr_90": max_nodes_90,
                }
            )
    return rows


def write_csv(rows: list[dict[str, float | int | str]]) -> None:
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
    with (OUTPUT_DIR / "e05_sf_capacity_summary.csv").open("w", newline="", encoding="utf-8") as file:
        writer = csv.DictWriter(file, fieldnames=list(rows[0].keys()))
        writer.writeheader()
        writer.writerows(rows)


def plot_metric(rows: list[dict[str, float | int | str]], metric: str, ylabel: str, filename: str) -> None:
    plt.figure(figsize=(8, 4.5))
    for scenario in SCENARIOS:
        label = f"{scenario['dr']} / SF{scenario['sf']}"
        filtered = [row for row in rows if row["data_rate"] == scenario["dr"]]
        plt.plot(
            [row["node_count"] for row in filtered],
            [row[metric] for row in filtered],
            marker="o",
            label=label,
        )

    plt.xlabel("Number of virtual end devices")
    plt.ylabel(ylabel)
    plt.grid(True, alpha=0.3)
    plt.legend(title="Setting")
    plt.tight_layout()
    plt.savefig(OUTPUT_DIR / filename, dpi=180)
    plt.close()


def plot_max_nodes(rows: list[dict[str, float | int | str]]) -> None:
    summary = []
    for scenario in SCENARIOS:
        row = next(row for row in rows if row["data_rate"] == scenario["dr"] and row["node_count"] == 1)
        summary.append((f"{scenario['dr']}\nSF{scenario['sf']}", row["max_nodes_for_pdr_90"]))

    plt.figure(figsize=(7, 4.2))
    plt.bar([item[0] for item in summary], [item[1] for item in summary], color="#4f81bd")
    plt.ylabel("Estimated devices for PDR >= 90%")
    plt.grid(True, axis="y", alpha=0.3)
    plt.tight_layout()
    plt.savefig(OUTPUT_DIR / "e05_max_nodes_pdr90_by_sf.png", dpi=180)
    plt.close()


def main() -> int:
    rows = build_rows()
    write_csv(rows)
    plot_metric(rows, "pdr_percent", "Packet delivery ratio, %", "e05_pdr_by_sf.png")
    plot_metric(rows, "goodput_bps", "Goodput, bit/s", "e05_goodput_by_sf.png")
    plot_metric(rows, "occupancy_per_channel_percent", "Occupancy per channel, %", "e05_occupancy_by_sf.png")
    plot_max_nodes(rows)

    print(f"Output: {OUTPUT_DIR}")
    for row in rows:
        if row["node_count"] in (100, 500):
            print(
                f"{row['data_rate']} {row['spreading_factor']} "
                f"N={row['node_count']:>3} "
                f"airtime={row['packet_airtime_ms']:>8.3f} ms "
                f"PDR={row['pdr_percent']:>6.2f}% "
                f"goodput={row['goodput_bps']:>8.2f} bit/s "
                f"occ/ch={row['occupancy_per_channel_percent']:>6.2f}%"
            )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
