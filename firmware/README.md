# Firmware workspace

This folder contains firmware notes and templates for the LoRaWAN end nodes used in the experiments.

Do not commit or publish real LoRaWAN keys. In the thesis text, use only masked identifiers or example values.

Firmware versioning and experiment traceability are described in:

`firmware/VERSIONING.md`

The practical firmware history used during the experiments is recorded in:

`firmware/firmware-changelog.md`

## Current target

- Board: Heltec LoRa 32 V3, ESP32-S3 + SX1262, EU868.
- Activation: OTAA.
- LoRaWAN version/profile in ChirpStack: LoRaWAN 1.0.2, regional parameters revision A.
- Main application in ChirpStack: `Masters Thesis LoRaWAN`.
- Device profile in ChirpStack: `Heltec LoRa 32 V3 EU868`.

## Arduino IDE preparation

Arduino IDE is installed locally. `arduino-cli` is not currently available in `PATH`, so the first firmware setup will be done through the Arduino IDE GUI.

Current local status:

- Arduino ESP32 core is installed: `esp32` package, version 3.3.8.
- Heltec ESP32 Dev-Boards library is installed: version 2.1.4.
- The installed Heltec library contains LoRaWAN examples under `Documents\Arduino\libraries\Heltec_ESP32_Dev-Boards\examples\LoRaWAN`.
- A thesis-specific template sketch was prepared at:
  `firmware/heltec-lora-32-v3-lorawan/heltec_lorawan_thesis_node/heltec_lorawan_thesis_node.ino`
- A ChirpStack payload codec was prepared at:
  `firmware/heltec-lora-32-v3-lorawan/chirpstack-payload-codec.js`
- The onboarding checklist for the two Heltec boards is:
  `firmware/heltec-lora-32-v3-lorawan/2026-06-25-heltec-onboarding-checklist.md`

Official Heltec setup path:

1. Open Arduino IDE.
2. Go to `File -> Preferences`.
3. Add this board-manager URL to `Additional boards manager URLs`:
   `https://resource.heltec.cn/download/package_heltec_esp32_index.json`
4. Open `Boards Manager`, search for `heltec esp32`, and install the latest Heltec ESP32 package.
5. Open `Library Manager`, search for `HELTEC ESP32`, and install the latest Heltec ESP32 library.
6. Restart Arduino IDE after installing board package/library.

If the Heltec LoRa 32 V3 board is already visible in Arduino IDE, do not reinstall packages. Use the existing setup and open the prepared thesis sketch.

## LoRaWAN node configuration notes

For each Heltec node:

- Use EU868 region.
- Use OTAA, Class A.
- Keep `DevEUI`, `JoinEUI` / `AppEUI`, and `AppKey` identical between ChirpStack and the firmware.
- Use a small payload for repeatable experiments, for example:
  - byte 0: node id
  - bytes 1-2: packet counter
  - byte 3: scenario id
  - remaining bytes: optional test data
- Start with a 60 s uplink period before testing shorter periods or higher offered load.

## ChirpStack payload codec

In ChirpStack, open the Heltec device profile or application codec settings and paste the content of:

`firmware/heltec-lora-32-v3-lorawan/chirpstack-payload-codec.js`

The codec decodes the 12-byte test payload into:

- `node_id`
- `packet_counter`
- `scenario_id`
- `payload_size`
- `filler_hex`

This makes it easier to detect missing packets and to correlate gateway logs, SDR screenshots and Python processing results.

## License note

Heltec's LoRaWAN library can require a board-specific license tied to the ESP32 chip ID. The vendor documentation notes that the license is often already written during factory testing. If the serial monitor stops at a chip-ID/license message, query the license from Heltec's license page and write it through the documented AT command.



