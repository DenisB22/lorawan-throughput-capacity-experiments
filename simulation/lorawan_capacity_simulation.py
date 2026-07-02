"""Monte Carlo LoRaWAN channel-capacity simulation.

The simulation generates virtual end devices that transmit periodic uplink
messages with a random initial offset. It estimates packet delivery ratio,
goodput, channel occupancy and collision count for several network sizes.
"""

from __future__ import annotations

import argparse
import csv
import math
import random
from dataclasses import dataclass
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

from lorawan_airtime import calculate_airtime


DEFAULT_NODE_COUNTS = [1, 10, 50, 100, 250, 500]
DEFAULT_CHANNELS_HZ = [868_100_000, 868_300_000, 868_500_000]
DEFAULT_SF_WEIGHTS = {
    7: 0.45,
    8: 0.20,
    9: 0.15,
    10: 0.10,
    11: 0.06,
    12: 0.04,
}


@dataclass(frozen=True)
class Packet:
    node_id: int
    start_s: float
    end_s: float
    channel_hz: int
    sf: int
    payload_bytes: int


@dataclass(frozen=True)
class ScenarioResult:
    node_count: int
    packets_sent: int
    packets_received: int
    collisions: int
    pdr: float
    offered_traffic_bps: float
    goodput_bps: float
    total_airtime_s: float
    observation_time_s: float
    channel_count: int
    occupancy_per_channel: float


def weighted_sf(rng: random.Random) -> int:
    roll = rng.random()
    cumulative = 0.0
    for sf, weight in DEFAULT_SF_WEIGHTS.items():
        cumulative += weight
        if roll <= cumulative:
            return sf
    return 12


def generate_packets(
    *,
    rng: random.Random,
    node_count: int,
    observation_time_s: float,
    message_period_s: float,
    app_payload_bytes: int,
    lorawan_overhead_bytes: int,
    channels_hz: list[int],
    fixed_sf: int | None,
) -> list[Packet]:
    packets: list[Packet] = []

    for node_id in range(node_count):
        sf = fixed_sf if fixed_sf is not None else weighted_sf(rng)
        channel_hz = rng.choice(channels_hz)
        initial_offset_s = rng.uniform(0, message_period_s)
        phy_payload_bytes = app_payload_bytes + lorawan_overhead_bytes
        airtime_s = calculate_airtime(
            sf=sf,
            bandwidth_hz=125_000,
            coding_rate_index=1,
            payload_bytes=phy_payload_bytes,
            app_payload_bytes=app_payload_bytes,
            lorawan_overhead_bytes=lorawan_overhead_bytes,
        ).packet_time_s

        t = initial_offset_s
        while t < observation_time_s:
            packets.append(
                Packet(
                    node_id=node_id,
                    start_s=t,
                    end_s=t + airtime_s,
                    channel_hz=channel_hz,
                    sf=sf,
                    payload_bytes=app_payload_bytes,
                )
            )
            t += message_period_s

    return sorted(packets, key=lambda packet: packet.start_s)


def packets_overlap(left: Packet, right: Packet) -> bool:
    return left.start_s < right.end_s and right.start_s < left.end_s


def detect_collisions(packets: list[Packet], *, same_sf_only: bool) -> set[int]:
    collided_indexes: set[int] = set()

    for i, left in enumerate(packets):
        for j in range(i + 1, len(packets)):
            right = packets[j]

            if right.start_s >= left.end_s:
                break
            if left.channel_hz != right.channel_hz:
                continue
            if same_sf_only and left.sf != right.sf:
                continue
            if packets_overlap(left, right):
                collided_indexes.add(i)
                collided_indexes.add(j)

    return collided_indexes


def simulate_scenario(
    *,
    rng: random.Random,
    node_count: int,
    observation_time_s: float,
    message_period_s: float,
    app_payload_bytes: int,
    lorawan_overhead_bytes: int,
    channels_hz: list[int],
    fixed_sf: int | None,
    same_sf_only: bool,
) -> ScenarioResult:
    packets = generate_packets(
        rng=rng,
        node_count=node_count,
        observation_time_s=observation_time_s,
        message_period_s=message_period_s,
        app_payload_bytes=app_payload_bytes,
        lorawan_overhead_bytes=lorawan_overhead_bytes,
        channels_hz=channels_hz,
        fixed_sf=fixed_sf,
    )
    collided_indexes = detect_collisions(packets, same_sf_only=same_sf_only)

    packets_sent = len(packets)
    collisions = len(collided_indexes)
    packets_received = packets_sent - collisions
    pdr = packets_received / packets_sent if packets_sent else 0.0
    offered_traffic_bps = packets_sent * app_payload_bytes * 8 / observation_time_s
    goodput_bps = packets_received * app_payload_bytes * 8 / observation_time_s
    total_airtime_s = sum(packet.end_s - packet.start_s for packet in packets)
    occupancy_per_channel = total_airtime_s / (observation_time_s * len(channels_hz))

    return ScenarioResult(
        node_count=node_count,
        packets_sent=packets_sent,
        packets_received=packets_received,
        collisions=collisions,
        pdr=pdr,
        offered_traffic_bps=offered_traffic_bps,
        goodput_bps=goodput_bps,
        total_airtime_s=total_airtime_s,
        observation_time_s=observation_time_s,
        channel_count=len(channels_hz),
        occupancy_per_channel=occupancy_per_channel,
    )


def write_summary(path: Path, results: list[ScenarioResult]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="", encoding="utf-8") as file:
        writer = csv.DictWriter(
            file,
            fieldnames=[
                "node_count",
                "packets_sent",
                "packets_received",
                "collisions",
                "pdr",
                "offered_traffic_bps",
                "goodput_bps",
                "total_airtime_s",
                "observation_time_s",
                "channel_count",
                "occupancy_per_channel",
            ],
        )
        writer.writeheader()
        for result in results:
            writer.writerow(result.__dict__)


def plot_results(output_dir: Path, results: list[ScenarioResult]) -> None:
    output_dir.mkdir(parents=True, exist_ok=True)
    node_counts = [result.node_count for result in results]

    plots = [
        ("pdr_vs_nodes.png", "Packet Delivery Ratio", [result.pdr * 100 for result in results], "PDR, %"),
        ("goodput_vs_nodes.png", "Goodput", [result.goodput_bps for result in results], "Goodput, bit/s"),
        (
            "occupancy_vs_nodes.png",
            "Average Channel Occupancy",
            [result.occupancy_per_channel * 100 for result in results],
            "Occupancy per channel, %",
        ),
        ("collisions_vs_nodes.png", "Collided Packets", [result.collisions for result in results], "Packets"),
    ]

    for filename, title, values, ylabel in plots:
        plt.figure(figsize=(8, 4.5))
        plt.plot(node_counts, values, marker="o")
        plt.title(title)
        plt.xlabel("Number of virtual end devices")
        plt.ylabel(ylabel)
        plt.grid(True, alpha=0.3)
        plt.tight_layout()
        plt.savefig(output_dir / filename, dpi=160)
        plt.close()


def parse_node_counts(raw: str) -> list[int]:
    return [int(item.strip()) for item in raw.split(",") if item.strip()]


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Simulate LoRaWAN virtual end-device capacity.")
    parser.add_argument("--seed", type=int, default=616638)
    parser.add_argument("--nodes", default=",".join(str(value) for value in DEFAULT_NODE_COUNTS))
    parser.add_argument("--duration", type=float, default=3600.0, help="Observation time in seconds.")
    parser.add_argument("--period", type=float, default=60.0, help="Message period per device in seconds.")
    parser.add_argument("--app-payload", type=int, default=12)
    parser.add_argument("--lorawan-overhead", type=int, default=13)
    parser.add_argument("--fixed-sf", type=int, default=None, help="Use a fixed SF instead of a distribution.")
    parser.add_argument(
        "--same-sf-only",
        action="store_true",
        help="Only packets with the same channel and SF collide. Otherwise all same-channel overlaps collide.",
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=Path("05-results/2026-06-24-setup/python/simulation"),
    )
    return parser.parse_args()


def main() -> int:
    args = parse_args()
    rng = random.Random(args.seed)
    node_counts = parse_node_counts(args.nodes)

    results = [
        simulate_scenario(
            rng=rng,
            node_count=node_count,
            observation_time_s=args.duration,
            message_period_s=args.period,
            app_payload_bytes=args.app_payload,
            lorawan_overhead_bytes=args.lorawan_overhead,
            channels_hz=DEFAULT_CHANNELS_HZ,
            fixed_sf=args.fixed_sf,
            same_sf_only=args.same_sf_only,
        )
        for node_count in node_counts
    ]

    args.output_dir.mkdir(parents=True, exist_ok=True)
    write_summary(args.output_dir / "simulation_summary.csv", results)
    plot_results(args.output_dir, results)

    print(f"Seed: {args.seed}")
    print(f"Output: {args.output_dir}")
    for result in results:
        print(
            f"N={result.node_count:>3} "
            f"sent={result.packets_sent:>6} "
            f"PDR={result.pdr * 100:>6.2f}% "
            f"goodput={result.goodput_bps:>8.2f} bit/s "
            f"occupancy/ch={result.occupancy_per_channel * 100:>6.2f}%"
        )

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
