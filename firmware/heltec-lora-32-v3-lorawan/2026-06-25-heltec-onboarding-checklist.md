# Heltec LoRaWAN onboarding checklist - 2026-06-25

Goal: register two Heltec LoRa 32 V3 boards as LoRaWAN end nodes, upload the thesis test firmware, verify OTAA join and collect the first uplink evidence.

## 1. Before connecting the boards

- [ ] Attach the LoRa antenna before powering each board.
- [ ] Keep MikroTik KNOT LR8 powered and online.
- [ ] Keep ChirpStack Docker running.
- [ ] Keep WireGuard disabled unless routing is confirmed.
- [ ] Confirm PC LAN/Wi-Fi IP used by MikroTik server entry is still reachable.
- [ ] Open ChirpStack UI: `http://localhost:8080`.
- [ ] Open Arduino IDE.
- [ ] Open the thesis sketch:
  `firmware/heltec-lora-32-v3-lorawan/heltec_lorawan_thesis_node/heltec_lorawan_thesis_node.ino`

## 2. ChirpStack device registration

For each Heltec board:

- [ ] Open `Applications -> Masters Thesis LoRaWAN -> Devices`.
- [ ] Click `Add device`.
- [ ] Name the device:
  - Board 1: `heltec-node-01`
  - Board 2: `heltec-node-02`
- [ ] Select device profile: `Heltec LoRa 32 V3 EU868`.
- [ ] Use OTAA activation.
- [ ] Record the device identifiers in a private local note, not in thesis text:
  - DevEUI
  - JoinEUI / AppEUI
  - AppKey
- [ ] Confirm the device appears in the application device list.

## 3. Arduino IDE board and upload settings

Use these settings as the first attempt:

- [ ] Board: Heltec WiFi LoRa 32 V3 or the closest available Heltec LoRa 32 V3 entry.
- [ ] Region in LoRaWAN tools/menu: EU868, if the menu is shown.
- [ ] USB port: selected COM port for the connected board.
- [ ] Serial monitor baud: `115200`.
- [ ] Upload speed: default is acceptable for the first upload.

If the exact V3 board is not visible:

- [ ] Check that ESP32 core and Heltec ESP32 Dev-Boards library are installed.
- [ ] Add Heltec board-manager URL if needed:
  `https://resource.heltec.cn/download/package_heltec_esp32_index.json`

## 4. Firmware values for board 1

- [ ] Fill `devEui[]`, `appEui[]`, `appKey[]` from ChirpStack.
- [ ] Set `NODE_ID = 1`.
- [ ] Set `SCENARIO_ID = 1`.
- [ ] Keep `appTxDutyCycle = 60000` for the first test.
- [ ] Keep `isTxConfirmed = false` for the first test.
- [ ] Upload firmware.
- [ ] Open Serial Monitor.
- [ ] Confirm OTAA join attempt.
- [ ] Confirm join accept or successful send.

## 5. Firmware values for board 2

- [ ] Fill board 2 `devEui[]`, `appEui[]`, `appKey[]`.
- [ ] Set `NODE_ID = 2`.
- [ ] Set `SCENARIO_ID = 1`.
- [ ] Keep `appTxDutyCycle = 60000` for the first test.
- [ ] Keep `isTxConfirmed = false` for the first test.
- [ ] Upload firmware.
- [ ] Open Serial Monitor.
- [ ] Confirm OTAA join attempt.
- [ ] Confirm join accept or successful send.

## 6. First uplink evidence

For each board:

- [ ] Confirm ChirpStack shows the device as seen.
- [ ] Open the device events or live event view.
- [ ] Confirm uplink event is received.
- [ ] Confirm decoded payload contains:
  - `node_id`
  - `packet_counter`
  - `scenario_id`
  - `payload_size`
- [ ] Save screenshot:
  - `20260625_E02_001_heltec_node_01_first_uplink.png`
  - `20260625_E02_002_heltec_node_02_first_uplink.png`

## 7. SDR confirmation

- [ ] Open SDR++.
- [ ] Select PlutoSDR.
- [ ] Frequency: `868.100 MHz` initially.
- [ ] Sample rate: `4.0 MHz`.
- [ ] Gain: around `30 dB`.
- [ ] Start waterfall before a scheduled uplink.
- [ ] Capture visible LoRaWAN burst if present.
- [ ] Save screenshot:
  `20260625_E02_003_sdrpp_lorawan_burst.png`

## 8. First CSV rows

Create or copy CSV logs from templates in:

`05-results/2026-06-24-setup/csv`

Minimum rows to add:

- [ ] Experiment run metadata.
- [ ] Gateway uplink event for node 1.
- [ ] Gateway uplink event for node 2.
- [ ] SDR observation entry if a burst screenshot is captured.

## 9. If OTAA join fails

Check in this order:

- [ ] Antenna is attached.
- [ ] Correct ChirpStack device keys copied to firmware.
- [ ] `appEui[]` / JoinEUI byte order matches ChirpStack format.
- [ ] Device profile region is EU868.
- [ ] MikroTik gateway is Online in ChirpStack.
- [ ] MikroTik channel plan is EU868.
- [ ] Payload codec does not affect join; ignore codec while debugging join.
- [ ] Serial Monitor errors, including possible Heltec license message.

## 10. End condition

The onboarding is complete when:

- [ ] Both devices join through OTAA.
- [ ] Both devices send at least one uplink.
- [ ] ChirpStack decodes the payload for both devices.
- [ ] At least one SDR++ screenshot confirms RF activity during an uplink.
- [ ] Setup notes are updated with the final working configuration.


