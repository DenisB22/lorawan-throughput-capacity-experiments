# E09 - Antenna Impact

Firmware variants for testing the influence of three LoRa antennas while all
radio and traffic parameters remain fixed.

Common settings:

- Board: Heltec LoRa 32 V3
- Region: EU868
- Activation: OTAA
- Class: A
- ADR: off
- Data rate: DR5 / SF7
- Bandwidth: 125 kHz
- Payload: 12 bytes
- Uplink interval: 30 s
- Packets per run: 10

The counter is stored in RTC memory so that it survives the normal 30-second
sleep cycles. A manual reset or a new upload starts the current series from
packet counter 0 again.

Run order:

1. Upload `heltec_lorawan_e04_short_antenna_10pkt`.
2. Run the short antenna series and save Serial Monitor, WinBox and ChirpStack logs.
3. Wait for packet counters 0-9. If the serial monitor later prints `E09 COMPLETE`,
   the series has ended cleanly.
4. Power off the Heltec board before changing the antenna.
5. Upload and run `heltec_lorawan_e04_mid_antenna_10pkt`.
6. Power off the Heltec board before changing the antenna.
7. Upload and run `heltec_lorawan_e04_long_antenna_10pkt`.

Never transmit without an antenna connected.



