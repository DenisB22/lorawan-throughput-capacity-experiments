# Experiment 02 — LoRa Airtime and Channel Occupancy

## Date
2026-06-01

## Objective
Correlate a real LoRa packet transmission with SDR waterfall observation, receiver-side packet statistics, and device-level airtime information.

## Hardware
- ADALM Pluto SDR
- Shelly device equipped with a LoRa Addon module
- LoRa receiver node based on Arduino/LoRa32

## Software
- SDR++
- Serial Monitor
- Shelly device interface

## SDR Parameters
- Frequency: 868 MHz
- Sample rate: 4 MS/s
- Gain: 30 dB
- Radio mode: RAW

## Captured Data

### Receiver Log
- Timestamp: 20:31:31.104
- RSSI: -47 dBm
- SNR: 8 dB
- Packet length: 8 bytes
- Arduino uptime: 00:00:19

### Device Statistics
- Sent: 1.34 KB
- Received: 0 Bytes
- Air time: 0.31%

### SDR Observation
A LoRa burst was observed in the SDR++ waterfall at approximately 868 MHz. The observed RF activity corresponds to the packet received by the LoRa receiver.

## Observations
- The packet was successfully received and decoded by the LoRa receiver.
- The SDR waterfall showed a short burst at the time of packet transmission.
- The device interface reported non-zero airtime, indicating radio channel usage.
- The receiver reported RSSI and SNR values, allowing basic link quality estimation.

## Initial Conclusion
This experiment confirms the relationship between LoRa packet transmission, receiver-side packet statistics, SDR-based RF observation, and device-level airtime reporting. The measured airtime provides an initial indication of channel occupancy, which is directly related to communication channel capacity in LoRa/LoRaWAN systems.
