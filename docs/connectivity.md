# Connectivity

## USB (programming + serial console)

This board has **no UART-to-USB bridge chip**. USB D+/D- go straight from the USB-C connector, through ESD protection, directly into the ESP32-S3's native USB pins (IO19/IO20). That single native-USB peripheral handles both firmware flashing and the `Serial` console — there's no separate "upload" vs "debug" port.

Practical effect: the `Serial.print()` output you're used to seeing on other ESP32 boards only reaches your USB-C cable if your Arduino board profile is configured for it (USB CDC On Boot: Enabled — see [Getting Started](getting-started.md)). The chip's true hardware UART0 exists and works, but its TX/RX pins are only broken out to the J2 header, not to the USB-C port.

## Wi-Fi

Standard 802.11 b/g/n (2.4 GHz only — no 5 GHz radio on this chip), using the external antenna via the U.FL connector rather than a PCB trace antenna. Use the Arduino `WiFi.h` library exactly as you would on any other ESP32-S3 board; [`examples/02_WiFi_Station_Connect`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/02_WiFi_Station_Connect/02_WiFi_Station_Connect.ino) is a minimal connect-and-print-RSSI starting point.

A couple of board-specific things worth knowing:

- **Antenna matters.** Since this module uses an external antenna (not a PCB one), a missing, loose, or disconnected U.FL antenna will tank your range and RSSI noticeably more than you might expect from a XIAO-style board with a built-in antenna. If Wi-Fi seems unexpectedly weak, check the antenna connection first.
- **ADC2 conflict.** If your sketch also reads analog values on IO11-IO20 (ADC2), do that with Wi-Fi off, or expect noisy readings — this is a platform-level ESP32 limitation, not something introduced by this board.

## BLE

Bluetooth 5 (LE), using the standard `BLEDevice`/`BLEServer` Arduino-ESP32 library. [`examples/03_BLE_Advertise`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/03_BLE_Advertise/03_BLE_Advertise.ino) sets up a minimal advertised service with one read/write characteristic — a good starting point for testing BLE range and connectivity with a phone scanner app (e.g. nRF Connect).

Wi-Fi and BLE can run simultaneously on this chip (they share the same radio hardware with time-division coexistence handled by the SoC/driver) — if you're building something that needs both, bring Wi-Fi up first in `setup()`, then initialize BLE.

## I2C

Native I2C pins: **SDA = IO18** (J2 pin 9), **SCL = IO38** (J2 pin 11). Use `Wire.begin(18, 38)` to make sure you're on these pins rather than the Arduino-ESP32 default I2C pin assignment, which may differ. [`examples/06_I2C_Scanner`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/06_I2C_Scanner/06_I2C_Scanner.ino) is a standard address-scanner sketch, handy for confirming a new I2C sensor or breakout is wired correctly before writing real driver code against it.

## SPI

SPI-capable pins are spread across the J2 header (see the [Pinout Reference](pinout.md) — SCK, MOSI, MISO, and CS all have labeled positions). The ESP32-S3's GPIO matrix means you can also remap SPI (or most other peripherals) to different pins via `SPI.begin(sck, miso, mosi, cs)` if the default layout doesn't suit your wiring.

## UART0 (hardware serial, separate from the native-USB console)

**TX = IO43** (J2 pin 13), **RX = IO44** (J2 pin 12). This is a real, independent hardware UART — useful if you want a second serial connection (e.g. to a GPS module, another microcontroller, or an external USB-serial adapter for a secondary console) without disturbing the native-USB `Serial` object. See [`examples/08_UART0_Echo`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/08_UART0_Echo/08_UART0_Echo.ino).

## JTAG (hardware debugging)

Four test pads — **TP5 (MTMS), TP6 (MTDI), TP7 (MTDO), TP8 (MTCK)** — bring out the classic JTAG debug signals, intended for an external JTAG probe (e.g. an ESP-Prog or any FT2232H-based adapter) plus a GND reference. This is a debug-only interface: you'll need OpenOCD (or similar) and a probe, not a firmware sketch, to use it. Most hobbyist use won't need this — it's here mainly for anyone doing deeper firmware debugging than `Serial.print()` can support.

## Buttons & onboard LEDs

| Component | Function |
|---|---|
| SW1 (BOOT) | Hold while tapping RESET to force the chip into download/flash mode manually |
| SW2 (RESET) | Restarts whatever sketch is currently flashed |
| D1 (CHG) | Lit by the charger IC while a battery is actively charging |
| D2 (PGOOD) | Lit by the charger IC whenever a valid USB or solar input is present |
| D5 (user LED, IO2) | Free for your own sketches — see the pinout page for the J2 pin 14 sharing note |
