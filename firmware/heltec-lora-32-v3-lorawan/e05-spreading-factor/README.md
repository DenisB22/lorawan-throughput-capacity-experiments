# E05 spreading factor firmware variants

These sketches are used for the E05 experiment, where the payload size,
transmission period, gateway and physical position are kept unchanged while
the LoRaWAN data rate is changed.

For EU868 and BW 125 kHz:

| Sketch | LoRaWAN DR | LoRa SF |
|---|---:|---:|
| `heltec_lorawan_e05_dr5_sf7` | DR5 | SF7 |
| `heltec_lorawan_e05_dr4_sf8` | DR4 | SF8 |
| `heltec_lorawan_e05_dr3_sf9` | DR3 | SF9 |
| `heltec_lorawan_e05_dr2_sf10` | DR2 | SF10 |

ADR is disabled in these sketches so that `LoRaWAN.setDefaultDR(...)`
controls the uplink data rate. Keep the same Heltec board, antenna, gateway
position and 60 s interval for all runs.

For each run:

1. Open the corresponding `.ino` file in Arduino IDE.
2. Use board `Heltec WiFi LoRa 32(V3)`, region `REGION_EU868`, serial monitor
   `115200`.
3. Upload the sketch and wait for OTAA join.
4. Clear or mark the MikroTik Traffic window.
5. Collect 8-10 uplink packets.
6. Save screenshots/logs from Serial Monitor, WinBox Traffic and ChirpStack.

