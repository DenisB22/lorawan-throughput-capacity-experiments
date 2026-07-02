# Experiment 03 — Spreading Factor Impact on LoRa Airtime

## Date
2026-06-02

## Objective
Evaluate the impact of the LoRa Spreading Factor on packet airtime and observed RF burst duration while keeping the payload size constant.

The experiment compares transmissions using:
- SF10
- SF12

The payload size remains fixed in both cases in order to isolate the effect of the Spreading Factor.

## Experiment Folder

Recommended folder name:

```text
03-spreading-factor-impact-on-lora-airtime
```

## Screenshot Files

Recommended screenshot names:

```text
figure_01_sf10_receiver_log.png
figure_02_sf10_sdr_waterfall.png
figure_03_sf10_gateway_config.png

figure_04_sf12_receiver_log.png
figure_05_sf12_sdr_waterfall.png
figure_06_sf12_gateway_config.png

figure_07_sf10_airtime_statistics.png
figure_08_sf12_airtime_statistics.png
```

## Hardware
- Shelly device equipped with a LoRa Addon module
- Heltec LoRa32 receiver configured as a gateway-like receiver node
- ADALM Pluto SDR

## Software
- Shelly scripting environment
- Arduino IDE / Heltec receiver firmware
- SDR++
- Serial Monitor

## Fixed LoRa Parameters
- Frequency: 868 MHz
- Bandwidth: 125 kHz
- Coding Rate: 4/5
- Payload size: 64 bytes
- Record count: 30
- Transmit script: fixed-payload sender script for SF testing

## Variable Parameter
Only the Spreading Factor was changed between the two test runs:

| Test | Spreading Factor |
|---|---:|
| Test A | SF10 |
| Test B | SF12 |

## Sender Configuration
The Shelly LoRa configuration was changed manually before each test run.

For the first test, the transmitter was configured with SF10.

For the second test, the transmitter was configured with SF12.

The same fixed-payload script was used in both cases.

The LoRa Spreading Factor was manually configured through the Shelly Web UI before each experiment run. Screenshots of the configuration page were captured for both SF10 and SF12 in order to document the active radio parameters during the experiment.


## Receiver Configuration
The Heltec LoRa receiver was configured with the same Spreading Factor as the transmitter.

For SF10:

```cpp
#define LORA_SPREADING_FACTOR 10
```

For SF12:

```cpp
#define LORA_SPREADING_FACTOR 12
```

All other radio parameters were kept unchanged.

## Gateway / Receiver Code
The same Heltec receiver code was used in all related experiments. Only the Spreading Factor value was changed when required.

The receiver logs the following values for each received LoRa packet:
- RSSI
- SNR
- packet length
- raw hexadecimal payload
- decoded telemetry fields

## SF10 Test

### Expected Behavior
With SF10, the LoRa packet should have a shorter airtime compared to SF12 for the same payload size.

### Captured Data
Fill in after organizing screenshots:

```text
Air time before:
Air time after:
Delta air time:
RSSI:
SNR:
Packet length:
```

### Notes
The SF10 burst should appear shorter in the SDR++ waterfall compared to SF12, assuming the same payload size and bandwidth.

## SF12 Test

### Expected Behavior
With SF12, the LoRa packet should have a longer airtime compared to SF10 for the same payload size.

### Captured Data
Observed receiver-side values from the SF12 run:

```text
RSSI: -30 dBm
SNR: 5 dB
Packet length: 64 bytes
```

Shelly LoRa statistics:

```text
Sent: 384 Bytes
Received: 0 Bytes
Air time: 0.24%
```

### Notes
The SF12 transmission produced a visibly longer RF burst in the SDR++ waterfall. This behavior is expected because a higher Spreading Factor increases the symbol duration, which increases packet airtime.

## SDR Observation
The SDR++ waterfall was used to visually compare the RF burst duration between SF10 and SF12.

The bandwidth is not expected to significantly change because the bandwidth parameter remained fixed at 125 kHz. The main visible difference is the duration of the burst in the time axis of the waterfall.

## Initial Analysis
The experiment demonstrates that increasing the Spreading Factor from SF10 to SF12 significantly increases airtime for the same payload size.

This directly affects the effective capacity of the LoRa communication channel:

```text
Higher Spreading Factor
→ longer symbol duration
→ longer packet airtime
→ higher channel occupancy
→ lower effective throughput and capacity
```

## Initial Conclusion
The experiment confirms that the Spreading Factor has a direct impact on LoRa airtime and channel occupancy. When the payload size is fixed, increasing the Spreading Factor from SF10 to SF12 increases the time required to transmit the same amount of information. This makes SF selection a key factor in LoRaWAN capacity planning.
