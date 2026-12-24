# GPIO / Pinout Reference

All pin numbers below are cross-checked directly against the board's schematic (not just the silkscreen) — use these when wiring, not a guess from a generic ESP32-S3 pinout diagram, since a handful of pins on this board are dedicated to on-board functions and aren't freely available.

## Board diagram

![IINOT ESP32-S3 Devboard top-view pinout diagram, showing header J2 on the left and J3 on the right, each pin labeled with its D-number, GPIO number, and bus function or ADC channel, plus BOOT, RESET, PWR, CHR_LED, USER_LED and external antenna callouts](images/board-diagram-top.png)

This is the same diagram the tables below describe in text form — useful as a quick visual lookup, and as the reference to check a schematic or silkscreen revision against.

## Header J2 (left edge, "HEADER-L")

| Pin | Label | Signal / GPIO | Notes |
|---|---|---|---|
| 1 | S+ | SOLAR+ | Solar panel positive input, diode-ORed into the charger alongside USB_5V |
| 2 | D0 | IO12 / ADC2_CH1 | |
| 3 | D1 | IO13 / ADC2_CH2 | |
| 4 | D2 | IO14 / ADC2_CH3 | |
| 5 | D3 | IO21 / SPI_CS | **Default `SS`** - this board's only SPI_CS net. Not ADC-capable (GPIO21 is outside the chip's ADC1/ADC2 range) |
| 6 | D4 | IO47 / TX (alt UART) | Not ADC-capable |
| 7 | D5 | IO48 / RX (alt UART) | Not ADC-capable |
| 8 | D6 | IO8 / SPI_MISO / ADC1_CH7 | **Default `MISO`** — also usable as an analog input (ADC1_CH7) when not doing SPI |
| 9 | D7 | IO18 / I2C_SDA / ADC2_CH7 | Secondary I2C pair - not the `Wire.begin()` default, use `Wire.begin(18, 38)` explicitly. Also ADC2_CH7 |
| 10 | D8 | IO17 / SPI_MISO (alt) / ADC2_CH6 | Secondary SPI pin - use `SPI.begin(sck, 17, mosi, ss)` explicitly. Also ADC2_CH6 |
| 11 | D9 | IO38 / I2C_SCL | Secondary I2C pair - not the `Wire.begin()` default, use `Wire.begin(18, 38)` explicitly. Not ADC-capable |
| 12 | D10 | IO44 / U0RXD | Native UART0 RX — not wired to the USB-C port, only here. Not ADC-capable |
| 13 | D11 | IO43 / U0TXD | Native UART0 TX — not wired to the USB-C port, only here. Not ADC-capable |
| 14 | D12 | IO2 / ADC1_CH1 | Shared net with the onboard user LED D5 — see note below. Also ADC1_CH1, but the LED's pull will affect a reading |
| 15 | D13 | IO1 / ADC1_CH0 | |

## Header J3 (right edge, "HEADER-R")

| Pin | Label | Signal / GPIO | Notes |
|---|---|---|---|
| 16 | D14 | IO4 / ADC1_CH3 | |
| 17 | D15 | IO5 / I2C_SDA (alt) / ADC1_CH4 | **Default `SDA`** - matches Seeed XIAO ESP32-S3's default I2C SDA pin. Also ADC1_CH4 |
| 18 | D16 | IO6 / I2C_SCL (alt) / ADC1_CH5 | **Default `SCL`** - matches Seeed XIAO ESP32-S3's default I2C SCL pin. Also ADC1_CH5 |
| 19 | D17 | IO7 / SPI_SCK (alt) / ADC1_CH6 | **Default `SCK`** - matches Seeed XIAO ESP32-S3's default SPI SCK pin. Also ADC1_CH6 |
| 20 | D18 | IO15 / SPI_SCK / ADC2_CH4 | Secondary SPI pin - use `SPI.begin(15, miso, mosi, ss)` explicitly. Also ADC2_CH4 |
| 21 | D19 | IO16 / SPI_MOSI / ADC2_CH5 | Secondary SPI pin - use `SPI.begin(sck, miso, 16, ss)` explicitly. Also ADC2_CH5 |
| 22 | D20 | IO3 / ADC1_CH2 | **Strapping pin** (JTAG_EN at boot) — see warning below. Also ADC1_CH2 |
| 23 | D21 | IO9 / SPI_MOSI (alt) / ADC1_CH8 | **Default `MOSI`** - matches Seeed XIAO ESP32-S3's default SPI MOSI pin. Also ADC1_CH8 |
| 24 | D22 | IO10 / ADC1_CH9 | |
| 25 | D23 | IO11 / ADC2_CH0 | |
| 26 | 3V3 | VCC3V3 | Regulated 3.3V rail output |
| 27 | GND | Ground | |
| 28 | 5V | USB_5V | USB-C input rail — present only when USB-C is plugged in |
| 29 | GND | Ground | |
| 30 | B+ | BAT+ | Battery-positive terminal, downstream of the charger's power path |

!!! warning "D20 (IO3) is a strapping pin — use with care"
    IO3 selects JTAG enable at boot/reset (one of the chip's strapping pins) and is also broken out to J3 pin 22 as D20. Using D20 as an ordinary GPIO is fine during normal running, but if you attach something that holds it in a specific logic state *through* a reset or power-up (a low-impedance driver, a pull to GND, etc.), you can unintentionally change the chip's boot-time JTAG configuration. Safe for a button, LED, or loosely-driven signal; be more careful if you're driving it hard from another active circuit.

!!! note "Header mapping was deliberately changed once"
    The GPIO-to-header mapping was intentionally remapped once during layout (to reduce via count / routing crossings on the PCB) and was re-verified against the schematic and netlist after that change. If you're working from an older physical board revision, or anything here looks inconsistent with a schematic you have, flag it as a GitHub Issue rather than assuming.

## Reserved / not freely available

| GPIO range | Reserved for | Available on headers? |
|---|---|---|
| GPIO0 | BOOT strapping (SW1 button) | No |
| GPIO3 | JTAG_EN strapping | Yes — J3 pin 22 (D20), but see the strapping-pin warning above |
| GPIO45, 46 | Boot-mode / flash-voltage strapping | No |
| GPIO19, 20 | Native USB D-/D+ | No |
| GPIO26-32 | Internal flash SPI bus | No (module-internal only) |
| GPIO33-37 | Internal octal PSRAM bus (N8R8) | No (module-internal only) |
| GPIO39-42 | JTAG (MTCK/MTDO/MTDI/MTMS) | Only via TP5-TP8 test pads, not J2/J3 |
| GPIO43, 44 | UART0 TX/RX | Yes — J2 pins 13/12 (see table above) |
| GPIO2 | Onboard user LED (D5) | Yes, but shared — see note below |

### Board bottom view (silkscreen + JTAG test pads)

![IINOT ESP32-S3 Devboard bottom-view diagram, showing the board's silkscreen printed with raw IO numbers (IO1-IO48) rather than D-numbers, plus BAT+, GND, 5V, 3V3 and SOLAR+, and the four JTAG test pads along the bottom edge labeled MTCK, MTDO, MTDI and MTMS](images/board-diagram-bottom.png)

The silkscreen prints the raw `IOxx` GPIO number at each header pin, not the D-number used in Arduino sketches — use the header tables above (or the top-view diagram) to translate between the two. The four unlabeled pads along the bottom edge are the JTAG debug pads referenced in the table above: MTCK, MTDO, MTDI, and MTMS, in that left-to-right order.

!!! note "IO2 is shared with the onboard LED"
    IO2 drives the onboard user LED (D5) through a 1k resistor *and* is broken out to J2 pin 14. If you use J2 pin 14 for your own purpose, the onboard LED will reflect whatever you drive that pin to — this is intentional (it doubles as a convenient status LED for whatever you wire there), not a fault, but worth knowing if the LED blinks unexpectedly.

## ADC notes

- IO1-IO10 are on **ADC1**.
- IO11-IO20 are on **ADC2**.
- **ADC2 shares hardware with the Wi-Fi driver.** If you need reliable analog readings on any ADC2 pin (IO12, IO13, IO14 on J2 are the confirmed examples above), do it with Wi-Fi powered off, or expect noisy/unreliable readings while a Wi-Fi connection is active. This is a long-standing ESP32 platform characteristic, not specific to this board.
- **Every header pin in the IO1-IO18 range is ADC-capable, in addition to whatever bus role (SPI/I2C/UART) it's labeled with above.** These aren't competing facts about the same pin - e.g. IO8/D6 is both "SPI_MISO (default)" *and* "ADC1_CH7": the chip's analog mux and the GPIO matrix are independent, so the pin can do either job (just not both at the same instant). The tables above now show both where applicable. IO21 and above (SPI_CS, UART0, alt-UART, I2C_SCL-secondary) are **not** ADC-capable - they fall outside the chip's ADC1/ADC2 GPIO range entirely.

## I2C and SPI defaults

This board breaks out **two** I2C-labeled pin pairs and **two** SPI-labeled pin groups (see the header tables above). Only one of each is wired up as the Arduino core's implicit default (what you get calling `Wire.begin()` or `SPI.begin()` with no pin arguments) — the other pair/group is still fully usable, you just have to pass its pin numbers explicitly.

| Bus | Default (no-argument) pins | Alternate pins (pass explicitly) |
|---|---|---|
| I2C (`Wire`) | SDA=IO5 (D15), SCL=IO6 (D16) | SDA=IO18 (D7), SCL=IO38 (D9) — `Wire.begin(18, 38)` |
| SPI (`SPI`) | SCK=IO7 (D17), MISO=IO8 (D6), MOSI=IO9 (D21), SS=IO21 (D3) | SCK=IO15 (D18), MISO=IO17 (D8), MOSI=IO16 (D19) — `SPI.begin(15, 17, 16, 21)` |

**Why these specific pins were chosen as the default, and not the other pair:** GPIO5/6 (I2C) and GPIO7/8/9 (SPI) are the exact pins Seeed's **XIAO ESP32-S3** uses as its own `Wire`/`SPI` defaults. Since this board already happens to break out those same GPIOs, setting them as the default here means a sketch written for a XIAO (or most other ESP32-S3 dev boards that follow that same community convention) that calls `Wire.begin()` / `SPI.begin()` with no arguments will behave identically on this board without any changes — no renumbering, no guessing which pin pair to pass in. The GPIO matrix means any GPIO can still be used for any peripheral regardless of this default — it only affects what happens when a sketch doesn't specify pins.

Note this is a different question from "matching the WROOM-1U module's chip-level IO_MUX defaults": the chip only has a true hardware default for UART0 (IO43/44 — already this board's default UART0 pins) and UART1 (IO17/18) and SPI/FSPI (IO10/11/12/13) — it has **no** chip-level default for I2C at all (I2C is always fully GPIO-matrix-routed, on every ESP32-S3 board). The chip's true SPI default (GPIO10-13) can't be reused here even if we wanted an exact chip-default match, because this board already wires those four GPIOs to the ADC breakout (D22, D23, D0, D1) instead — there's no way for one physical pin to serve both roles. XIAO's own pin choices were used as the practical target instead, since that's what actually determines whether real-world sketches port over unmodified.

## Known schematic documentation issues (fix before next revision)

These do **not** affect the pin assignments in this repo's board definition — the GPIO-to-header mapping above was verified directly against the J2/J3 header component's own pin designators, which are correct. These are separate, purely cosmetic text labels *inside the schematic itself* (the compound `IOx/Dy/Az/FUNCTION` net-name text printed near each wire) that drifted out of sync with the header designators, most likely left over from an earlier, abandoned D0–D10 numbering draft. Worth fixing in the schematic source so anyone reading the schematic directly (not just this repo) sees consistent numbers.

**1. Stale D-number in the net label text (9 pins)** — the header's own pin designator is correct in every case; only the separate net-label text string needs correcting:

| GPIO | Correct D-number (header designator) | Net-label text currently reads | Should read |
|---|---|---|---|
| IO1 | D13 | D0 | D13 |
| IO2 | D12 | D2 | D12 |
| IO3 | D20 | D2 | D20 |
| IO4 | D14 | D3 | D14 |
| IO5 | D15 | D4 | D15 |
| IO6 | D16 | D5 | D16 |
| IO7 | D17 | D8 | D17 |
| IO8 | D6 | D9 | D6 |
| IO9 | D21 | D10 | D21 |

**2. Wrong ADC channel number in the net label text (5 pins)** — the schematic's `ADCx_AINy` label doesn't match the ESP32-S3's real ADC channel numbering (verified against Espressif's ESP-IDF ADC docs):

| GPIO | Header D-number | Schematic currently reads | Real ADC channel |
|---|---|---|---|
| IO10 | D22 | ADC1_AIN0 | ADC1_CH9 |
| IO11 | D23 | ADC2_AIN1 | ADC2_CH0 |
| IO12 | D0 | ADC2_AIN2 | ADC2_CH1 |
| IO13 | D1 | ADC2_AIN3 | ADC2_CH2 |
| IO14 | D2 | ADC2_AINB4 | ADC2_CH3 |

(IO1/IO2's existing "A0"/"A1" labels already happen to match the real ADC1_CH0/ADC1_CH1 — no change needed there.)

**Not a bug, no change needed:** IO47/IO48 being labeled the "alternate UART TX/RX" (instead of the WROOM-1U's IO_MUX UART1 default of IO17/18) is intentional, not an error — the ESP32-S3's UART peripherals can be routed to any GPIO via the GPIO matrix, and IO17/18 are already committed to other roles on this board (SPI MISO-alt and I2C SDA-alt) anyway, so they were never available for UART1 in the first place.

A ready-to-use corrected reference diagram (all 30 header positions, with every label above already corrected, plus a visual flag for which bus pins are the software default vs. the secondary/alt pair) is included below and as `docs/images/pinmap_corrected.png`:

![Corrected pin map](images/pinmap_corrected.png)
