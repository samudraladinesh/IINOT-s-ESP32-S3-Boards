# Board Overview

The IINOT ESP32-S3 Solar Powered Devboard is a custom carrier board built around the **ESP32-S3-WROOM-1U-N8R8** module. It's designed to functionally extend the Seeed XIAO ESP32-S3 form factor with on-board solar + USB-C charging and a battery power path, while keeping the same expansion-header philosophy: a broad, labeled GPIO header pair along both edges rather than a fixed, locked-down pinout.

If you've used a XIAO ESP32-S3 before, most of what you know carries over directly — same module, same native-USB-only architecture, same GPIO numbering convention. The differences are the power subsystem (USB-C/solar/battery with hardware charge management instead of a simple USB-only 3.3V regulator) and the larger expansion headers.

## Key specs

| Item | Spec |
|---|---|
| MCU module | ESP32-S3-WROOM-1U-N8R8 (Xtensa dual-core LX7, Wi-Fi 4 + BLE 5, external U.FL antenna) |
| Flash | 8 MB Quad-SPI (integrated in module) |
| PSRAM | 8 MB Octal PSRAM (integrated in module) |
| USB | Native USB only — no UART-to-USB bridge chip on board |
| Charging IC | TI BQ24075 — single-cell Li-ion linear charger with USB/solar power-path management |
| Buck regulator | TI TPS62842 — steps BQ24075's system rail down to a regulated 3.3V |
| Power inputs | USB-C (5V), solar panel input (diode-ORed with USB), single-cell Li-ion/LiPo battery |
| Recommended battery capacity | Up to ~800 mAh (per board design annotation; confirm against your specific cell's charge-current tolerance before relying on this as a hard limit) |
| Antenna | External 2.4 GHz antenna via U.FL connector (the "U" in WROOM-1U) |
| Expansion headers | J2 (15-pin) + J3 (15-pin), XIAO-style GPIO breakout, both edges |
| Debug | 4 exposed JTAG test pads (TP5-TP8) for an external probe |
| User I/O | 1 user LED (D5), 2 buttons (BOOT / RESET), 2 charge-status LEDs (PGOOD, CHG) |

## Board diagram

![IINOT ESP32-S3 Devboard top-view pinout diagram, showing header J2 on the left and J3 on the right, each pin labeled with its D-number, GPIO number, and bus function or ADC channel](images/board-diagram-top.png)

See the full [Pinout Reference](pinout.md) for the header tables this diagram summarizes, plus the board's bottom-view silkscreen diagram.

## Board blocks, at a glance

- **J1** — USB-C connector. Carries USB_5V, D+/D- (through ESD protection and into the module's native USB pins), and the CC1/CC2 configuration channel.
- **U2 (BQ24075)** — charges the battery from either USB_5V or the solar input (whichever is present, diode-ORed), and provides a regulated system output (`VCC_BQ`) downstream regardless of which source is active.
- **U3 (TPS62842)** — bucks `VCC_BQ` down to the board's regulated 3.3V rail (`VCC3V3`) that powers the MCU and peripherals.
- **U4 (USBLC6-2SC6)** — ESD protection on the USB D+/D- lines before they reach the module.
- **J2 / J3** — the GPIO expansion headers; see the [Pinout Reference](pinout.md) for the full signal list.
- **SW1 / SW2** — BOOT and RESET buttons for manual bootloader entry and reset.
- **D1 / D2** — CHG and PGOOD status LEDs, driven directly by the BQ24075.
- **D5** — a general-purpose user LED on IO2, free for your own sketches to use.
- **TP5-TP8** — JTAG test pads (MTMS/MTDI/MTDO/MTCK) for hardware debugging.

Continue to [Getting Started](getting-started.md) to get your Arduino IDE set up correctly for this board — there's one board-profile setting that's easy to miss and will leave you with a working upload but no serial output if skipped.
