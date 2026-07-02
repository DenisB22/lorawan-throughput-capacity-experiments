# Heltec LoRa 32 V3 LoRaWAN preparation

Target board:

```text
Heltec LoRa 32 V3
ESP32-S3 + SX1262
Frequency range: 863-928 MHz
Region for experiments: EU868
```

## Goal

Configure the board as a LoRaWAN Class A end device that sends periodic uplink payloads to the MikroTik KNOT LR8 gateway and ChirpStack network server.

## Preferred path

1. Install or open Arduino IDE.
2. Add Heltec ESP32 board support and libraries.
3. Select the Heltec WiFi LoRa 32 V3 board.
4. Open a Heltec LoRaWAN OTAA example.
5. Set region to `EU868`.
6. Register the device in ChirpStack.
7. Copy the generated OTAA identifiers into the firmware:
   - DevEUI
   - JoinEUI / AppEUI
   - AppKey
8. Upload the firmware.
9. Confirm OTAA join in ChirpStack.
10. Confirm periodic uplink events.

## Fallback path

If the Heltec LoRaWAN library blocks us because of license or setup issues, use RadioLib with SX1262 and LoRaWAN support.

## Test payload format

Use a compact payload that is easy to decode and track:

```text
node_id, packet_counter, scenario_id
```

For binary payloads, use:

```text
byte 0      node_id
byte 1..2   packet_counter
byte 3      scenario_id
byte 4..n   optional test data
```

## Experiment scenarios

- Node 1: 12 byte application payload, 60 s period.
- Node 2: 12 byte application payload, 60 s period, different initial delay.
- Higher load scenario: 12 byte application payload, 20-30 s period.
- Payload scenario: 12, 24 and 48 byte application payload.
- Link-quality scenario: different antenna/position combinations.

## Values to record

- Board identifier: Node 1 / Node 2.
- DevEUI, masked in thesis notes.
- Join mode: OTAA or ABP.
- Region: EU868.
- Payload size.
- Transmission period.
- Confirmed or unconfirmed uplink.
- Data rate / SF if configured manually.
- Antenna used.
- Position.


