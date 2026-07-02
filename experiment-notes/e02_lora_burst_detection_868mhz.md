# Experiment 01 — LoRa Burst Detection at 868 MHz

## Date
2026-06-01

## Objective
Observe and identify real LoRa packet transmissions in the 868 MHz ISM band using ADALM Pluto SDR.

## Hardware
- ADALM Pluto SDR
- Shelly device equipped with a LoRa Addon module
- LoRa receiver node

## Software
- SDR++
- Serial monitor

## SDR Parameters
- Frequency: 868 MHz
- Sample rate: 4 MS/s
- Gain: 30 dB
- Radio mode: RAW

## Transmitting Device
A Shelly device equipped with a LoRa Addon module was used as the transmitting node.

The device periodically transmitted telemetry packets containing:
- device identifier;
- timestamp information;
- power measurement data.

The transmitted LoRa packets were successfully received by the LoRa receiver and simultaneously observed in the SDR waterfall spectrum at 868 MHz.

## Observations
- Short LoRa bursts were observed in the waterfall spectrum.
- Packet reception timestamps matched the SDR waterfall activity.
- The received packet contained telemetry information.
- The LoRa signal was clearly distinguishable from the surrounding noise floor.
- A successful correlation between the SDR capture and the received packet log was achieved.

## Measured Values
- RSSI: -52 dBm
- SNR: 6 dB
- Packet Length: 6 bytes

## Initial Conclusion
The experiment successfully demonstrated real-time observation of LoRa packet transmissions in the 868 MHz ISM band using ADALM Pluto SDR. The SDR waterfall visualization corresponded with successfully decoded LoRa packets, confirming correct transmission and reception behavior.
