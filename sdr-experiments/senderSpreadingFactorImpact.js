// Experiment 04 — Spreading Factor Impact with Fixed Payload
// Purpose:
// Send identical LoRa payloads so that the only experimental variable is
// the Spreading Factor configured in the Shelly LoRa settings.
//
// Procedure:
// 1. Stop the normal/mock sender script to avoid overlapping transmissions.
// 2. Configure Shelly LoRa Spreading Factor to SF10.
// 3. Record Air time before the test.
// 4. Run this script and capture SDR++ waterfall at 868 MHz.
// 5. Record Air time after the test.
// 6. Repeat the same procedure with SF12.
// 7. Compare delta_airtime = Air time after - Air time before.
//
// Fixed payload:
// RECORD_COUNT = 30
// TX LEN = 4 bytes header + 2 bytes per record = 64 bytes

let DEVICE_ID = 1;
let CUSTOM_EPOCH_UNIX = 1767225600; // 2026-01-01 00:00:00 UTC

let RECORD_COUNT = 30;          // fixed payload size
let TOTAL_PACKETS = 3;          // identical packets per SF test
let SEND_INTERVAL_MS = 15000;   // spacing between packets for visible SDR bursts

let MIN_POWER_W = 50;
let MAX_POWER_W = 3500;

let sentPackets = 0;
let sendTimer = null;

function clamp(value, minValue, maxValue) {
  if (value < minValue) return minValue;
  if (value > maxValue) return maxValue;
  return value;
}

function pushU24(bytes, value) {
  value = Math.round(value);
  value = clamp(value, 0, 16777215);

  bytes.push((value >> 16) & 0xff);
  bytes.push((value >> 8) & 0xff);
  bytes.push(value & 0xff);
}

function pushU16(bytes, value) {
  value = Math.round(value);
  value = clamp(value, 0, 65535);

  bytes.push((value >> 8) & 0xff);
  bytes.push(value & 0xff);
}

function base64Encode(bytes) {
  let chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  let result = "";
  let i = 0;

  while (i < bytes.length) {
    let b1 = bytes[i++];
    let b2 = i < bytes.length ? bytes[i++] : null;
    let b3 = i < bytes.length ? bytes[i++] : null;

    result += chars[b1 >> 2];
    result += chars[((b1 & 3) << 4) | (b2 === null ? 0 : (b2 >> 4))];

    if (b2 === null) {
      result += "==";
    } else {
      result += chars[((b2 & 15) << 2) | (b3 === null ? 0 : (b3 >> 6))];
      result += b3 === null ? "=" : chars[b3 & 63];
    }
  }

  return result;
}

function randomInt(minValue, maxValue) {
  return Math.floor(Math.random() * (maxValue - minValue + 1)) + minValue;
}

function createSyntheticRecord(recordIndex) {
  let relativeSlot = recordIndex % 32;
  let power = randomInt(MIN_POWER_W, MAX_POWER_W);
  let powerCode = Math.round(power / 2);
  powerCode = clamp(powerCode, 0, 2047);

  return ((relativeSlot & 0x1f) << 11) | (powerCode & 0x07ff);
}

function buildPayload(recordCount) {
  let nowUnix = Math.floor(Date.now() / 1000);
  let masterMinutes = Math.floor((nowUnix - CUSTOM_EPOCH_UNIX) / 60);
  masterMinutes = clamp(masterMinutes, 0, 16777215);

  let bytes = [];
  bytes.push(DEVICE_ID & 0xff);
  pushU24(bytes, masterMinutes);

  for (let i = 0; i < recordCount; i++) {
    pushU16(bytes, createSyntheticRecord(i));
  }

  return {
    bytes: bytes,
    b64: base64Encode(bytes),
    masterMinutes: masterMinutes,
    timestampUnix: nowUnix
  };
}

function stopExperiment() {
  if (sendTimer !== null) {
    Timer.clear(sendTimer);
    sendTimer = null;
  }

  print("Experiment 04 completed.");
  print("Total packets sent: " + sentPackets);
  print("Fixed records per packet: " + RECORD_COUNT);
  print("Fixed TX LEN per packet: " + (4 + RECORD_COUNT * 2) + " bytes");
  print("Use the same script once with SF10 and once with SF12.");
}

function sendFixedPayload() {
  if (sentPackets >= TOTAL_PACKETS) {
    stopExperiment();
    return;
  }

  let payload = buildPayload(RECORD_COUNT);
  sentPackets++;

  print("--------------------------------------------------");
  print("Experiment 04 fixed-payload SF test");
  print("Packet index=" + sentPackets + "/" + TOTAL_PACKETS);
  print("Records=" + RECORD_COUNT);
  print("Expected TX LEN=" + (4 + RECORD_COUNT * 2));
  print("Actual TX LEN=" + payload.bytes.length);
  print("Timestamp unix=" + payload.timestampUnix);
  print("Master minutes=" + payload.masterMinutes);
  print("TX HEX=" + JSON.stringify(payload.bytes));
  print("TX B64=" + payload.b64);

  Shelly.call("LoRa.SendBytes", {
    id: 100,
    data: payload.b64
  }, function (res, err_code, err_msg) {
    if (err_code !== 0) {
      print("LoRa.SendBytes error: " + err_code + " " + err_msg);
      return;
    }

    print("LoRa.SendBytes OK: " + JSON.stringify(res));
  });
}

print("Starting Experiment 04 — Spreading Factor Impact with Fixed Payload");
print("IMPORTANT: Configure the desired SF in Shelly LoRa settings before running.");
print("Fixed records per packet: " + RECORD_COUNT);
print("Fixed TX LEN: " + (4 + RECORD_COUNT * 2) + " bytes");
print("Total packets: " + TOTAL_PACKETS);
print("Send interval ms: " + SEND_INTERVAL_MS);

sendFixedPayload();

sendTimer = Timer.set(SEND_INTERVAL_MS, true, function () {
  sendFixedPayload();
});