# E07 airtime validation firmware

Firmware variants for experiment E07, which compares theoretical LoRaWAN airtime with SDR++ waterfall observations.

Use the following sketches:

| Sketch | Data rate | Spreading factor | Payload |
|---|---:|---:|---:|
| `heltec_lorawan_e07_dr5_sf7_12b` | DR5 | SF7 | 12 B |
| `heltec_lorawan_e07_dr2_sf10_12b` | DR2 | SF10 | 12 B |
| `heltec_lorawan_e07_dr5_sf7_48b` | DR5 | SF7 | 48 B |

Arduino IDE settings:

- Board: Heltec WiFi LoRa 32(V3)
- Port: the detected COM port
- LoRaWan Region: REGION_EU868
- LoRaWan DevEUI: CUSTOM
- Serial Monitor: 115200 baud

Before each run:

1. Upload the sketch.
2. Reset the Heltec board.
3. Clear WinBox Traffic and Serial Monitor.
4. Capture one visible uplink in SDR++ and one matching WinBox record.

Each sketch folder contains its own copy of `e07_airtime_common.h`, so the sketch can be opened directly in Arduino IDE.

