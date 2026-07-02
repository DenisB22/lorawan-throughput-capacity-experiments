"""E06 payload-size capacity simulation.

The script reuses the thesis LoRa airtime and capacity model to compare
different application payload sizes at fixed DR5 / SF7, BW 125 kHz and a
60-second uplink period.
"""

from __future__ import annotations

import csv
import math
import random
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

from lorawan_airtime import calculate_airtime
from lorawan_capacity_simulation import DEFAULT_CHANNELS_HZ, simulate_scenario


OUTPUT_DIR = Path("05-results/2026-06-27-e06-payload-size/simulation")
PAYLOAD_SIZES = [8, 12, 24, 48]
NODE_COUNTS = [1, 10, 50, 100, 250, 500]
SEED = 616638
OBSERVATION_TIME_S = 3600.0
MESSAGE_PERIOD_S = 60.0
LORAWAN_OVERHEAD_BYTES = 13
FIXED_SF = 7
TRIAL_COUNT = 20
PDR_THRESHOLD = 0.90


def max_nodes_for_pdr(airtime_s: float, threshold: float) -> int:
    nodes = -math.log(threshold) * MESSAGE_PERIOD_S * len(DEFAULT_CHANNELS_HZ) / (2 * airtime_s)
    return math.floor(nodes)


def simulate_payload(payload_size: int, node_count: int) -> dict[str, float | int]:
    airtime = calculate_airtime(
        sf=FIXED_SF,
        bandwidth_hz=125_000,
        coding_rate_index=1,
        app_payload_bytes=payload_size,
        lorawan_overhead_bytes=LORAWAN_OVERHEAD_BYTES,
        payload_bytes=payload_size + LORAWAN_OVERHEAD_BYTES,
    )

    results = []
    for trial_index in range(TRIAL_COUNT):
        rng = random.Random(SEED + payload_size * 100_000 + node_count * 100 + trial_index)
        results.append(
            simulate_scenario(
                rng=rng,
                node_count=node_count,
                observation_time_s=OBSERVATION_TIME_S,
                message_period_s=MESSAGE_PERIOD_S,
                app_payload_bytes=payload_size,
                lorawan_overhead_bytes=LORAWAN_OVERHEAD_BYTES,
                channels_hz=DEFAULT_CHANNELS_HZ,
                fixed_sf=FIXED_SF,
                same_sf_only=False,
            )
        )

    def avg(attribute: str) -> float:
        return sum(getattr(result, attribute) for result in results) / len(results)

    return {
        "payload_bytes": payload_size,
        "node_count": node_count,
        "trial_count": TRIAL_COUNT,
        "packet_airtime_ms": airtime.packet_time_s * 1000,
        "max_nodes_for_pdr_90": max_nodes_for_pdr(airtime.packet_time_s, PDR_THRESHOLD),
        "packets_sent": avg("packets_sent"),
        "packets_received": avg("packets_received"),
        "collisions": avg("collisions"),
        "pdr_percent": avg("pdr") * 100,
        "offered_traffic_bps": avg("offered_traffic_bps"),
        "goodput_bps": avg("goodput_bps"),
        "occupancy_per_channel_percent": avg("occupancy_per_channel") * 100,
    }


def write_csv(rows: list[dict[str, float | int]]) -> None:
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
    fieldnames = [
        "payload_bytes",
        "node_count",
        "trial_count",
        "packet_airtime_ms",
        "max_nodes_for_pdr_90",
        "packets_sent",
        "packets_received",
        "collisions",
        "pdr_percent",
        "offered_traffic_bps",
        "goodput_bps",
        "occupancy_per_channel_percent",
    ]
    with (OUTPUT_DIR / "e06_payload_capacity_summary.csv").open("w", newline="", encoding="utf-8") as file:
        writer = csv.DictWriter(file, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)


def plot_metric(rows: list[dict[str, float | int]], metric: str, ylabel: str, filename: str) -> None:
    plt.figure(figsize=(8, 4.5))
    for payload_size in PAYLOAD_SIZES:
        payload_rows = [row for row in rows if row["payload_bytes"] == payload_size]
        x_values = [row["node_count"] for row in payload_rows]
        y_values = [row[metric] for row in payload_rows]
        plt.plot(x_values, y_values, marker="o", label=f"{payload_size} B")

    plt.xlabel("Number of virtual end devices")
    plt.ylabel(ylabel)
    plt.grid(True, alpha=0.3)
    plt.legend(title="Payload")
    plt.tight_layout()
    plt.savefig(OUTPUT_DIR / filename, dpi=180)
    plt.close()


def plot_max_nodes(rows: list[dict[str, float | int]]) -> None:
    summary = []
    for payload_size in PAYLOAD_SIZES:
        row = next(row for row in rows if row["payload_bytes"] == payload_size and row["node_count"] == 1)
        summary.append((f"{payload_size} B", row["max_nodes_for_pdr_90"]))

    plt.figure(figsize=(7, 4.2))
    plt.bar([item[0] for item in summary], [item[1] for item in summary], color="#4f81bd")
    plt.ylabel("Estimated devices for PDR >= 90%")
    plt.grid(True, axis="y", alpha=0.3)
    plt.tight_layout()
    plt.savefig(OUTPUT_DIR / "e06_max_nodes_pdr90_by_payload.png", dpi=180)
    plt.close()


def main() -> int:
    rows = [
        simulate_payload(payload_size, node_count)
        for payload_size in PAYLOAD_SIZES
        for node_count in NODE_COUNTS
    ]
    write_csv(rows)
    plot_metric(rows, "pdr_percent", "Packet delivery ratio, %", "e06_pdr_by_payload.png")
    plot_metric(rows, "goodput_bps", "Goodput, bit/s", "e06_goodput_by_payload.png")
    plot_metric(rows, "occupancy_per_channel_percent", "Occupancy per channel, %", "e06_occupancy_by_payload.png")
    plot_max_nodes(rows)

    print(f"Output: {OUTPUT_DIR}")
    for row in rows:
        if row["node_count"] in (1, 100, 500):
            print(
                f"payload={row['payload_bytes']:>2} B "
                f"N={row['node_count']:>3} "
                f"PDR={row['pdr_percent']:>6.2f}% "
                f"goodput={row['goodput_bps']:>8.2f} bit/s "
                f"occupancy/ch={row['occupancy_per_channel_percent']:>6.2f}%"
            )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
