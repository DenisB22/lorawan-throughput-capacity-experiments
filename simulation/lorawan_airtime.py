"""LoRa airtime calculator used by the thesis experiments.

The payload symbol expression follows the standard Semtech LoRa modem
time-on-air formula. Coding rate is passed as 1..4, corresponding to
4/5..4/8.
"""

from __future__ import annotations

import argparse
import json
import math
from dataclasses import asdict, dataclass


@dataclass(frozen=True)
class AirtimeResult:
    sf: int
    bandwidth_hz: int
    coding_rate_index: int
    app_payload_bytes: int | None
    lorawan_overhead_bytes: int | None
    payload_bytes: int
    preamble_symbols: int
    crc_enabled: bool
    explicit_header: bool
    low_data_rate_optimization: bool
    symbol_time_s: float
    preamble_time_s: float
    payload_symbols: int
    payload_time_s: float
    packet_time_s: float


def low_data_rate_optimization(sf: int, bandwidth_hz: int) -> bool:
    return sf >= 11 and bandwidth_hz == 125_000


def calculate_airtime(
    *,
    sf: int,
    bandwidth_hz: int,
    coding_rate_index: int,
    payload_bytes: int,
    app_payload_bytes: int | None = None,
    lorawan_overhead_bytes: int | None = None,
    preamble_symbols: int = 8,
    crc_enabled: bool = True,
    explicit_header: bool = True,
    de: bool | None = None,
) -> AirtimeResult:
    if not 6 <= sf <= 12:
        raise ValueError("SF must be between 6 and 12")
    if bandwidth_hz <= 0:
        raise ValueError("Bandwidth must be positive")
    if coding_rate_index not in (1, 2, 3, 4):
        raise ValueError("Coding rate index must be 1..4 for 4/5..4/8")
    if payload_bytes < 0:
        raise ValueError("Payload size must be non-negative")

    de_enabled = low_data_rate_optimization(sf, bandwidth_hz) if de is None else de
    ih = 0 if explicit_header else 1
    crc = 1 if crc_enabled else 0
    de_i = 1 if de_enabled else 0

    symbol_time_s = (2**sf) / bandwidth_hz
    preamble_time_s = (preamble_symbols + 4.25) * symbol_time_s

    numerator = 8 * payload_bytes - 4 * sf + 28 + 16 * crc - 20 * ih
    denominator = 4 * (sf - 2 * de_i)
    payload_symbols = 8 + max(math.ceil(numerator / denominator) * (coding_rate_index + 4), 0)
    payload_time_s = payload_symbols * symbol_time_s
    packet_time_s = preamble_time_s + payload_time_s

    return AirtimeResult(
        sf=sf,
        bandwidth_hz=bandwidth_hz,
        coding_rate_index=coding_rate_index,
        app_payload_bytes=app_payload_bytes,
        lorawan_overhead_bytes=lorawan_overhead_bytes,
        payload_bytes=payload_bytes,
        preamble_symbols=preamble_symbols,
        crc_enabled=crc_enabled,
        explicit_header=explicit_header,
        low_data_rate_optimization=de_enabled,
        symbol_time_s=symbol_time_s,
        preamble_time_s=preamble_time_s,
        payload_symbols=payload_symbols,
        payload_time_s=payload_time_s,
        packet_time_s=packet_time_s,
    )


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Calculate LoRa packet airtime.")
    parser.add_argument("--sf", type=int, required=True, help="Spreading factor, usually 7..12.")
    parser.add_argument("--bw", type=int, default=125_000, help="Bandwidth in Hz.")
    parser.add_argument("--cr", type=int, default=1, help="Coding rate index: 1=4/5, 2=4/6, 3=4/7, 4=4/8.")
    payload_group = parser.add_mutually_exclusive_group(required=True)
    payload_group.add_argument("--phy-payload", type=int, help="LoRa PHY payload size in bytes.")
    payload_group.add_argument("--app-payload", type=int, help="Application payload size in bytes.")
    parser.add_argument(
        "--lorawan-overhead",
        type=int,
        default=13,
        help="Bytes added to application payload when --app-payload is used.",
    )
    parser.add_argument("--preamble", type=int, default=8, help="Preamble length in symbols.")
    parser.add_argument("--no-crc", action="store_true", help="Disable CRC in the calculation.")
    parser.add_argument("--implicit-header", action="store_true", help="Use implicit header mode.")
    parser.add_argument("--de", choices=["auto", "on", "off"], default="auto", help="Low data rate optimization.")
    parser.add_argument("--json", action="store_true", help="Print JSON output.")
    return parser.parse_args()


def main() -> int:
    args = parse_args()
    de = None
    if args.de == "on":
        de = True
    elif args.de == "off":
        de = False

    app_payload_bytes = args.app_payload
    lorawan_overhead_bytes = None
    payload_bytes = args.phy_payload
    if app_payload_bytes is not None:
        lorawan_overhead_bytes = args.lorawan_overhead
        payload_bytes = app_payload_bytes + lorawan_overhead_bytes

    result = calculate_airtime(
        sf=args.sf,
        bandwidth_hz=args.bw,
        coding_rate_index=args.cr,
        payload_bytes=payload_bytes,
        app_payload_bytes=app_payload_bytes,
        lorawan_overhead_bytes=lorawan_overhead_bytes,
        preamble_symbols=args.preamble,
        crc_enabled=not args.no_crc,
        explicit_header=not args.implicit_header,
        de=de,
    )

    data = asdict(result)
    if args.json:
        print(json.dumps(data, indent=2))
        return 0

    print(f"SF: {result.sf}")
    print(f"Bandwidth: {result.bandwidth_hz} Hz")
    print(f"Coding rate: 4/{result.coding_rate_index + 4}")
    if result.app_payload_bytes is not None:
        print(f"Application payload: {result.app_payload_bytes} bytes")
        print(f"LoRaWAN overhead used: {result.lorawan_overhead_bytes} bytes")
    print(f"PHY payload used for airtime: {result.payload_bytes} bytes")
    print(f"Symbol time: {result.symbol_time_s * 1000:.3f} ms")
    print(f"Preamble time: {result.preamble_time_s * 1000:.3f} ms")
    print(f"Payload symbols: {result.payload_symbols}")
    print(f"Payload time: {result.payload_time_s * 1000:.3f} ms")
    print(f"Packet airtime: {result.packet_time_s * 1000:.3f} ms")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
