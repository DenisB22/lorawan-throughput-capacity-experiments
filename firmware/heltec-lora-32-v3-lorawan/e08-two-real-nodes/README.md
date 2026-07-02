# E08 - Two Real Heltec LoRaWAN Nodes

This experiment uses two Heltec LoRa 32 V3 boards as independent LoRaWAN
Class A end nodes. Both nodes use DR5/SF7, 125 kHz bandwidth, unconfirmed
uplink traffic, ADR disabled and a 20 s transmit period.

The payload format follows the thesis codec:

| Byte | Meaning |
|---|---|
| 0 | node_id |
| 1-2 | packet_counter |
| 3 | scenario_id |
| 4-8 | ASCII marker `E08TN` |
| 9 | LoRaWAN data rate |
| 10 | transmit interval in seconds |
| 11 | start delay in seconds |

## ChirpStack devices

Create two devices under the existing `Masters Thesis LoRaWAN` application:

| Device | DevEUI | JoinEUI | AppKey |
|---|---|---|---|
| heltec-node-01 | 59bfb5c3efad93e6 | 0000000000000000 | 2ae4d8144bde6187c8256a983269025e |
| heltec-node-02 | 59bfb5c3efad93e7 | 0000000000000000 | 7c2a4f10d9b36e58a1c04d927be613af |

The second DevEUI and AppKey are local identifiers used for this controlled
private ChirpStack experiment.

## Run order

1. Upload `heltec_lorawan_e08_node01_20s` to the first Heltec board.
2. Upload `heltec_lorawan_e08_node02_20s` to the second Heltec board.
3. Clear WinBox Traffic and ChirpStack Events before the test.
4. Power both boards. Node 02 waits 10 s before its first uplink, so the two
   periodic streams are easier to distinguish.
5. Collect 5-10 minutes of data from WinBox, ChirpStack and at least one
   Serial Monitor log.

