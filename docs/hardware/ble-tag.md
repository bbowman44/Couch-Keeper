# BLE Collar Tag

## Choosing the tag
Requirements (see [parts-list.md](parts-list.md) for the models):
- iBeacon and/or Eddystone advertising with a **fixed** UUID/major/minor or a **static MAC address**
- **Configurable advertising interval and TX power** (in the vendor's phone app)
- **IP67** or better (drool, rain, baths)
- Replaceable coin cell; Eddystone-TLM battery reporting is a plus
- **Not** AirTag, Tile or Samsung SmartTag. Their addresses rotate and their payloads are encrypted, so we can't identify them reliably.

## Configuring the tag
| Setting | Starting value | Why |
|---|---|---|
| Advertising interval | 500 ms | Fast enough to react within ~2 s and still get long battery life |
| TX power | 0 dBm, then tune down | Lower power makes the RSSI "zone" tighter |
| Frames | iBeacon (+ TLM if available) | Filter on UUID/major/minor; read battery level from TLM |
| Motion-only advertising | **Off** at first | A sleeping dog doesn't move. Re-evaluate later for battery life |

Write down the UUID/major/minor in `CHECKPOINTS.md` (it isn't secret, but keep it out of code: use Kconfig).

## Mounting
Use a silicone holder or zip-tie it flat to the collar, **on the side opposite the buckle**. Tag orientation changes RSSI, so mount it the same way every time.

## ESP32 side (NimBLE)
- Observer role, passive scan, duplicate filtering **off** (we want every packet for RSSI).
- Scan interval and window start at about 100 ms / 50 ms. With Wi-Fi active, coexistence time-slices the radio, so expect fewer packets.
- `esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT)` frees RAM, since we only use BLE.

## RSSI processing
1. Raw RSSI per advertisement (dBm)
2. Median of the last 5 readings (removes spikes)
3. EMA, α ≈ 0.3 (smooths)
4. **Hysteresis:** "near" when ≥ `rssi_in`, "not near" when ≤ `rssi_out` (`rssi_out` < `rssi_in`, about 6 dB apart)
5. **Absent** if no packet for 5 s

## Calibration procedure (v0.5.0)
Put the device in calibration mode (a menuconfig flag, later `cmd/calibrate` over MQTT). It streams filtered RSSI to the log. Record ~30 s at each position:

| Position | Filtered RSSI (dBm) |
|---|---|
| Dog on chaise (C1) | |
| Dog on section A | |
| Dog on section B | |
| Dog on floor beside couch | |
| 1 m from couch | |
| 2 m from couch | |
| Across the room | |
| Other room | |

Then set `rssi_in` just below the weakest "on the couch" reading and `rssi_out` about 6 dB lower. The mmWave radar zones make up for the overlap between "on the couch" and "beside it".

## Battery
- Budget for at least a year at a 500 ms interval (check the vendor's battery estimate).
- `tag_battery_low` (from TLM) and `tag_missing` (not seen for 24 h) arrive as MQTT events and a quiet daytime chime.
