/*
  E05 spreading factor experiment: DR5 / SF7.

  Target board: Heltec LoRa 32 V3, ESP32-S3 + SX1262, EU868.
  Activation: OTAA, Class A.

  ADR is disabled intentionally so that LoRaWAN.setDefaultDR(E05_DATA_RATE)
  controls the uplink data rate during the experiment.
*/

#include "LoRaWan_APP.h"

#ifndef E05_DATA_RATE
#define E05_DATA_RATE 5
#endif

#ifndef E05_LABEL
#define E05_LABEL "DR5 / SF7"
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

uint32_t appTxDutyCycle = 60000;

bool overTheAirActivation = true;
bool loraWanAdr = false;
bool isTxConfirmed = false;

uint8_t appPort = 2;
uint8_t confirmedNbTrials = 1;

static const uint8_t E05_FIXED_DR = E05_DATA_RATE;
static const uint32_t E05_TX_INTERVAL_MS = 60000UL;
static const uint8_t NODE_ID = 1;
static const uint8_t SCENARIO_ID = 50 + E05_FIXED_DR;
static uint16_t packetCounter = 0;

static void prepareTxFrame(uint8_t port)
{
  (void)port;

  appDataSize = 12;
  appData[0] = NODE_ID;
  appData[1] = (packetCounter >> 8) & 0xFF;
  appData[2] = packetCounter & 0xFF;
  appData[3] = SCENARIO_ID;
  appData[4] = 0x44;
  appData[5] = 0x45;
  appData[6] = 0x4E;
  appData[7] = 0x49;
  appData[8] = 0x53;
  appData[9] = 0x00;
  appData[10] = 0x00;
  appData[11] = 0x00;

  packetCounter++;
}

void setup()
{
  Serial.begin(115200);
  delay(1500);
  Serial.print("E05 fixed ");
  Serial.print(E05_LABEL);
  Serial.println(", ADR off, 12-byte payload, 60 s period");
  Mcu.begin(HELTEC_BOARD, SLOW_CLK_TPYE);
}

void loop()
{
  switch (deviceState)
  {
    case DEVICE_STATE_INIT:
    {
#if (LORAWAN_DEVEUI_AUTO)
      LoRaWAN.generateDeveuiByChipID();
#endif
      LoRaWAN.init(loraWanClass, loraWanRegion);
      appTxDutyCycle = E05_TX_INTERVAL_MS;
      LoRaWAN.setDefaultDR(E05_FIXED_DR);
      break;
    }
    case DEVICE_STATE_JOIN:
    {
      LoRaWAN.join();
      break;
    }
    case DEVICE_STATE_SEND:
    {
      Serial.print("E05 SEND packet_counter=");
      Serial.print(packetCounter);
      Serial.print(" fixed_dr=");
      Serial.println(E05_FIXED_DR);
      prepareTxFrame(appPort);
      LoRaWAN.send();
      deviceState = DEVICE_STATE_CYCLE;
      break;
    }
    case DEVICE_STATE_CYCLE:
    {
      appTxDutyCycle = E05_TX_INTERVAL_MS;
      txDutyCycleTime = E05_TX_INTERVAL_MS;
      Serial.print("E05 next uplink in ");
      Serial.print(txDutyCycleTime);
      Serial.println(" ms");
      LoRaWAN.cycle(E05_TX_INTERVAL_MS);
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

