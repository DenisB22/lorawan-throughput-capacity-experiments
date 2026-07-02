// ChirpStack payload codec for the thesis LoRaWAN test nodes.
//
// Expected 12-byte payload:
// 0: node_id
// 1-2: packet_counter, big endian
// 3: scenario_id
// 4-11: deterministic filler / optional test bytes

function decodeUplink(input) {
  var bytes = input.bytes;

  if (bytes.length < 4) {
    return {
      errors: ["Payload is too short. Expected at least 4 bytes."]
    };
  }

  var packetCounter = (bytes[1] << 8) | bytes[2];

  return {
    data: {
      node_id: bytes[0],
      packet_counter: packetCounter,
      scenario_id: bytes[3],
      payload_size: bytes.length,
      filler_hex: bytes.slice(4).map(function (b) {
        return ("0" + b.toString(16)).slice(-2);
      }).join("")
    }
  };
}

