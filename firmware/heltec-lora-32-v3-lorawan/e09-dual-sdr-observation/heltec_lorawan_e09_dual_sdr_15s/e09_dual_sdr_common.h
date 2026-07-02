/*
  Common firmware for E09 dual-SDR observation experiment.

  The sketch sends a short sequence of LoRaWAN uplink packets so that two SDR
  receivers can observe the same RF activity at the same time.
*/

#include "LoRaWan_APP.h"

#ifndef E10_LABEL
#define E10_LABEL "dual SDR observation"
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

uint32_t appTxDutyCycle = 15000;

bool overTheAirActivation = true;
bool loraWanAdr = false;
bool isTxConfirmed = false;

uint8_t appPort = 2;
uint8_t confirmedNbTrials = 1;

static const uint8_t E10_FIXED_DR = 5;
static const uint8_t E10_PAYLOAD_SIZE = 12;
static const uint8_t E10_MAX_PACKETS = 10;
static const uint32_t E10_TX_INTERVAL_MS = 15000UL;
static const uint8_t NODE_ID = 1;
static const uint8_t SCENARIO_ID = 100;

RTC_DATA_ATTR static uint16_t packetCounter = 0;
RTC_DATA_ATTR static bool e10Completed = false;

static void prepareTxFrame(uint8_t port)
{
  (void)port;

  appDataSize = E10_PAYLOAD_SIZE;
  appData[0] = NODE_ID;
  appData[1] = (packetCounter >> 8) & 0xFF;
  appData[2] = packetCounter & 0xFF;
  appData[3] = SCENARIO_ID;
  appData[4] = 0x45; // E
  appData[5] = 0x31; // 1
  appData[6] = 0x30; // 0
  appData[7] = 0x53; // S
  appData[8] = 0x44; // D
  appData[9] = E10_FIXED_DR;
  appData[10] = E10_MAX_PACKETS;
  appData[11] = E10_TX_INTERVAL_MS / 1000UL;

  packetCounter++;
}

void setup()
{
  esp_sleep_wakeup_cause_t wakeupReason = esp_sleep_get_wakeup_cause();
  if (wakeupReason != ESP_SLEEP_WAKEUP_TIMER) {
    packetCounter = 0;
    e10Completed = false;
  }

  Serial.begin(115200);
  delay(1500);
  Serial.print("E10 ");
  Serial.print(E10_LABEL);
  Serial.println(", ADR off, 12-byte payload, 15 s period, max 10 packets");
  Mcu.begin(HELTEC_BOARD, SLOW_CLK_TPYE);
}

void loop()
{
  if (e10Completed) {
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
      appTxDutyCycle = E10_TX_INTERVAL_MS;
      LoRaWAN.setDefaultDR(E10_FIXED_DR);
      break;
    }
    case DEVICE_STATE_JOIN:
    {
      LoRaWAN.join();
      break;
    }
    case DEVICE_STATE_SEND:
    {
      if (packetCounter >= E10_MAX_PACKETS) {
        Serial.print("E10 COMPLETE sent_packets=");
        Serial.println(packetCounter);
        e10Completed = true;
        break;
      }

      Serial.print("E10 SEND packet_counter=");
      Serial.print(packetCounter);
      Serial.print(" fixed_dr=");
      Serial.println(E10_FIXED_DR);
      prepareTxFrame(appPort);
      LoRaWAN.send();
      deviceState = DEVICE_STATE_CYCLE;
      break;
    }
    case DEVICE_STATE_CYCLE:
    {
      appTxDutyCycle = E10_TX_INTERVAL_MS;
      txDutyCycleTime = E10_TX_INTERVAL_MS;
      Serial.print("E10 next uplink in ");
      Serial.print(txDutyCycleTime);
      Serial.println(" ms");
      LoRaWAN.cycle(E10_TX_INTERVAL_MS);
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


