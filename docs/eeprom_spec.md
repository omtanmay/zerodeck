# ZERO-DECK Cartridge EEPROM Spec (`AT24C02`, 256 Bytes)

- **Device:** `AT24C02` (2 Kbit = 256 × 8-bit), I2C 7-bit address **`0x50`** (`A2:A1:A0 = 000`), `WP` → `GND` (or jumper to `3V3_SW` to lock).
- **Endianness:** Little-endian (`<`).
- **Integrity:** CRC-8/SMBUS (`poly = 0x07`, `init = 0x00`, `refin = false`, `refout = false`, `xorout = 0x00`) over bytes `0x00..0xFE`, stored at `0xFF`.
- **Page size:** 8 bytes (write in 8-byte pages w/ ≥5 ms delay). Read in 32-byte chunks over Arduino `Wire`.

## 1. Binary Layout (256 Bytes Total)

| Offset | Size | Field | Type | Value / Description |
|---:|---:|---|---|---|
| `0x00` | 4 | `magic` | `char[4]` | ASCII `"ZERO"` (`0x5A 0x45 0x52 0x4F`) |
| `0x04` | 1 | `spec_ver` | `uint8` | Struct version (`0x01`) |
| `0x05` | 1 | `hw_rev` | `uint8` | PCB revision (`0x10` = v1.0, upper nibble major) |
| `0x06` | 1 | `module_id` | `uint8` | See Module ID table below |
| `0x07` | 1 | `bus_flags` | `uint8` | Bus mux & electrical flags (see §2) |
| `0x08` | 2 | `max_3v3_ma` | `uint16` | Peak `3V3_SW` draw in mA |
| `0x0A` | 2 | `max_5v_ma` | `uint16` | Peak `5V_SW` draw in mA |
| `0x0C` | 4 | `capability_flags` | `uint32` | Protocol / capability bitmask (see §2) |
| `0x10` | 2 | `rf_freq_mhz` | `uint16` | Primary tuned band (`866`, `433`, `13`, `2400`, `0`) |
| `0x12` | 1 | `i2c_addr_alt` | `uint8` | Secondary cart I2C addr (`0x24` PN532, else `0x00`) |
| `0x13` | 1 | `cs_map` | `uint8` | Bits `3:0`=CS_A dev, `7:4`=CS_B dev (`0`=none) |
| `0x14` | 20 | `name` | `char[20]` | Null-padded ASCII display name (e.g. `"CART-A RF IN865"`) |
| `0x28` | 8 | `serial` | `uint8[8]` | Unique board serial / batch ID |
| `0x30` | 207 | `reserved` | `uint8[207]` | Zero-filled (`0x00`); future Blockly descriptor / cal |
| `0xFF` | 1 | `crc8` | `uint8` | CRC-8/SMBUS of bytes `0x00..0xFE` |

## 2. Enums & Bitmasks

### `module_id`
| ID | Cartridge | Description |
|---:|---|---|
| `0x00` | Unknown / Blank | Unprogrammed AT24C02 |
| `0x01` | `Cart A` | Long-Range RF (`Wio-SX1262` IN865 + `CC1101` 433 MHz) |
| `0x02` | `Cart B` | Vehicle/Robot Bus (`CAN` + `RS-485`) |
| `0x03` | Reserved (future) | e.g. NFC/RFID (must use SPI, not `0x50`) |
| `0x04` | Reserved (future) | e.g. Dual-band wireless co-processor |
| `0xFE` | Dev / Proto | User breadboard cartridge |

### `bus_flags` (`uint8`)
| Bit | Mask | Name | Meaning |
|---:|---:|---|---|
| 0 | `0x01` | `USE_SPI` | Uses `SPI_SCK/MOSI/MISO` |
| 1 | `0x02` | `USE_I2C_DEV` | Extra I2C device besides `0x50` |
| 2 | `0x04` | `USE_UART` | Uses `UART_TX/RX` as `UART1` |
| 3 | `0x08` | `USE_TWAI` | Mux `GPIO41/42` to native ESP32-S3 `TWAI` (CAN) |
| 4 | `0x10` | `NEED_5V_SW` | Requires `5V_SW` rail enabled |
| 5 | `0x20` | `USE_IRQ_0` | Drives `IRQ_0` (`GPIO44`) |
| 6 | `0x40` | `USE_AUX_IO` | Uses `AUX_IO` (`GPIO21`) |
| 7 | `0x80` | `HOST_FLASH` | Supports co-processor passthrough flash |

### `capability_flags` (`uint32`)
| Bit | Mask | Capability | Bit | Mask | Capability |
|---:|---:|---|---:|---:|---|
| 0 | `0x0001` | LoRa (SX1262) | 6 | `0x0040` | Wi-Fi 6 (2.4 GHz) |
| 1 | `0x0002` | Sub-GHz (CC1101) | 7 | `0x0080` | Wi-Fi 6 (5 GHz) |
| 2 | `0x0004` | CAN 2.0B / TWAI | 8 | `0x0100` | BLE 5.0 |
| 3 | `0x0008` | RS-485 Half-Duplex | 9 | `0x0200` | Thread / Zigbee (802.15.4) |
| 4 | `0x0010` | NFC-A/B/F/V (13.56 MHz) | 10 | `0x0400` | Telemetry Logging |
| 5 | `0x0020` | FSK / OOK Raw RF | 31:11 | — | Reserved (`0`) |

## 3. Pre-Allocated Cartridge Header Values

| Cart | `module_id` | `bus_flags` | `max_3v3_ma` | `max_5v_ma` | `capability_flags` | `rf_freq_mhz` | `cs_map` |
|---|---|---|---:|---:|---|---:|---|
| Cart A (RF) | `0x01` | `0x61` (SPI+IRQ+AUX) | `160` | `0` | `0x0023` | `866` | `0x21` (A=SX1262, B=CC1101) |
| Cart B (Bus) | `0x02` | `0x58` (TWAI+5V+AUX) | `130` | `70` | `0x000C` | `0` | `0x00` |

## 4. Discovery Sequence (Boot / Hot-Plug)
1. Detect `CART_PRESENT# == 0` (`TCA9555 P1.5`), debounce `50 ms`.
2. Set `CART_PWR_EN = 1` (`TCA9555 P1.6`) → wait `10 ms` for `TPS22918` ramp (`t_r ≈ 1.9 ms`) + `BSS138DW` I2C gate.
3. Read `0x00..0xFF` from `0x50`; verify `magic == "ZERO"`, `spec_ver == 0x01`, `crc8(buf, 255) == buf[255]`.
4. Apply `bus_flags` (`TWAI` vs `UART1`, `SPI CS_A/B`, disable `5V_SW` if future independent switch).
5. On `CART_PRESENT# == 1`, HW interlock cuts `TPS22918` immediately; firmware sets `CART_PWR_EN = 0` & tri-states cart pins.
