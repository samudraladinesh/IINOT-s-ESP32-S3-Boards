# IINOT ESP32-S3 Solar Powered Devboard

A custom carrier board for the ESP32-S3-WROOM-1U-N8R8 module, with on-board USB-C and solar charging, battery power path, and a XIAO-style GPIO expansion header pair. Built to be hand-assembled, hacked on, and extended.

**Full documentation (board overview, pinout, connectivity, power, test packages, examples): see [`/docs`](docs/index.md) or the published site at `https://samudraladinesh.github.io/IINOT-s-ESP32-S3-Boards/`.**

## Quick links

- [Board Overview](docs/index.md)
- [GPIO / Pinout Reference](docs/pinout.md)
- [Getting Started (Arduino IDE setup)](docs/getting-started.md)
- [Connectivity (USB, Wi-Fi, BLE, I2C, SPI, UART, JTAG)](docs/connectivity.md)
- [Power & Charging](docs/power.md)
- [Test Packages](docs/testing.md)
- [Example Sketches](examples/)
- [Board Definition (Arduino board profile install)](boards/iinot_esp32s3/INSTALL.md)
- [IINOT_BoardGuard library](libraries/IINOT_BoardGuard/)
- [Contributing](CONTRIBUTING.md)

## Repo layout

- `docs/` — the hobbyist wiki (published via GitHub Pages / MkDocs).
- `examples/` — 8 standalone, buildable Arduino sketches, one per interface.
- `boards/iinot_esp32s3/` — a real Arduino board definition for this
  hardware (`boards.local.txt` + a `variants/iinot_esp32s3/pins_arduino.h`
  with `D0`–`D23` aliases). Installing it adds "IINOT ESP32-S3 Devboard
  (N8R8)" to Tools > Board with the correct USB/flash/PSRAM settings
  already defaulted — see its `INSTALL.md`.
- `libraries/IINOT_BoardGuard/` — a small companion Arduino library that
  fails the build with an explicit message if the board definition above
  isn't selected, instead of silently flashing with no serial output.

## For the hobbyist test group

You've been given one of 10 hand-assembled boards for independent testing. Start with [Getting Started](docs/getting-started.md), work through the [Test Packages](docs/testing.md) for whichever interfaces you're using, and please file what you find — pass or fail — using the **Test Report** issue template under the Issues tab. Bug reports, pinout corrections, and example-sketch improvements are all welcome as pull requests.

## License

Hardware design files: *(choose and state a hardware license here — CERN-OHL-S or CERN-OHL-W are common choices for open hardware; not yet finalized for this project)*.
Documentation and example firmware in this repository: *(choose a license — MIT or CC-BY-4.0 are common choices; not yet finalized)*.
