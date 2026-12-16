# GPIO / Pinout Reference

All pin numbers below are cross-checked directly against the board's schematic (not just the silkscreen) — use these when wiring, not a guess from a generic ESP32-S3 pinout diagram, since a handful of pins on this board are dedicated to on-board functions and aren't freely available.

## Header J2 (left edge, "HEADER-L")

| Pin | Label | Signal / GPIO | Notes |
|---|---|---|---|
| 1 | S+ | SOLAR+ | Solar panel positive input, diode-ORed into the charger alongside USB_5V |
| 2 | D0 | IO12 / ADC2_CH1 | |
| 3 | D1 | IO13 / ADC2_CH2 | |
| 4 | D2 | IO14 / ADC2_CH3 | |
| 5 | D3 | IO21 / SPI_CS | |
| 6 | D4 | IO47 / TX (alt UART) | |
| 7 | D5 | IO48 / RX (alt UART) | |
| 8 | D6 | IO8 / SPI_MISO | |
| 9 | D7 | IO18 / I2C_SDA | |
| 10 | D8 | IO17 / SPI_MISO | |
| 11 | D9 | IO38 / I2C_SCL | |
| 12 | D10 | IO44 / U0RXD | Native UART0 RX — not wired to the USB-C port, only here |
| 13 | D11 | IO43 / U0TXD | Native UART0 TX — not wired to the USB-C port, only here |
| 14 | D12 | IO2 | Shared net with the onboard user LED D5 — see note below |
| 15 | D13 | IO1 / ADC1_CH0 | |

## Header J3 (right edge, "HEADER-R")

| Pin | Label | Signal / GPIO | Notes |
|---|---|---|---|
| 16 | D14 | IO4 | |
| 17 | D15 | IO5 / I2C_SDA (alt) | |
| 18 | D16 | IO6 / I2C_SCL (alt) | |
| 19 | D17 | IO7 / SPI_SCK (alt) | |
| 20 | D18 | IO15 / SPI_SCK | |
| 21 | D19 | IO16 / SPI_MOSI | |
| 22 | D20 | IO3 | **Strapping pin** (JTAG_EN at boot) — see warning below |
| 23 | D21 | IO9 / SPI_MOSI (alt) | |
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

!!! note "IO2 is shared with the onboard LED"
    IO2 drives the onboard user LED (D5) through a 1k resistor *and* is broken out to J2 pin 14. If you use J2 pin 14 for your own purpose, the onboard LED will reflect whatever you drive that pin to — this is intentional (it doubles as a convenient status LED for whatever you wire there), not a fault, but worth knowing if the LED blinks unexpectedly.

## ADC notes

- IO1-IO10 are on **ADC1**.
- IO11-IO20 are on **ADC2**.
- **ADC2 shares hardware with the Wi-Fi driver.** If you need reliable analog readings on any ADC2 pin (IO12, IO13, IO14 on J2 are the confirmed examples above), do it with Wi-Fi powered off, or expect noisy/unreliable readings while a Wi-Fi connection is active. This is a long-standing ESP32 platform characteristic, not specific to this board.

## I2C and SPI defaults

The header tables above list the pins carrying the native I2C (SDA=IO18, SCL=IO38) and SPI (SCK/MISO/MOSI/CS spread across J2/J3) bus signals from the module. You can still use `Wire.begin(sda, scl)` / `SPI.begin(...)` with different pin arguments if you'd rather bit-bang or remap — the ESP32-S3's GPIO matrix allows most peripherals to be routed to most pins — but the table above is where the silkscreen-labeled bus signals land by default.
