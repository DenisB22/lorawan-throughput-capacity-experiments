# Firmware file-versioning rules

This folder keeps the firmware used during the LoRaWAN experiments.

The current thesis workflow does not require Git commits during the experiment week. Instead, every meaningful firmware variant is kept as a separate Arduino sketch folder with a descriptive name.

## Main idea

Use separate sketch folders by experiment purpose, for example:

```text
firmware/heltec-lora-32-v3-lorawan/
  heltec_lorawan_thesis_node_baseline_dr5_12b_60s/
    heltec_lorawan_thesis_node_baseline_dr5_12b_60s.ino

  heltec_lorawan_thesis_node_e04_antenna_dr5_12b_60s/
    heltec_lorawan_thesis_node_e04_antenna_dr5_12b_60s.ino

  heltec_lorawan_thesis_node_e05_spreading_factor/
    heltec_lorawan_thesis_node_e05_spreading_factor.ino

  heltec_lorawan_thesis_node_e06_payload_size/
    heltec_lorawan_thesis_node_e06_payload_size.ino
```

Arduino IDE expects the `.ino` file to have the same name as its folder, so every variant should follow that rule.

## Naming convention

Use names that describe the experiment and the important radio/application parameters:

```text
heltec_lorawan_thesis_node_<experiment>_<main_parameter>.ino
```

Examples:

```text
heltec_lorawan_thesis_node_baseline_dr5_12b_60s.ino
heltec_lorawan_thesis_node_e04_antenna_dr5_12b_60s.ino
heltec_lorawan_thesis_node_e05_sf7_sf9_sf12.ino
heltec_lorawan_thesis_node_e06_payload_12_24_48b.ino
```

## Local working sketch

The currently deployed sketch can remain the active working version:

```text
firmware/heltec-lora-32-v3-lorawan/heltec_lorawan_thesis_node/heltec_lorawan_thesis_node.ino
```

Before changing it for a new experiment, copy it into a new sketch folder with a descriptive name. This preserves the exact code used for the previous experiment.

## Firmware notes

Every firmware variant should be recorded in:

```text
firmware/firmware-changelog.md
```

For each variant, record:

- filename / sketch folder;
- experiment number;
- board used;
- payload size;
- transmission interval;
- data rate / spreading factor;
- whether ADR is enabled;
- whether uplink is confirmed or unconfirmed;
- result folder under `05-results`.

## Secrets

The working `.ino` files may contain real LoRaWAN identifiers while experiments are running locally.

Before publishing the project, create sanitized public copies or replace the real values with placeholders:

```text
DevEUI = <masked>
JoinEUI = <masked>
AppKey = <masked>
```

Do not publish real `AppKey`, session keys or ABP keys.

## Repository upload after the thesis

After the thesis is completed, the whole folder can be uploaded to a repository in one initial commit. The commit history will not show every small experimental change, but the separate sketch folders and changelog will preserve the practical traceability of the firmware used in the work.



