# ZERO-DECK Design-Ship Pre-Flight Checklist

## KiCad Schematic & ERC
- [ ] `ESP32-S3-WROOM-1-N16R8`: `GPIO35/36/37` left strictly NC (Octal PSRAM).
- [ ] `GPIO19/20` routed only to USB-C `D-/D+` via `USBLC6-2SC6` (`90 Ω` diff pair).
- [ ] Strapping pins `GPIO0`, `GPIO3`, `GPIO45`, `GPIO46`: zero driven outputs or clocks (`GPIO45/46` NC).
- [ ] All 4 TMR joystick analog axes on **ADC1** (`GPIO1, 2, 4, 5`) with 100 nF RC filter to GND.
- [ ] USB-C `CC1` and `CC2` each have **separate** `5.1 kΩ` pull-downs to GND (never tied together).
- [ ] `TPS22918` x2 (`3V3_SW`, `5V_SW`): `CT = 1000 pF` (≥25 V), `EN` HW-interlocked with `CART_PRESENT#`.
- [ ] `BSS138DW` dual N-MOSFET isolates Cartridge `SDA/SCL` (gates tied to `3V3_SW`) to block back-power.
- [ ] Cartridge Bus `SCK/MOSI/MISO/CS_A/CS_B` have `22–33 Ω` series damping resistors on Mainframe.
- [ ] `SK6812 MINI-E` data driven via `SN74AHCT1G125` (`VCC = 5 V`, `OE# = GND`) + `330 Ω` series resistor.
- [ ] `MAX98357A` `SD_MODE`: `1 MΩ` PU to `3V3` for `(L+R)/2` mono mix.
- [ ] `Cart B`: `CAN_RX` and `MAX3485 RO` isolated by `TMUX1574` or jumper (no bus contention).
- [ ] `BQ24074 OUT=VSYS` split verified: ONLY LiPo, `MAX17048`, `VBAT_MON` on `BAT+`; `TPS63070`, `TPS61023`, `DRV2605L` on `VSYS`.
- [ ] `BQ24074` pin-ties verified: `CE#=GND`, `TS=10kΩ` to GND (if no NTC), **`EN2=1/EN1=0` for `ILIM`** (NOT `EN1=1/EN2=0`), `R_ILIM`/`R_ISET`/`R_ITERM`/`R_TMR` sized.
- [ ] `SN74LVC125APWR` SPI isolator (`VCC=3V3_SW`, `Ioff`) buffers `SCK/MOSI/MISO`; `OE#` tied to inverted interlock + `10kΩ` PU to `3V3_SW`; `CART_CS_A#/B#` PUs on Cart side.
- [ ] `TSAL6200` IR LED resistor is **`39 Ω` 0.5 W (1206)** from `5V` via `AO3400A` (~94 mA pulsed, 0.34 W peak).
- [ ] `Cart A`: `Wio-SX1262` `DIO2` internal RF sw, `DIO3` TCXO 1.8 V, 50 Ω IPEX; `E07-M1101D` 433 MHz footprint, pin order (1–8), and antenna clearance verified.
- [ ] Zero unresolved KiCad ERC errors (`PWR_FLAG` placed on `VBAT`, `GND`, `3V3`, `5V`).

## KiCad PCB, DRC & Matte Black ENIG Artwork
- [ ] Mainframe: 4-layer (`JLC04161H-7628`), `≤100 × 100 mm`, solid unbroken `L2 GND` plane.
- [ ] Cartridges (A & B): 2-layer, `≤55 × 45 mm`, matching 20-pin keyed connector & slide-rail notch.
- [ ] **Matte Black solder mask dam ≥ `0.13 mm`** (1 oz Cu) checked on all QFNs (`BQ24074`, `TPS63070`, `BMI270`, `CC1101`).
- [ ] `ESP32-S3-WROOM-1` PCB antenna: **≥15 mm keepout** on all 4 layers (no copper/vias/traces).
- [ ] Geass sigil / Zero accents: vector polygon on `F.Cu`/`B.Cu` + matching `F.Mask`/`B.Mask` relief for **ENIG gold** (no floating islands near RF antennas or crossing SMPS/diff pairs; ≥0.3 mm mask clearance from adjacent pads).
- [ ] `SK6812 MINI-E` & Kailh Choc hot-swap sockets oriented on **correct layer** (reverse-mount cutouts milled on `Edge.Cuts`).
- [ ] Thermal pad vias (`0.3 mm` drill) under `ESP32-S3` EP, `BQ24074`, `TPS63070`, `MAX98357A`.
- [ ] KiCad DRC: 0 errors, 0 unconnected nets, Gerber + drill + BOM + CPL exported & inspected in viewer.

## Footprint & Component Verification
- [ ] TMR stick footprint verified with calipers/seller drawing (mount legs, shaft center, 3.3 V VCC/GND/VRx/VRy/SW pad order).
- [ ] `DC3-20P` / 2.0 mm shrouded header pin-1 & keying notch matched identically between Mainframe & Carts A–D.
- [ ] `MicroSD` `TF-01A` card overhang & push-push eject travel clear of enclosure wall.
- [ ] `USB-C` receptacle edge overhang `0.5–1.0 mm` into enclosure recess (cable plug shoulder clears shell).
- [ ] `EC11` shaft D-cut orientation & height match custom knob.
- [ ] `2.4"/2.8" ST7789` FPC/header pinout + active viewing area center verified against bezel.

## Fusion 360 CAD & Ender 3 V3 KE Tolerances (PETG / PLA+)
- [ ] PCB pocket clearance: **`0.40 mm`** per side around all edges (`+0.80 mm` total W/H).
- [ ] M3 heat-set insert bore (CNC Kitchen / Ruthex M3×5.7): **`4.25 mm`** (PETG) / **`4.20 mm`** (PLA+), blind depth ≥`6.7 mm`, wall ≥`1.6 mm`.
- [ ] **No brass inserts / screws** within `15 mm` of `ESP32-S3` antenna or `Cart A` RF antennas.
- [ ] M3 screw clearance hole: `3.4 mm`; counterbore `Ø6.0 mm × 3.2 mm`.
- [ ] TMR thumbstick gimbal cutout: `Ø22–24 mm` skirt / cone clearance `≥±30°` full throw without rubbing.
- [ ] Kailh Choc V1 plate cutout: **`13.8 × 13.8 mm`**, plate thickness **`1.2 mm`** (`18 × 17 mm` pitch).
- [ ] Cartridge slide-rail clearance: **`0.30–0.40 mm`** per side + tapered lead-in chamfer (`1.0 mm × 45°`) + latch nub.
- [ ] Smoked acrylic visor recess (2.0 mm PMMA): **`+0.30 mm` XY clearance**, lip step depth **`2.1 mm`** for flush fit + adhesive strip shelf.
- [ ] Speaker acoustic grille openings + rear paddle hinge flex gap (`0.5 mm`) verified.
- [ ] Internal LiPo bay sized for **swelling margin** (`+1.5 mm` thickness) with zero sharp screw tips pointing at cell.

## Hack Club Fabricate / Forge Repo Requirements
- [ ] `README.md` (manual, human-written): overview, features, photos/renders, build notes.
- [ ] `JOURNAL.md` (manual, human-written): dated logs, hours, schematic/CAD milestones.
- [ ] KiCad project (`.kicad_pro/.sch/.pcb`), exported Gerbers `.zip`, BOM, and CPL files committed.
- [ ] CAD source file committed: **`.f3d`** (Fusion 360 archive) **+ `.step`** full assembly export + `.stl`/`.3mf` print plates.
- [ ] BOM includes **live clickable product/quote URLs** (replace all `[VERIFY_LIVE_URL: ...]`), **live JLCPCB ENIG checkout quote**, consolidated LCSC+JLCPCB shipping, and prorated Ender 3 V3 KE filament.
- [x] `Firmware/` passes **`pio run`** clean compile on `esp32-s3-devkitc-1` (`[SUCCESS]`, RAM `7.7%`, Flash `5.3%`); confirm repo has no copyrighted binary dumps/secrets.
