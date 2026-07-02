"""E11 downlink-capacity estimate for Class A LoRaWAN traffic.

The model extends the fixed DR5 / SF7 uplink scenario with different
downlink ratios. It estimates how much additional gateway airtime is created
when a fraction of the uplink messages triggers a Class A downlink.
"""

from __future__ import annotations

import csv
import math
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

from lorawan_airtime import calculate_airtime


OUTPUT_DIR = Path("05-results/2026-06-28-e11-downlink-class-a/simulation-downlink-capacity")
NODE_COUNTS = [1, 10, 50, 100, 250, 500]
DOWNLINK_RATIOS = [0.0, 0.05, 0.10, 0.25]
CHANNEL_COUNT = 3
MESSAGE_PERIOD_S = 60.0
OBSERVATION_TIME_S = 3600.0
UPLINK_APP_PAYLOAD_BYTES = 12
DOWNLINK_APP_PAYLOAD_BYTES = 5
LORAWAN_OVERHEAD_BYTES = 13
SF = 7
BANDWIDTH_HZ = 125_000
CODING_RATE_INDEX = 1


def packet_airtime_s(app_payload_bytes: int) -> float:
    result = calculate_airtime(
        sf=SF,
        bandwidth_hz=BANDWIDTH_HZ,
        coding_rate_index=CODING_RATE_INDEX,
        app_payload_bytes=app_payload_bytes,
        lorawan_overhead_bytes=LORAWAN_OVERHEAD_BYTES,
        payload_bytes=app_payload_bytes + LORAWAN_OVERHEAD_BYTES,
    )
    return result.packet_time_s


def simulate_row(node_count: int, downlink_ratio: float) -> dict[str, float | int]:
    uplink_airtime_s = packet_airtime_s(UPLINK_APP_PAYLOAD_BYTES)
    downlink_airtime_s = packet_airtime_s(DOWNLINK_APP_PAYLOAD_BYTES)

    uplink_packets = node_count * OBSERVATION_TIME_S / MESSAGE_PERIOD_S
    downlink_packets = uplink_packets * downlink_ratio

    uplink_airtime_per_hour_s = uplink_packets * uplink_airtime_s
    downlink_airtime_per_hour_s = downlink_packets * downlink_airtime_s

    uplink_load_per_channel = uplink_airtime_per_hour_s / (OBSERVATION_TIME_S * CHANNEL_COUNT)
    downlink_gateway_tx_fraction = downlink_airtime_per_hour_s / OBSERVATION_TIME_S

    pdr_uplink_only = math.exp(-2 * uplink_load_per_channel)
    pdr_with_downlink_blocking = pdr_uplink_only * max(0.0, 1.0 - downlink_gateway_tx_fraction)

    offered_traffic_bps = uplink_packets * UPLINK_APP_PAYLOAD_BYTES * 8 / OBSERVATION_TIME_S
    goodput_bps = offered_traffic_bps * pdr_with_downlink_blocking

    return {
        "node_count": node_count,
        "downlink_ratio_percent": downlink_ratio * 100,
        "uplink_airtime_ms": uplink_airtime_s * 1000,
        "downlink_airtime_ms": downlink_airtime_s * 1000,
        "uplink_packets_per_hour": uplink_packets,
        "downlink_packets_per_hour": downlink_packets,
        "uplink_load_per_channel_percent": uplink_load_per_channel * 100,
        "gateway_downlink_tx_percent": downlink_gateway_tx_fraction * 100,
        "pdr_uplink_only_percent": pdr_uplink_only * 100,
        "pdr_with_downlink_percent": pdr_with_downlink_blocking * 100,
        "offered_traffic_bps": offered_traffic_bps,
        "estimated_goodput_bps": goodput_bps,
    }


def write_csv(rows: list[dict[str, float | int]]) -> None:
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)
    fieldnames = list(rows[0].keys())
    with (OUTPUT_DIR / "e11_downlink_capacity_summary.csv").open("w", newline="", encoding="utf-8") as file:
        writer = csv.DictWriter(file, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)


def plot_metric(rows: list[dict[str, float | int]], metric: str, ylabel: str, filename: str) -> None:
    plt.figure(figsize=(8, 4.5))
    for ratio in DOWNLINK_RATIOS:
        ratio_percent = ratio * 100
        ratio_rows = [row for row in rows if row["downlink_ratio_percent"] == ratio_percent]
        x_values = [row["node_count"] for row in ratio_rows]
        y_values = [row[metric] for row in ratio_rows]
        plt.plot(x_values, y_values, marker="o", label=f"{ratio_percent:.0f}% downlink")

    plt.xlabel("Number of virtual end devices")
    plt.ylabel(ylabel)
    plt.grid(True, alpha=0.3)
    plt.legend(title="Downlink ratio")
    plt.tight_layout()
    plt.savefig(OUTPUT_DIR / filename, dpi=180)
    plt.close()


def main() -> int:
    rows = [
        simulate_row(node_count, downlink_ratio)
        for downlink_ratio in DOWNLINK_RATIOS
        for node_count in NODE_COUNTS
    ]
    write_csv(rows)

    plot_metric(rows, "pdr_with_downlink_percent", "Estimated uplink PDR, %", "e12_pdr_with_downlink_ratio.png")
    plot_metric(rows, "estimated_goodput_bps", "Estimated uplink goodput, bit/s", "e12_goodput_with_downlink_ratio.png")
    plot_metric(
        rows,
        "gateway_downlink_tx_percent",
        "Gateway downlink transmit time, %",
        "e12_gateway_downlink_airtime.png",
    )

    print(f"Output: {OUTPUT_DIR}")
    print(f"Uplink airtime: {packet_airtime_s(UPLINK_APP_PAYLOAD_BYTES) * 1000:.3f} ms")
    print(f"Downlink airtime: {packet_airtime_s(DOWNLINK_APP_PAYLOAD_BYTES) * 1000:.3f} ms")
    for row in rows:
        if row["node_count"] in (100, 500) and row["downlink_ratio_percent"] in (0.0, 10.0, 25.0):
            print(
                f"N={row['node_count']:>3} "
                f"DL={row['downlink_ratio_percent']:>4.0f}% "
                f"PDR={row['pdr_with_downlink_percent']:>6.2f}% "
                f"goodput={row['estimated_goodput_bps']:>8.2f} bit/s "
                f"gw_dl={row['gateway_downlink_tx_percent']:>5.2f}%"
            )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())


