# Test Packages

These are grouped by interface, with a minimal example sketch for each and a clear pass/fail criterion. You don't need to run all of them — just the ones relevant to whatever you're building with your board. If something fails, please file a **Test Report** issue (template provided under the Issues tab) rather than just a general bug report — the structured fields make it much faster for us to track down.

## 1. Power & charging

| Check | How | Pass if |
|---|---|---|
| USB-C power-up | Plug in USB-C | Board enumerates in your OS/Arduino IDE within ~5 s |
| PGOOD LED | Plug in USB-C (or solar) | D2 lights within ~1 s, goes dark when unplugged |
| CHG LED | Connect a battery with USB plugged in | D1 lights while charging, goes off once done |
| Battery-only operation | Disconnect USB and solar, leave only a battery | Board boots and runs normally |
| 3.3V rail | Measure J3 pin 26 to GND under any power source | 3.30 V ± 3% |

No firmware needed for this section — these are pure hardware/visual checks.

## 2. MCU core & programming

| Check | How | Pass if |
|---|---|---|
| Flashing | Upload [`01_Blink`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/01_Blink/01_Blink.ino) | Upload completes without error |
| Serial console | Open Serial Monitor at 115200 baud after flashing anything that prints | Clean output, no garbage |
| BOOT button | Hold SW1, tap SW2, release SW1 after ~1s | IDE/esptool reports connecting in download mode |
| RESET button | Tap SW2 while a sketch is running | Sketch visibly restarts |
| User LED | Flash [`01_Blink`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/01_Blink/01_Blink.ino) | D5 blinks at 500 ms |

If serial output is dark even though flashing works, see the troubleshooting section at the bottom of [Getting Started](getting-started.md) first — it's almost always the board-profile setting.

## 3. Wi-Fi

Flash [`02_WiFi_Station_Connect`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/02_WiFi_Station_Connect/02_WiFi_Station_Connect.ino) with your own network's SSID/password filled in.

- **Pass:** board prints an IP address and an RSSI value within 10 seconds, and you can `ping` that IP from another device on your network.
- Also worth noting in your report: the RSSI value itself, and the distance from your router — useful data for everyone, not just a pass/fail.

## 4. BLE

Flash [`03_BLE_Advertise`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/03_BLE_Advertise/03_BLE_Advertise.ino).

- **Pass:** a BLE scanner app (e.g. nRF Connect on your phone) sees the device advertise within 5 seconds of boot, you can connect, and a value you write to the characteristic reads back correctly.

## 5. Wi-Fi + BLE together

Combine the Wi-Fi and BLE sketches above into one (bring up Wi-Fi in `setup()`, then initialize BLE right after).

- **Pass:** both work simultaneously for at least 60 seconds with no crash, hang, or unexpected reset.

## 6. Deep sleep

Flash [`04_Deep_Sleep`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/04_Deep_Sleep/04_Deep_Sleep.ino) and watch Serial Monitor through at least 5 cycles.

- **Pass:** the boot counter increments by exactly 1 each cycle, and the wake cause reads `TIMER` from the second cycle onward. (The very first boot after flashing will show a non-timer cause — that's expected.)
- If you have a way to measure current (even a basic USB power meter inline on the cable, though a multimeter on the battery leads is more accurate), the current draw should drop sharply and hold flat during each ~20 second sleep window.

## 7. GPIO header functions

Using [`05_GPIO_Loopback`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/05_GPIO_Loopback/05_GPIO_Loopback.ino): jumper two header pins together, edit the sketch's `OUT_PIN`/`IN_PIN` to match, and flash.

- **Pass:** zero mismatches reported over 20 toggle cycles.
- This is the test we'd most appreciate broad community coverage on — with 10 boards in the field, collectively testing different pin pairs across J2/J3 gives good confidence across the whole header, faster than any one person could do alone.

For I2C: [`06_I2C_Scanner`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/06_I2C_Scanner/06_I2C_Scanner.ino) with any known I2C device wired to SDA (IO18) / SCL (IO38) — pass if its address is detected.

For analog input: [`07_ADC_Read`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/07_ADC_Read/07_ADC_Read.ino) with a known reference voltage on IO12 — pass if the reported voltage tracks within about 5%. Do this with Wi-Fi off (see the ADC2 note on the [Connectivity](connectivity.md) page).

For UART0: [`08_UART0_Echo`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/08_UART0_Echo/08_UART0_Echo.ino) with an external USB-serial adapter wired to IO43/IO44 — pass if typed characters echo back cleanly.

## 8. JTAG (optional, advanced)

If you have an external JTAG probe (e.g. ESP-Prog), wire it to TP5-TP8 plus GND, and confirm OpenOCD can attach and halt the core. Most people testing these boards won't need this — it's here for anyone doing deeper firmware debugging.

## Filing results

Please use the **Test Report** issue template (Issues tab → New Issue → Test Report) rather than a free-form comment — it asks for your board's serial number/batch, which test(s), pass/fail, and any relevant measurements or photos. This lets us spot patterns across the 10 boards far more easily than scattered free-text reports.
