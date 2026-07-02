# E06 - Payload size experiment

This folder contains separate firmware variants for the E06 experiment. The radio settings are kept fixed and only the application payload size is changed. The shared implementation is in `e06_payload_common.h`; each `.ino` file only sets the payload size and label before including the common code.

Common settings:

- Board: Heltec WiFi LoRa 32 V3
- Region: EU868
- Activation: OTAA
- Device class: Class A
- ADR: disabled
- Data rate: DR5 / SF7
- Bandwidth: 125 kHz
- Coding rate: 4/5
- Uplink interval: 60 s

Firmware variants:

| Variant | Payload size | Sketch |
| --- | ---: | --- |
| E06-08B | 8 bytes | `heltec_lorawan_e06_payload_08b/heltec_lorawan_e06_payload_08b.ino` |
| E06-12B | 12 bytes | `heltec_lorawan_e06_payload_12b/heltec_lorawan_e06_payload_12b.ino` |
| E06-24B | 24 bytes | `heltec_lorawan_e06_payload_24b/heltec_lorawan_e06_payload_24b.ino` |
| E06-48B | 48 bytes | `heltec_lorawan_e06_payload_48b/heltec_lorawan_e06_payload_48b.ino` |

Suggested run procedure:

1. Open the selected `.ino` file in Arduino IDE.
2. Verify and upload the sketch to the Heltec device.
3. Press RST after upload.
4. Clear the Serial Monitor and MikroTik WinBox LoRa Traffic view.
5. Run the test for 10 minutes.
6. Save the Heltec serial log, WinBox screenshot/log, and ChirpStack event export.

Suggested result file names:

- `heltec-payload-08b-log.txt`
- `winbox-payload-08b-log.png`
- `chirpstack-payload-08b-log.json`

Repeat the same naming pattern for `12b`, `24b`, and `48b`.

