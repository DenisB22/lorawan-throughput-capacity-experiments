# LoRaWAN Throughput and Capacity Experiments

This repository contains the reproducible technical artifacts used for a thesis investigation of LoRaWAN packet airtime, useful throughput, channel occupancy, payload-size impact, spreading-factor impact, downlink capacity, and practical gateway/server setup.

## Structure

- `simulation/` - LoRa airtime, throughput, payload-size and capacity calculation scripts.
- `firmware/` - Heltec LoRa 32 V3 / Arduino firmware used in the experiments. Credentials are masked and must be filled locally.
- `network-server/` - ChirpStack Docker setup and supporting configuration.
- `sdr-experiments/` - SDR / sender helper scripts used during practical measurements.
- `experiment-notes/` - Short experiment descriptions and setup notes.

## Experiment numbering

The experiment identifiers follow the final thesis document numbering:

| ID | Experiment |
| --- | --- |
| E01 | LoRaWAN join and bidirectional communication check |
| E02 | LoRa burst observation around 868 MHz |
| E03 | Airtime and channel occupancy |
| E04 | Antenna impact on reception quality |
| E05 | Spreading factor impact |
| E06 | Payload size impact |
| E07 | Theoretical vs measured airtime comparison |
| E08 | Two real LoRaWAN end nodes working simultaneously |
| E09 | Parallel SDR observation with two SDR receivers |
| E10 | Distance and physical-condition impact |
| E11 | Downlink message check in Class A mode |

E01-E03 are represented mainly by experiment notes and SDR/helper scripts. E04-E11 include firmware variants where dedicated node sketches were used.

## Security note

Real LoRaWAN identifiers, AppKeys, session keys, API tokens and local infrastructure credentials must not be committed. The staged firmware files contain placeholder keys only.

## Suggested repository name

`lorawan-throughput-capacity-experiments`
