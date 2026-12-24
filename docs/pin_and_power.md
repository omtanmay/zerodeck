# ZERO-DECK Pin Allocation, Bus Contract & Power Spec

MCU: `ESP32-S3-WROOM-1-N16R8` (16 MB Flash, 8 MB Octal PSRAM, 3.3 V `VDD_SPI`, 41 pins).

## 1. ESP32-S3-WROOM-1-N16R8 Full Pinout (Zero-Conflict)

| Mod Pin | Name | Net / Function | Bus / Domain | Dir | Notes / Protection |
|---:|---|---|---|---|---|
| 1 | GND | `GND` | Power | — | Star tie to L2 solid GND |
| 2 | 3V3 | `3V3` | Power | PWR | 10 µF + 100 nF local |
| 3 | EN | `MCU_EN` | Reset | IN | 10 kΩ PU + 1 µF to GND + RST SW |
| 4 | GPIO4 | `JOY_R_X` | ADC1_CH3 | AI | TMR right stick X (3.3 V, 100 nF RC) |
| 5 | GPIO5 | `JOY_R_Y` | ADC1_CH4 | AI | TMR right stick Y (3.3 V, 100 nF RC) |
| 6 | GPIO6 | `I2S_BCLK` | I2S0 | OUT | MAX98357A bit clock |
| 7 | GPIO7 | `I2S_LRCK` | I2S0 | OUT | MAX98357A word select |
| 8 | GPIO15 | `SD_CLK` | SDMMC (1-bit) | OUT | 22 Ω series optional; ≤20 MHz safe |
| 9 | GPIO16 | `SD_CMD` | SDMMC (1-bit) | I/O | 10 kΩ PU to `3V3` |
| 10 | GPIO17 | `SD_D0` | SDMMC (1-bit) | I/O | 10 kΩ PU to `3V3` |
| 11 | GPIO18 | `I2S_DOUT` | I2S0 | OUT | MAX98357A data in |
| 12 | GPIO8 | `I2C_SDA` | I2C0 (400 kHz) | I/O | 4.7 kΩ PU to `3V3` |
| 13 | GPIO19 | `USB_D-` | Native USB | I/O | LOCKED; 90 Ω diff pair → USBLC6-2SC6 |
| 14 | GPIO20 | `USB_D+` | Native USB | I/O | LOCKED; 90 Ω diff pair → USBLC6-2SC6 |
| 15 | GPIO3 | `EXP_INT#` | Strapping / IN | IN | `TCA9555` open-drain INT, 10 kΩ PU (`INPUT` only; no output/clk) |
| 16 | GPIO46 | `NC / TP_IO46` | Strapping (IN) | — | Leave NC (int PD=0; ROM log + Download Boot safe) |
| 17 | GPIO9 | `I2C_SCL` | I2C0 (400 kHz) | I/O | 4.7 kΩ PU to `3V3` |
| 18 | GPIO10 | `LCD_CS#` | SPI2 (FSPICS0) | OUT | ST7789 CS; 10 kΩ PU to `3V3` |
| 19 | GPIO11 | `SPI_MOSI` | SPI2 (FSPID) | OUT | Direct to ST7789 + `SN74LVC125A` → 33 Ω → Cart Bus |
| 20 | GPIO12 | `SPI_SCK` | SPI2 (FSPICLK) | OUT | Direct to ST7789 + `SN74LVC125A` → 33 Ω → Cart Bus |
| 21 | GPIO13 | `SPI_MISO` | SPI2 (FSPIQ) | IN | `SN74LVC125A` (tri-stated @ `3V3_SW`=0) ← 33 Ω ← Cart Bus |
| 22 | GPIO14 | `LCD_DC` | GPIO | OUT | ST7789 D/C |
| 23 | GPIO21 | `CART_AUX_IO` | Cart Bus | I/O | 33 Ω series; Hi-Z (`INPUT`) when `3V3_SW` OFF |
| 24 | GPIO47 | `CART_CS_A#` | SPI2 CS | OUT | 33 Ω series; Hi-Z when OFF; 10 kΩ PU on Cart (`3V3_SW`) |
| 25 | GPIO48 | `CART_CS_B#` | SPI2 CS | OUT | 33 Ω series; Hi-Z when OFF; 10 kΩ PU on Cart (`3V3_SW`) |
| 26 | GPIO45 | `NC / TP_IO45` | Strapping | — | Leave NC (int PD=0 keeps `VDD_SPI = 3.3 V`) |
| 27 | GPIO0 | `BTN_BOOT#` | Strapping / IN | IN | BOOT tact SW to GND + 10 kΩ PU (no output/clk) |
| 28 | GPIO35 | `NC (PSRAM)` | Octal PSRAM | — | UNTOUCHED (internal OSPI) |
| 29 | GPIO36 | `NC (PSRAM)` | Octal PSRAM | — | UNTOUCHED (internal OSPI) |
| 30 | GPIO37 | `NC (PSRAM)` | Octal PSRAM | — | UNTOUCHED (internal OSPI) |
| 31 | GPIO38 | `RGB_DATA` | RMT TX | OUT | → `SN74AHCT1G125` (5 V) → 330 Ω → 10× SK6812 MINI-E |
| 32 | GPIO39 | `IR_TX` | RMT TX | OUT | → 100 Ω → `AO3400A` gate → `TSAL6200` (`5V`, `39 Ω` 0.5 W / 1206, ~95 mA pulsed) |
| 33 | GPIO40 | `IR_RX` | RMT RX | IN | `TSOP38238` OUT (active-low demod) |
| 34 | GPIO41 | `CART_TX` | UART1 / TWAI | OUT | Muxable: `UART1_TX` or `TWAI_TX` (33 Ω optional) |
| 35 | GPIO42 | `CART_RX` | UART1 / TWAI | IN | Muxable: `UART1_RX` or `TWAI_RX` |
| 36 | GPIO44 | `CART_IRQ_0` | UART0 RX / IN | IN | Cart IRQ (100 kΩ PD; no ROM output on RXD0) |
| 37 | GPIO43 | `LCD_BL` | UART0 TX / PWM | OUT | LEDC PWM → N-MOSFET gate (10 kΩ PD; harmless 5 ms boot blip) |
| 38 | GPIO2 | `JOY_L_Y` | ADC1_CH1 | AI | TMR left stick Y (3.3 V, 100 nF RC) |
| 39 | GPIO1 | `JOY_L_X` | ADC1_CH0 | AI | TMR left stick X (3.3 V, 100 nF RC) |
| 40 | GND | `GND` | Power | — | Tie to L2 GND plane |
| 41 | GND | `GND` (EP) | Thermal/GND | — | 9+ thermal vias to L2 GND |

- `MAX98357A` `SD_MODE`: `1 MΩ` PU to `3V3` → `(L+R)/2` mono mix (0.16–0.77 V against ~100 kΩ internal PD); speaker `4 Ω 2 W` across `OUTP`/`OUTN` (**never short `OUTN` to `GND`**).
- `TSOP38238` supply filter: `100 Ω` series + `4.7 µF` to `GND` from `3V3` (per Vishay datasheet).
- `SYS_EN` master switch: SPDT slide switch connects `TPS63070`+`TPS61023` `EN` pins to `VSYS` (ON) or `GND` (OFF) w/ `100 kΩ` PD to `GND` (USB charging remains active while OFF).
- `TPS63070` (3.3 V): `Vref = 0.80 V` → `R_top = 316 kΩ` / `R_bot = 100 kΩ` (1%) = **`3.328 V`**; `3× 22 µF X7R` (0805/1206 for DC-bias derating); `0 Ω` jumper on `PS/SYNC` (GND=PSM / VIN=forced PWM).
- `TPS61023` (5.0 V): `Vref = 0.595 V` → `R_top = 750 kΩ` / `R_bot = 100 kΩ` (1%) = **`5.058 V`**; `2× 22 µF X7R` (0805/1206).
- `BQ24074` Power-Path Split & Pin-Tie (`BAT+` vs `VSYS = BQ24074 OUT`):
  - **`BAT+` ONLY:** 1S LiPo cell (`JST-PH` — **verify red/black polarity w/ multimeter!**), `MAX17048` (`VDD`/`CELL`), and `VBAT_MON` 100 kΩ/100 kΩ divider.
  - **`VSYS` (`BQ24074 OUT`):** `TPS63070` (`VIN`), `TPS61023` (`VIN`), `DRV2605L` (`VDD`), and `IR_LED` (fed from `VSYS` directly or `5V` boost — default `5V` via `39 Ω` 0.5 W = `(5.0 − 1.35 V) / 39 Ω ≈ 93.6 mA` pulsed, `0.34 W` peak).
  - **`CE#`** = `GND` (charge enabled); **`SYSOFF`** = `GND` (battery powers `VSYS` unplugged); **`TS`** = `10 kΩ` (1%) to `GND` if no NTC (else 103AT-2 10 kΩ NTC).
  - **`EN2=1, EN1=0`** → `ILIM` resistor mode *(verify TI SLUS810: `EN1=1, EN2=0` is **500 mA USB500**, NOT `ILIM`!)*.
  - **`R_ILIM`** = `1550 / 1.5 A` → **`1.05 kΩ` 1%** (≈1.48 A max input); **`R_ISET`** = `890 / 1.0 A` → **`887 Ω` 1%** (0.5C charge for 2000 mAh; or `1.13 kΩ` → 0.79 A).
  - **`R_ITERM`** = `(0.10 A × 887 Ω) / 0.030` → **`3.01 kΩ` 1%** (≈100 mA; `1.5 kΩ` gives only ~51 mA!); **`R_TMR`** = `22500 s / (10 × 48 s/kΩ)` → **`46.4 kΩ` 1%** (≈6.19 hr; `45.3 kΩ` ≈ 6.04 hr; or float for 6.25 hr default).
  - **`CHG#` / `PGOOD#`**: open-drain status outputs → `VSYS → 1 kΩ → 0603 LED → pin` (zero MCU pins).
- `SD_CD`: optional NC (mount verified by SDMMC CMD0/CMD8).
- USB-C: `CC1` & `CC2` each `5.1 kΩ` to `GND`; `USBLC6-2SC6` directly at receptacle pins.

## 2. I2C0 Address Map & `TCA9555` Expander (`0x20`)

| Device | 7-Bit Addr | Side | Notes |
|---|---:|---|---|
| `TCA9555PWR` | `0x20` | Mainframe | `A2:A0 = 000`; `INT#` → `GPIO3` |
| `PN532` (future Cart C) | `0x24` | Cartridge | Reserved (non-conflicting) |
| `MAX17048G+T10` | `0x36` | Mainframe | 1S LiPo fuel gauge |
| `AT24C02` | `0x50` | Cartridge | Auto-ID EEPROM; isolated via `BSS138DW` gated by `3V3_SW` |
| `DRV2605LDGSR` | `0x5A` | Mainframe | LRA haptic driver (`EN` tied to `3V3` via 10 kΩ PU) |
| `BMI270` | `0x68` | Mainframe | `SDO = GND` (6-axis IMU) |
| `Qwiic` Port | User | Mainframe | Avoid `0x20/0x36/0x50/0x5A/0x68` |

> **NOTE:** Reserve `0x50` solely for `AT24C02`; any future NFC cartridge (e.g. `ST25R3916`, I2C `0x50`) **must** use SPI (`CS_A`).

| `TCA9555` Pin | Net | Dir | Pull | `TCA9555` Pin | Net | Dir | Pull |
|---|---|---|---|---|---|---|---|
| `P0.0` | `KEY_1#` (Choc) | IN | 10 kΩ PU | `P1.0` | `JOY_L_SW#` | IN | 10 kΩ PU |
| `P0.1` | `KEY_2#` (Choc) | IN | 10 kΩ PU | `P1.1` | `JOY_R_SW#` | IN | 10 kΩ PU |
| `P0.2` | `KEY_3#` (Choc) | IN | 10 kΩ PU | `P1.2` | `ENC_SW#` | IN | 10 kΩ PU |
| `P0.3` | `KEY_4#` (Choc) | IN | 10 kΩ PU | `P1.3` | `ENC_A` | IN | 10 kΩ PU |
| `P0.4` | `KEY_5#` (Choc) | IN | 10 kΩ PU | `P1.4` | `ENC_B` | IN | 10 kΩ PU |
| `P0.5` | `KEY_6#` (Choc) | IN | 10 kΩ PU | `P1.5` | `CART_PRESENT#` | IN | 10 kΩ PU (`0`=seated) |
| `P0.6` | `PADDLE_L#` | IN | 10 kΩ PU | `P1.6` | `CART_PWR_EN` | OUT | 10 kΩ PD (OFF @ boot) |
| `P0.7` | `PADDLE_R#` | IN | 10 kΩ PU | `P1.7` | `LCD_RST#` | OUT | 10 kΩ PU |

## 3. 20-Pin Keyed Cartridge Bus (2×10 Shrouded Header, Hot-Swap Safe)

Recommended connector: 2.54 mm or 2.0 mm keyed shrouded IDC box header (e.g. `DC3-20P` / 2.0 mm box 2×10).

| Odd Pin | Signal | Even Pin | Signal | Isolation / Notes |
|---:|---|---:|---|---|
| 1 | `3V3_SW` | 2 | `3V3_SW` | Parallel pins (≤2 A `TPS22918`, C5 TX bursts) |
| 3 | `5V_SW` | 4 | `GND` | `5V_SW` gated by 2nd `TPS22918` |
| 5 | `VBAT_MON` | 6 | `CART_PRESENT#` | `VBAT_MON` = 100 k/100 k divider (0–2.1 V max); `PRESENT#` = 0 Ω to GND on cart |
| 7 | `SPI_SCK` (33 Ω) | 8 | `GND` | Return directly opposite `SCK` |
| 9 | `SPI_MOSI` (33 Ω) | 10 | `SPI_MISO` (33 Ω) | Series damping at Mainframe; flanked by GND (8, 11) |
| 11 | `GND` | 12 | `SPI_CS_A#` (33 Ω) | `10 kΩ` PU to `3V3_SW` on **Cart side** (or behind buffer) |
| 13 | `SPI_CS_B#` (33 Ω) | 14 | `I2C_SDA` | `CS_B#` PU on Cart side; `BSS138DW` I2C gate (`V_G = 3V3_SW`) |
| 15 | `I2C_SCL` | 16 | `GND` | Shields I2C from UART/TWAI |
| 17 | `UART_TX / CAN_TX` | 18 | `UART_RX / CAN_RX` | Muxable to ESP32-S3 `TWAI` via GPIO matrix |
| 19 | `IRQ_0` | 20 | `AUX_IO` | Cart interrupt / control (`DE-RE#`, `BUSY`, `RST`) |

Hot-swap safety rules:
1. Two `TPS22918DBVR` load switches (`3V3→3V3_SW`, `5V→5V_SW`), `CT = 1000 pF` (slew ≈ 580 µs/V, `t_r ≈ 1.9 ms`, limits 47 µF inrush to ~81 mA).
2. Hardware interlock: `TPS22918 EN = CART_PWR_EN AND (NOT CART_PRESENT#)` via `BSS138` clamp → power drops in <10 µs on physical unplug.
3. **SPI back-power fix:** `SN74LVC125APWR` (TSSOP-14, `VCC = 3V3_SW`, `Ioff` partial-power-down rated) buffers `SPI_SCK`, `SPI_MOSI`, and `SPI_MISO` (ch 4 unused or `CS_A#`, tie unused `4A=GND`). `OE#` driven active-low by inverted interlock (`10 kΩ` PU to `3V3_SW`); `SPI_MISO` stays tri-stated whenever `3V3_SW = 0 V`. Move `CART_CS_A#/B#` pull-ups to **Cartridge side** (or behind buffer) & keep `GPIO47/48/41/21` Hi-Z (`INPUT`) when `cartPowered == false`.
4. I2C isolation: `BSS138DW` dual N-MOSFET gates tied to `3V3_SW` prevents `AT24C02` ESD diodes from back-powering `3V3_SW` while OFF.
5. SPI damping: `22–33 Ω` (use `33 Ω`) series resistors on `SCK/MOSI/MISO/CS_A/CS_B` on Mainframe side.
6. **Cart A (RF)**: `Wio-SX1262` (`CS_A`, `DIO1→IRQ_0`, `BUSY→AUX_IO`, `NRST` via onboard 100 k/100 nF POR, internal `DIO2` RF sw + `DIO3` TCXO 1.8 V); **`E07-M1101D` pre-tuned 433 MHz SPI module** (`CS_B`, `SCK/MOSI/MISO`; bare `CC1101RGPR` + LC balun optional).
7. **Cart B (Bus)**: `TJA1051T/3` (`5V_SW` VCC + `3V3_SW` VIO) **or** `SN65HVD230` (`3V3_SW` only) on `CAN_TX/RX`; `MAX3485` (`3V3_SW`, `DE/RE#→AUX_IO`); `TMUX1574` SPDT mux or jumper prevents `CAN_RX` vs `RO` contention.

## 4. Rail Current Budget (Worst-Case Peak)

| Rail | Regulator / Source | Load | Typ (mA) | Peak (mA) | Margin / Notes |
|---|---|---|---:|---:|---|
| `3V3` | `TPS63070` (2 A max, 50 µA Iq) | ESP32-S3-WROOM-1-N16R8 (Wi-Fi/BLE TX) | 110 | 350 | Burst during RF TX |
| `3V3` | 〃 | ST7789 2.4"/2.8" IPS (logic + BL) | 55 | 95 | BL ≈ 40–80 mA PWM |
| `3V3` | 〃 | MicroSD (SDMMC active write) | 25 | 100 | Spike on flash erase |
| `3V3` | 〃 | 2× TMR joysticks + EC11 + TCA9555 | 4 | 8 | Low-power TMR sensors |
| `3V3` | 〃 | BMI270 + MAX17048 + DRV2605L logic | 2 | 4 | <1 mA idle |
| `3V3` | 〃 | `TSOP38238` (logic RX only; `IR_LED` moved to `5V`) | 1 | 2 | `TSAL6200` on `5V` w/ `39 Ω` 0.5 W |
| `3V3` | 〃 | **Subtotal Mainframe `3V3`** | **197** | **559** | — |
| `3V3_SW` | `TPS22918` #1 (from `3V3`, 2 A) | Cart A: Wio-SX1262 (+22 dBm) + E07-M1101D | 25 | 159 | 125 + 34 mA TX |
| `3V3_SW` | 〃 | Cart B: SN65HVD230/TJA VIO + MAX3485 | 25 | 130 | Dominant TX (3.3 V) |
| `3V3_SW` | 〃 | Future Cart margin (reserved) | — | 450 | Headroom for high-draw carts |
| `3V3` Total | `TPS63070` (2000 mA rated) | Mainframe + Cart A worst-case | **222** | **718** | **~2.79× headroom** (2.0× @ 450 mA cart) |
| `5V_SW` | `TPS22918` #2 (from `5V`, 2 A) | Cart B `TJA1051T/3` VCC (dominant) | 5 | 70 | 50 mA typ / 70 max |
| `5V` | `TPS61023` (3.7 A sw lim; ≈1.5 A @ 3.7→5 V) | 10× `SK6812 MINI-E` (crimson `#D90429`) | 60 | 120 | 10 × 12 mA R channel |
| `5V` | 〃 | 10× `SK6812 MINI-E` (full white cap) | — | 360 | Software cap ≤40% |
| `5V` | 〃 | `MAX98357A` (4 Ω spkr, 3 W @ 5 V) | 80 | 650 | Peak audio bursts |
| `5V` | 〃 | `SN74AHCT1G125` + `TSAL6200` (`39 Ω` pulsed) + `5V_SW` | 10 | 165 | 95 mA IR burst + 70 mA Cart B |
| `5V` Total | `TPS61023` (~1.5 A continuous @ 3.3 V in) | LEDs (white) + Audio + IR + Cart B | **150** | **1175** | **~1.28× headroom** |
| `BAT+` | 1S LiPo (3.0–4.2 V) | `MAX17048` + `VBAT_MON` divider (no loads) | 0.05 | 0.05 | Direct cell sense only |
| `VSYS` | `BQ24074 OUT` (DPPM load-share) | `TPS63070` + `TPS61023` + `DRV2605L` LRA | ~280 | ~2200 | Use ≥2000 mAh ≥2C cell |

`VSYS` peak estimate @ 3.3 V low battery (88% efficiency): `(3.3×0.72 + 5.0×1.18)/(0.88×3.3) ≈ 2.85 A` worst-case simultaneous (`#D90429` + typ audio + Cart A ≈ `0.9–1.2 A`). Cap LED brightness `≤80/255`.

## 5. IPC-2152 Trace Widths (1 oz Outer Cu = 35 µm, ΔT = 10 °C, Internal = 0.5 oz)

| Net | Max Current | Outer Min (1 oz) | Recommended |
|---|---:|---:|---|
| `BAT+` / `VSYS` | 2.5–3.0 A | 1.1–1.4 mm | **1.5 mm** (or polygon pour) |
| `5V` / `5V_SW` | 1.2 A | 0.40 mm | **0.60–0.80 mm** |
| `3V3` / `3V3_SW` | 1.1 A | 0.35 mm | **0.60–0.80 mm** |
| `I2S` / `SPI` / `SDMMC` / `I2C` | <50 mA | 0.13 mm | **0.15–0.20 mm** |
| `USB_D+ / D-` | <50 mA | 90 Ω diff | Match stackup (≈0.18 mm W / 0.15 mm S) |
| RF microstrip (`Wio-SX1262` / `CC1101` / `C5`) | — | 50 Ω GCPW | Calculator per JLC stackup |

## 6. 4-Layer Stackup, Antenna Keepouts & Matte Black ENIG Rules

- **Stackup (`JLC04161H-7628`, 1.6 mm FR-4)**:
  - `L1` (Top, 1 oz): MCU, high-speed signals, SPI, USB 90 Ω diff pair, RF GCPW.
  - `L2` (Inner 1, 0.5 oz): **Unbroken solid `GND` plane** (reference for L1; zero splits under SPI/USB/RF).
  - `L3` (Inner 2, 0.5 oz): Power pours (`3V3`, `5V`, `VBAT`).
  - `L4` (Bottom, 1 oz): Low-speed signals, button traces, GND pour + stitching vias (`≤3 mm` spacing along edges/RF).
- **Antenna Keepouts**:
  - `ESP32-S3-WROOM-1`: **≥15 mm** clearance on ALL 4 layers around PCB antenna; overhang edge or mill cutout.
  - `Cart A` (`Wio-SX1262` IN865 / `E07-M1101D` 433 MHz): 50 Ω GCPW to IPEX/SMA; GND via fence ≤λ/20; no metal inserts near antennas.
- **Matte Black Solder Mask + ENIG Rules (JLCPCB)**:
  - **Min solder mask dam (bridge):** **`0.13 mm`** (1 oz Cu) — black pigment blocks UV exposure; verify QFN/VQFN pads (`BQ24074`, `TPS63070`, `BMI270`, `ST25R3916`).
  - **Min track / clearance:** `0.127 mm` (5 mil) general; `0.15 mm` preferred.
  - **Min via:** `0.30 mm` drill / `0.60 mm` annular ring (0.20/0.45 mm only if needed inside QFN).
  - **Solder mask expansion:** `0.00 mm` (1:1 LDI on 4-layer) or `0.05 mm` on 2-layer carts.
  - **ENIG finish:** Ideal for flat QFN/WROOM pads and exposed gold artwork (Geass sigil mask-relief on `F.Mask`/`B.Mask` over solid Cu).
