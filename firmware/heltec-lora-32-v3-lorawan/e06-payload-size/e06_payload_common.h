/*
  Common firmware for E06 payload size experiment.

  Each sketch defines E06_PAYLOAD_SIZE and E06_LABEL before including this file.
  The radio settings remain fixed, so the only changed variable is the
  application payload size.
*/

#include "LoRaWan_APP.h"

#ifndef E06_PAYLOAD_SIZE
#error "E06_PAYLOAD_SIZE must be defined before including e06_payload_common.h"
#endif

#ifndef E06_LABEL
#define E06_LABEL "payload test"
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

static const uint8_t E06_FIXED_DR = 5;
static const uint32_t E06_TX_INTERVAL_MS = 60000UL;
static const uint8_t NODE_ID = 1;
static const uint8_t SCENARIO_ID = 60 + (E06_PAYLOAD_SIZE / 4);
static uint16_t packetCounter = 0;

static void prepareTxFrame(uint8_t port)
{
  (void)port;

  appDataSize = E06_PAYLOAD_SIZE;
  appData[0] = NODE_ID;
  appData[1] = (packetCounter >> 8) & 0xFF;
  appData[2] = packetCounter & 0xFF;
  appData[3] = SCENARIO_ID;

  for (uint8_t i = 4; i < appDataSize; i++) {
    appData[i] = 0xA0 + (i & 0x0F);
  }

  packetCounter++;
}

void setup()
{
  Serial.begin(115200);
  delay(1500);
  Serial.print("E06 fixed DR5 / SF7, ADR off, ");
  Serial.print(E06_LABEL);
  Serial.println(", 60 s period");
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
      appTxDutyCycle = E06_TX_INTERVAL_MS;
      LoRaWAN.setDefaultDR(E06_FIXED_DR);
      break;
    }
    case DEVICE_STATE_JOIN:
    {
      LoRaWAN.join();
      break;
    }
    case DEVICE_STATE_SEND:
    {
      Serial.print("E06 SEND packet_counter=");
      Serial.print(packetCounter);
      Serial.print(" payload_size=");
      Serial.print(E06_PAYLOAD_SIZE);
      Serial.print(" fixed_dr=");
      Serial.println(E06_FIXED_DR);
      prepareTxFrame(appPort);
      LoRaWAN.send();
      deviceState = DEVICE_STATE_CYCLE;
      break;
    }
    case DEVICE_STATE_CYCLE:
    {
      appTxDutyCycle = E06_TX_INTERVAL_MS;
      txDutyCycleTime = E06_TX_INTERVAL_MS;
      Serial.print("E06 next uplink in ");
      Serial.print(txDutyCycleTime);
      Serial.println(" ms");
      LoRaWAN.cycle(E06_TX_INTERVAL_MS);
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

