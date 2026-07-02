# Firmware changelog

This file records the firmware variants used in the LoRaWAN experiments.

## 2026-06-26 - Baseline Heltec LoRaWAN uplink

Experiment context:

- Used for: E01 onboarding, E02 SDR observation, E03 baseline airtime and channel-load calculations.
- Board: Heltec LoRa 32 V3.
- Region: EU868.
- Activation: OTAA.
- Device class: Class A.
- Uplink type: unconfirmed uplink.
- Approximate interval: 60 s.
- Observed data rate: DR5, corresponding to SF7/BW125 in EU868.
- Payload: 12 bytes.
- FPort: 2.

Current working sketch:

```text
firmware/heltec-lora-32-v3-lorawan/heltec_lorawan_thesis_node/heltec_lorawan_thesis_node.ino
```

Observed with:

```text
05-results/2026-06-26-sdr-lorawan-uplink
05-results/2026-06-26-heltec-onboarding
```

Notes:

- The firmware successfully joins ChirpStack through the MikroTik KNOT LR8 gateway.
- MikroTik Traffic shows `Join-request`, `Join-accept`, `Unconfirmed Data Up` and downlink activity.
- ChirpStack receives regular uplink events with increasing frame counter.
- SDR++ with PlutoSDR shows visible LoRa bursts in the 868 MHz band.

## Planned firmware variants

### E04 - Antenna test

Expected firmware changes: none.

The same baseline uplink firmware should be used. Only the antenna or physical position changes.

Recommended saved copy after the experiment:

```text
firmware/heltec-lora-32-v3-lorawan/heltec_lorawan_thesis_node_e04_antenna_dr5_12b_60s/
```

### E05 - Spreading factor test

Expected firmware changes:

- make data-rate / spreading-factor selection explicit;
- record the selected scenario id in the payload.

Recommended sketch folder:

```text
firmware/heltec-lora-32-v3-lorawan/heltec_lorawan_thesis_node_e05_spreading_factor/
```

### E06 - Payload size test

Expected firmware changes:

- make payload size configurable;
- test at least 12, 24 and 48 byte payloads;
- keep the same node id and counter fields at the start of the payload.

Recommended sketch folder:

```text
firmware/heltec-lora-32-v3-lorawan/heltec_lorawan_thesis_node_e06_payload_size/
```


