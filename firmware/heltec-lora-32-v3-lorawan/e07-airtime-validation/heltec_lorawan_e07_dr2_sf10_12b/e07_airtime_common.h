/*
  Common firmware for E07 airtime validation experiment.

  Each sketch defines E07_DATA_RATE, E07_PAYLOAD_SIZE and E07_LABEL before
  including this file. The experiment compares theoretical airtime with the
  visible burst duration in SDR++.
*/

#include "LoRaWan_APP.h"

#ifndef E07_DATA_RATE
#error "E07_DATA_RATE must be defined before including e07_airtime_common.h"
#endif

#ifndef E07_PAYLOAD_SIZE
#error "E07_PAYLOAD_SIZE must be defined before including e07_airtime_common.h"
#endif

#ifndef E07_LABEL
#define E07_LABEL "airtime validation"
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

static const uint8_t E07_FIXED_DR = E07_DATA_RATE;
static const uint32_t E07_TX_INTERVAL_MS = 60000UL;
static const uint8_t NODE_ID = 1;
static const uint8_t SCENARIO_ID = 70 + E07_FIXED_DR + (E07_PAYLOAD_SIZE / 16);
static uint16_t packetCounter = 0;

static void prepareTxFrame(uint8_t port)
{
  (void)port;

  appDataSize = E07_PAYLOAD_SIZE;
  appData[0] = NODE_ID;
  appData[1] = (packetCounter >> 8) & 0xFF;
  appData[2] = packetCounter & 0xFF;
  appData[3] = SCENARIO_ID;

  for (uint8_t i = 4; i < appDataSize; i++) {
    appData[i] = 0xB0 + (i & 0x0F);
  }

  packetCounter++;
}

void setup()
{
  Serial.begin(115200);
  delay(1500);
  Serial.print("E07 ");
  Serial.print(E07_LABEL);
  Serial.print(", fixed DR");
  Serial.print(E07_FIXED_DR);
  Serial.print(", payload=");
  Serial.print(E07_PAYLOAD_SIZE);
  Serial.println(" B, ADR off, 60 s period");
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
      appTxDutyCycle = E07_TX_INTERVAL_MS;
      LoRaWAN.setDefaultDR(E07_FIXED_DR);
      break;
    }
    case DEVICE_STATE_JOIN:
    {
      LoRaWAN.join();
      break;
    }
    case DEVICE_STATE_SEND:
    {
      Serial.print("E07 SEND packet_counter=");
      Serial.print(packetCounter);
      Serial.print(" payload_size=");
      Serial.print(E07_PAYLOAD_SIZE);
      Serial.print(" fixed_dr=");
      Serial.println(E07_FIXED_DR);
      prepareTxFrame(appPort);
      LoRaWAN.send();
      deviceState = DEVICE_STATE_CYCLE;
      break;
    }
    case DEVICE_STATE_CYCLE:
    {
      appTxDutyCycle = E07_TX_INTERVAL_MS;
      txDutyCycleTime = E07_TX_INTERVAL_MS;
      Serial.print("E07 next uplink in ");
      Serial.print(txDutyCycleTime);
      Serial.println(" ms");
      LoRaWAN.cycle(E07_TX_INTERVAL_MS);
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

