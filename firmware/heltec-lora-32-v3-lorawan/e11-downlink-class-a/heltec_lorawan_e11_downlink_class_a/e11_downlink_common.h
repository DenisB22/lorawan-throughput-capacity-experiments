/*
  Common firmware for E11 downlink Class A experiment.

  The node sends short uplink packets every 30 seconds. A downlink queued
  from ChirpStack is received in the Class A RX1/RX2 window after an uplink.
*/

#include "LoRaWan_APP.h"

#ifndef E12_LABEL
#define E12_LABEL "downlink Class A observation"
#endif

uint8_t devEui[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private DevEUI
uint8_t appEui[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private JoinEUI/AppEUI
uint8_t appKey[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private AppKey

uint8_t nwkSKey[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private NwkSKey
uint8_t appSKey[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private AppSKey
uint32_t devAddr = 0x00000000;

uint16_t userChannelsMask[6] = { 0x00FF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 };

LoRaMacRegion_t loraWanRegion = ACTIVE_REGION;
DeviceClass_t loraWanClass = CLASS_A;

uint32_t appTxDutyCycle = 30000;

bool overTheAirActivation = true;
bool loraWanAdr = false;
bool isTxConfirmed = false;

uint8_t appPort = 2;
uint8_t confirmedNbTrials = 1;

static const uint8_t E12_FIXED_DR = 5;
static const uint8_t E12_PAYLOAD_SIZE = 12;
static const uint8_t E12_MAX_PACKETS = 12;
static const uint32_t E12_TX_INTERVAL_MS = 30000UL;
static const uint8_t NODE_ID = 1;
static const uint8_t SCENARIO_ID = 120;

RTC_DATA_ATTR static uint16_t packetCounter = 0;
RTC_DATA_ATTR static bool e12Completed = false;

static void prepareTxFrame(uint8_t port)
{
  (void)port;

  appDataSize = E12_PAYLOAD_SIZE;
  appData[0] = NODE_ID;
  appData[1] = (packetCounter >> 8) & 0xFF;
  appData[2] = packetCounter & 0xFF;
  appData[3] = SCENARIO_ID;
  appData[4] = 0x44; // D
  appData[5] = 0x4F; // O
  appData[6] = 0x57; // W
  appData[7] = 0x4E; // N
  appData[8] = 0x4C; // L
  appData[9] = E12_FIXED_DR;
  appData[10] = E12_MAX_PACKETS;
  appData[11] = E12_TX_INTERVAL_MS / 1000UL;

  packetCounter++;
}

extern "C" void downLinkDataHandle(McpsIndication_t *mcpsIndication)
{
  Serial.print("E12 DOWNLINK rx_window=");
  Serial.print(mcpsIndication->RxSlot ? "RX2" : "RX1");
  Serial.print(" size=");
  Serial.print(mcpsIndication->BufferSize);
  Serial.print(" port=");
  Serial.print(mcpsIndication->Port);
  Serial.print(" payload_hex=");

  for (uint8_t i = 0; i < mcpsIndication->BufferSize; i++) {
    if (mcpsIndication->Buffer[i] < 0x10) {
      Serial.print("0");
    }
    Serial.print(mcpsIndication->Buffer[i], HEX);
  }
  Serial.println();
}

void setup()
{
  esp_sleep_wakeup_cause_t wakeupReason = esp_sleep_get_wakeup_cause();
  if (wakeupReason != ESP_SLEEP_WAKEUP_TIMER) {
    packetCounter = 0;
    e12Completed = false;
  }

  Serial.begin(115200);
  delay(1500);
  Serial.print("E12 ");
  Serial.print(E12_LABEL);
  Serial.println(", ADR off, 12-byte uplink payload, 30 s period, max 12 packets");
  Mcu.begin(HELTEC_BOARD, SLOW_CLK_TPYE);
}

void loop()
{
  if (e12Completed) {
    delay(1000);
    return;
  }

  switch (deviceState)
  {
    case DEVICE_STATE_INIT:
    {
#if (LORAWAN_DEVEUI_AUTO)
      LoRaWAN.generateDeveuiByChipID();
#endif
      LoRaWAN.init(loraWanClass, loraWanRegion);
      appTxDutyCycle = E12_TX_INTERVAL_MS;
      LoRaWAN.setDefaultDR(E12_FIXED_DR);
      break;
    }
    case DEVICE_STATE_JOIN:
    {
      LoRaWAN.join();
      break;
    }
    case DEVICE_STATE_SEND:
    {
      if (packetCounter >= E12_MAX_PACKETS) {
        Serial.print("E12 COMPLETE sent_packets=");
        Serial.println(packetCounter);
        e12Completed = true;
        break;
      }

      Serial.print("E12 SEND packet_counter=");
      Serial.print(packetCounter);
      Serial.print(" fixed_dr=");
      Serial.println(E12_FIXED_DR);
      prepareTxFrame(appPort);
      LoRaWAN.send();
      deviceState = DEVICE_STATE_CYCLE;
      break;
    }
    case DEVICE_STATE_CYCLE:
    {
      appTxDutyCycle = E12_TX_INTERVAL_MS;
      txDutyCycleTime = E12_TX_INTERVAL_MS;
      Serial.print("E12 next uplink in ");
      Serial.print(txDutyCycleTime);
      Serial.println(" ms");
      LoRaWAN.cycle(E12_TX_INTERVAL_MS);
      deviceState = DEVICE_STATE_SLEEP;
      break;
    }
    case DEVICE_STATE_SLEEP:
    {
      LoRaWAN.sleep(loraWanClass);
      break;
    }
    default:
    {
      deviceState = DEVICE_STATE_INIT;
      break;
    }
  }
}


