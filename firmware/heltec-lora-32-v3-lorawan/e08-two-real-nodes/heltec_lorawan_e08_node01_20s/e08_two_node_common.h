/*
  Common firmware for E08 two-node LoRaWAN experiment.

  Each sketch defines E08_NODE_ID, E08_LABEL and E08_START_DELAY_MS before
  including this file. The experiment checks how two real end nodes share the
  same LoRaWAN gateway and uplink channel set.
*/

#include "LoRaWan_APP.h"

#ifndef E08_NODE_ID
#error "E08_NODE_ID must be defined before including e08_two_node_common.h"
#endif

#ifndef E08_LABEL
#define E08_LABEL "two-node experiment"
#endif

#ifndef E08_START_DELAY_MS
#define E08_START_DELAY_MS 0UL
#endif

static const uint8_t E08_FIXED_DR = 5;
static const uint32_t E08_TX_INTERVAL_MS = 20000UL;
static const uint8_t SCENARIO_ID = 80;

#if E08_NODE_ID == 1
uint8_t devEui[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private DevEUI
uint8_t appKey[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private AppKey
#elif E08_NODE_ID == 2
uint8_t devEui[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private DevEUI
uint8_t appKey[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private AppKey
#else
#error "Only E08_NODE_ID 1 and 2 are configured"
#endif

uint8_t appEui[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private JoinEUI/AppEUI

uint8_t nwkSKey[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private NwkSKey
uint8_t appSKey[] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }; // TODO: set private AppSKey
uint32_t devAddr = 0x00000000;

uint16_t userChannelsMask[6] = { 0x00FF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 };

LoRaMacRegion_t loraWanRegion = ACTIVE_REGION;
DeviceClass_t loraWanClass = CLASS_A;

uint32_t appTxDutyCycle = E08_TX_INTERVAL_MS;

bool overTheAirActivation = true;
bool loraWanAdr = false;
bool isTxConfirmed = false;

uint8_t appPort = 2;
uint8_t confirmedNbTrials = 1;

RTC_DATA_ATTR uint16_t packetCounter = 0;
RTC_DATA_ATTR bool startDelayApplied = false;

static void prepareTxFrame(uint8_t port)
{
  (void)port;

  appDataSize = 12;
  appData[0] = E08_NODE_ID;
  appData[1] = (packetCounter >> 8) & 0xFF;
  appData[2] = packetCounter & 0xFF;
  appData[3] = SCENARIO_ID;
  appData[4] = 0x45; // E
  appData[5] = 0x30; // 0
  appData[6] = 0x38; // 8
  appData[7] = 0x54; // T
  appData[8] = 0x4E; // N
  appData[9] = E08_FIXED_DR;
  appData[10] = E08_TX_INTERVAL_MS / 1000UL;
  appData[11] = E08_START_DELAY_MS / 1000UL;

  packetCounter++;
}

void setup()
{
  Serial.begin(115200);
  delay(1500);
  Serial.print("E08 ");
  Serial.print(E08_LABEL);
  Serial.print(", node_id=");
  Serial.print(E08_NODE_ID);
  Serial.println(", ADR off, 12-byte payload");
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
      appTxDutyCycle = E08_TX_INTERVAL_MS;
      LoRaWAN.setDefaultDR(E08_FIXED_DR);
      break;
    }
    case DEVICE_STATE_JOIN:
    {
      LoRaWAN.join();
      break;
    }
    case DEVICE_STATE_SEND:
    {
      if (!startDelayApplied && E08_START_DELAY_MS > 0UL) {
        Serial.print("E08 initial start delay ");
        Serial.print(E08_START_DELAY_MS);
        Serial.println(" ms");
        delay(E08_START_DELAY_MS);
        startDelayApplied = true;
      }

      Serial.print("E08 SEND node_id=");
      Serial.print(E08_NODE_ID);
      Serial.print(" packet_counter=");
      Serial.print(packetCounter);
      Serial.print(" fixed_dr=");
      Serial.println(E08_FIXED_DR);
      prepareTxFrame(appPort);
      LoRaWAN.send();
      deviceState = DEVICE_STATE_CYCLE;
      break;
    }
    case DEVICE_STATE_CYCLE:
    {
      appTxDutyCycle = E08_TX_INTERVAL_MS;
      txDutyCycleTime = E08_TX_INTERVAL_MS;
      Serial.print("E08 next uplink in ");
      Serial.print(txDutyCycleTime);
      Serial.println(" ms");
      LoRaWAN.cycle(E08_TX_INTERVAL_MS);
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

