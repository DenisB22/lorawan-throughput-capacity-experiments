# E11 - Distance / Range Experiment

Firmware:

- `heltec_lorawan_e10_distance_10pkt_30s`

Configuration:

- LoRaWAN: OTAA, Class A
- ADR: off
- Data rate: DR5 / SF7
- Bandwidth: 125 kHz
- Payload: 12 B
- Interval: 30 s
- Packets per power cycle: 10

Field procedure:

1. Upload the firmware while the Heltec board is connected to the laptop.
2. Keep the same antenna for all positions.
3. Disconnect the board from the laptop and power it from a portable battery.
4. For each position, power-cycle the Heltec board and note the exact start time.
5. Wait approximately 6 minutes, then check ChirpStack and WinBox through AnyDesk.
6. Save a screenshot or export for every position.

Suggested positions:

- P1: same room / near gateway
- P2: another room
- P3: outside / car near the building
- P4: approximately 1 km away, if packets are still received

Record for every position:

- position name
- approximate distance
- physical conditions: walls, indoor/outdoor, car, line of sight if applicable
- antenna used
- start and end time
- number of received packets
- RSSI range and average
- SNR range and average
- frame counter continuity

If no packets are received at a position, keep the time window and describe it as
the first tested point where communication was not confirmed.


