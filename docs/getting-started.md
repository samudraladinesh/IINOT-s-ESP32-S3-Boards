# Getting Started

## 1. Install the ESP32 Arduino core

In Arduino IDE: **File > Preferences > Additional Board Manager URLs**, add Espressif's package index, then install **esp32 by Espressif Systems** from **Tools > Board > Boards Manager**. (If you already have any ESP32 board working in Arduino IDE, you likely have this already.)

## 2. Select the correct board profile — this step is easy to get wrong

You have two options here. **Option A is recommended** — it removes this step as a source of error entirely, instead of just documenting it.

### Option A (recommended): install the IINOT board definition

This repo ships an actual Arduino board definition for this hardware, under
[`boards/iinot_esp32s3/`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/boards/iinot_esp32s3/).
Installing it (one-time, a few minutes — see
[`boards/iinot_esp32s3/INSTALL.md`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/boards/iinot_esp32s3/INSTALL.md))
adds **"IINOT ESP32-S3 Devboard (N8R8)"** as its own entry in **Tools > Board >
esp32**, with USB CDC On Boot, USB Mode, Flash Size, and PSRAM already set
correctly as defaults — nothing in step 3 below to configure by hand, and
Flash Size/PSRAM aren't even exposed as menus to get wrong, since they're
fixed by this module's actual hardware.

It also gives you `D0`–`D23` pin aliases matching this board's silkscreen
(so `digitalWrite(D14, HIGH)` works instead of needing the raw GPIO number),
and a companion library,
[`IINOT_BoardGuard`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/libraries/IINOT_BoardGuard/),
that makes a sketch **fail to compile** with an explicit message if the wrong
board profile is ever selected, instead of silently flashing with no serial
output. All 8 example sketches below already use it.

### Option B: configure the generic profile by hand

If you'd rather not install a custom board definition, go to **Tools > Board
> esp32** and select **"ESP32S3 Dev Module"** specifically.

Do **not** leave the board on whatever generic/auto-detected entry Arduino IDE shows when it first sees the device (sometimes labeled something like "ESP32 Family Device"). That generic placeholder doesn't expose the chip-specific menu options this board needs, and the most common symptom is: **uploads work fine, but you never see anything in the Serial Monitor.** If that happens to you, this is almost certainly why — go back and explicitly pick ESP32S3 Dev Module.

## 3. Set these Tools menu options (Option B only — Option A sets these for you)

Once ESP32S3 Dev Module is selected, several new submenus appear. Set:

| Setting | Value | Why |
|---|---|---|
| USB CDC On Boot | **Enabled** | Routes `Serial` through the native USB port. Without this, `Serial.print()` output goes nowhere reachable — this board has no UART-to-USB bridge chip, so there's no fallback path to see it. |
| USB Mode | **Hardware CDC and JTAG** | Uses the chip's built-in USB-Serial/JTAG controller, matching how this board's USB circuit is wired (native USB only, no external bridge). |
| Flash Size | **8MB** | Matches the module's integrated flash (N8R8). |
| PSRAM | **OPI PSRAM** | Matches the module's integrated octal PSRAM (N8R8). Leaving this on the default/disabled setting won't break uploads, but any sketch that allocates from PSRAM will fail silently or crash. |

## 4. Flash a first sketch

Try [`examples/01_Blink`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/01_Blink/01_Blink.ino) first — it only needs the board itself, no wiring. If the onboard user LED (D5) blinks, your toolchain is set up correctly.

Then try [`examples/08_UART0_Echo`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/08_UART0_Echo/08_UART0_Echo.ino) or just open Serial Monitor at 115200 baud after flashing any sketch that prints — you should see clean output immediately.

## 5. If you don't see serial output at all

1. Double-check steps 2 and 3 above — this is the fix for the large majority of "flashes fine, no serial" reports.
2. After flashing, tap the **RESET** button (SW2) once. This board has no auto-reset circuit (no DTR/RTS-driven transistors — just the two buttons), so depending on how your upload tool left the chip, a manual reset after flashing can be necessary.
3. Confirm you're on the port that reappears *after* the upload completes — the native USB port re-enumerates on every reset/upload, so if your terminal was pointed at the pre-upload port number, reconnect it.
4. Confirm your Serial Monitor baud rate matches whatever your sketch passed to `Serial.begin(...)`.

## 6. Entering the bootloader manually

If auto-upload ever doesn't work: hold **BOOT (SW1)**, briefly tap **RESET (SW2)** while still holding BOOT, then release BOOT about a second later. The IDE/esptool should report connecting to the chip in download mode.

## Power for first bring-up

Use a plain 5V USB-C cable/charger for initial bring-up — avoid USB-PD or "fast charge" bricks, which aren't needed here and occasionally interact oddly with simple sink devices. Full power-path details (solar input, battery operation, charge-status LEDs) are in [Power & Charging](power.md).
