// Experiment 03 — Payload Size Impact on LoRa Airtime
// Purpose:
// Send controlled LoRa batches with different payload sizes without modifying the main sender script.
//
// Recommended procedure:
// 1. Stop the normal/mock sender script to avoid overlapping transmissions.
// 2. Start this script.
// 3. Observe:
//    - Shelly logs: records_count, TX LEN, TX HEX, TX B64
//    - Shelly LoRa statistics: Air time before/after
//    - SDR++ waterfall at 868 MHz
//    - LoRa receiver logs, if available

let DEVICE_ID = 1;
let CUSTOM_EPOCH_UNIX = 1767225600; // 2026-01-01 00:00:00 UTC

// Payload sizes are controlled through the number of records.
// TX LEN = 4 bytes header + 2 bytes per record.
let TEST_RECORD_COUNTS = [1, 5, 10, 20, 30];

// Number of times each payload size is transmitted.
// Keep this low for the first run.
let REPEATS_PER_SIZE = 1;

// Delay between transmissions.
// Keep enough spacing to clearly see separate bursts in SDR++ waterfall.
let SEND_INTERVAL_MS = 15000;

// Optional synthetic power value range used to generate packed records.
let MIN_POWER_W = 50;
let MAX_POWER_W = 3500;

let testIndex = 0;
let repeatIndex = 0;
let sendTimer = null;
let packetCounter = 0;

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
  // relativeSlot: 0..31, encoded in the upper 5 bits
  let relativeSlot = recordIndex % 32;

  // powerCode: 0..2047, representing power/2 W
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

function sendTestPacket() {
  if (testIndex >= TEST_RECORD_COUNTS.length) {
    print("Experiment completed.");
    if (sendTimer !== null) {
      Timer.clear(sendTimer);
      sendTimer = null;
    }
    return;
  }

  let recordCount = TEST_RECORD_COUNTS[testIndex];
  let payload = buildPayload(recordCount);
  packetCounter++;

  print("--------------------------------------------------");
  print("Experiment 03 packet_id=" + packetCounter);
  print("Payload size test");
  print("Records=" + recordCount);
  print("Expected TX LEN=" + (4 + recordCount * 2));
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

  repeatIndex++;

  if (repeatIndex >= REPEATS_PER_SIZE) {
    repeatIndex = 0;
    testIndex++;
  }

  if (testIndex >= TEST_RECORD_COUNTS.length) {
    print("All payload size tests scheduled. Waiting for final transmission callback if any.");
  }
}

print("Starting Experiment 03 — Payload Size Impact on LoRa Airtime");
print("Test record counts: " + JSON.stringify(TEST_RECORD_COUNTS));
print("Repeats per size: " + REPEATS_PER_SIZE);
print("Send interval ms: " + SEND_INTERVAL_MS);
print("Formula: TX LEN = 4 + records * 2");

sendTestPacket();

sendTimer = Timer.set(SEND_INTERVAL_MS, true, function () {
  sendTestPacket();
});