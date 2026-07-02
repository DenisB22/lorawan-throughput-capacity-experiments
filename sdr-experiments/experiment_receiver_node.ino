#define RF_FREQUENCY 868000000

#include "LoRaWan_APP.h"
#include "Arduino.h"

#define RF_FREQUENCY 868000000 // EU868
#define TX_OUTPUT_POWER 14

#define LORA_BANDWIDTH 0        // 125 kHz
#define LORA_SPREADING_FACTOR 12
#define LORA_CODINGRATE 1       // 4/5
#define LORA_PREAMBLE_LENGTH 8
#define LORA_SYMBOL_TIMEOUT 0
#define LORA_FIX_LENGTH_PAYLOAD_ON false
#define LORA_IQ_INVERSION_ON false

#define RX_TIMEOUT_VALUE 1000
#define BUFFER_SIZE 64

#define MASK_POWER   0x01
#define MASK_VOLTAGE 0x02
#define MASK_CURRENT 0x04
#define MASK_ENERGY  0x08

char rxpacket[BUFFER_SIZE];

static RadioEvents_t RadioEvents;

int16_t rxSize;
bool lora_idle = true;

uint16_t readU16(const uint8_t *payload, uint16_t &idx) {
  uint16_t value = ((uint16_t)payload[idx] << 8) | payload[idx + 1];
  idx += 2;
  return value;
}

uint32_t readU32(const uint8_t *payload, uint16_t &idx) {
  uint32_t value =
      ((uint32_t)payload[idx] << 24) |
      ((uint32_t)payload[idx + 1] << 16) |
      ((uint32_t)payload[idx + 2] << 8) |
      ((uint32_t)payload[idx + 3]);
  idx += 4;
  return value;
}

void printHexPayload(uint8_t *payload, uint16_t size) {
  Serial.print("RAW HEX: ");
  for (uint16_t i = 0; i < size; i++) {
    if (payload[i] < 16) Serial.print("0");
    Serial.print(payload[i], HEX);
    Serial.print(" ");
  }
  Serial.println();
}

void decodeTelemetry(uint8_t *payload, uint16_t size) {
  if (size < 7) {
    Serial.println("Invalid packet: too short");
    return;
  }

  uint16_t idx = 0;

  uint8_t deviceId = payload[idx++];
  uint8_t seq = payload[idx++];
  uint32_t timestamp = readU32(payload, idx);
  uint8_t mask = payload[idx++];

  Serial.println("---- Decoded Telemetry ----");
  Serial.print("device_id: ");
  Serial.println(deviceId);

  Serial.print("seq: ");
  Serial.println(seq);

  Serial.print("timestamp: ");
  Serial.println(timestamp);

  Serial.print("mask: 0b");
  for (int bit = 7; bit >= 0; bit--) {
    Serial.print((mask >> bit) & 1);
  }
  Serial.println();

  if (mask & MASK_POWER) {
    if (idx + 2 > size) {
      Serial.println("Invalid packet: missing power");
      return;
    }
    uint16_t raw = readU16(payload, idx);
    float power = raw / 10.0;
    Serial.print("power: ");
    Serial.print(power);
    Serial.println(" W");
  }

  if (mask & MASK_VOLTAGE) {
    if (idx + 2 > size) {
      Serial.println("Invalid packet: missing voltage");
      return;
    }
    uint16_t raw = readU16(payload, idx);
    float voltage = raw / 10.0;
    Serial.print("voltage: ");
    Serial.print(voltage);
    Serial.println(" V");
  }

  if (mask & MASK_CURRENT) {
    if (idx + 2 > size) {
      Serial.println("Invalid packet: missing current");
      return;
    }
    uint16_t raw = readU16(payload, idx);
    float current = raw / 1000.0;
    Serial.print("current: ");
    Serial.print(current, 3);
    Serial.println(" A");
  }

  if (mask & MASK_ENERGY) {
    if (idx + 2 > size) {
      Serial.println("Invalid packet: missing energy_1m");
      return;
    }
    uint16_t raw = readU16(payload, idx);
    float energy = raw / 1000.0;
    Serial.print("energy_1m: ");
    Serial.print(energy, 3);
    Serial.println(" Wh");
  }

  if (idx != size) {
    Serial.print("Warning: unused bytes: ");
    Serial.println(size - idx);
  }

  Serial.println("---------------------------");
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  Serial.println();
  Serial.println("HELTEC GATEWAY STARTED");
  Serial.println("Frequency: 868 MHz");
  Serial.println("SF12");
  Serial.println("BW125");
  Mcu.begin(HELTEC_BOARD, SLOW_CLK_TPYE);

  rxSize = 0;

  RadioEvents.RxDone = OnRxDone;
  Radio.Init(&RadioEvents);
  Radio.SetChannel(RF_FREQUENCY);

  Radio.SetRxConfig(
      MODEM_LORA,
      LORA_BANDWIDTH,
      LORA_SPREADING_FACTOR,
      LORA_CODINGRATE,
      0,
      LORA_PREAMBLE_LENGTH,
      LORA_SYMBOL_TIMEOUT,
      LORA_FIX_LENGTH_PAYLOAD_ON,
      0,
      true,
      0,
      0,
      LORA_IQ_INVERSION_ON,
      true
  );

  Serial.println("Heltec LoRa Gateway RX ready");
}

void loop() {
  if (lora_idle) {
    lora_idle = false;
    Serial.println("Listening for LoRa packets...");
    Radio.Rx(0);
  }

  Radio.IrqProcess();
}

void OnRxDone(uint8_t *payload, uint16_t size, int16_t rssi, int8_t snr) {
  rxSize = size;

  Radio.Sleep();

  Serial.println();
  Serial.print("Received LoRa packet. RSSI=");
  Serial.print(rssi);
  Serial.print(" SNR=");
  Serial.print(snr);
  Serial.print(" Length=");
  Serial.println(size);

  printHexPayload(payload, size);
  decodeTelemetry(payload, size);

  lora_idle = true;
}