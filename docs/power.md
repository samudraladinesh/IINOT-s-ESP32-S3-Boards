# Power & Charging

## The three ways to power this board

1. **USB-C** — plug in any standard 5V USB-C cable/charger. No PD/fast-charge negotiation is implemented on this board (the USB-C connector only uses the CC1/CC2 lines to present as a basic sink), so any plain 5V source works and nothing is gained from a fast-charge-capable one.
2. **Solar panel** — connect a panel to the SOLAR+ terminal (J2 pin 1, plus a GND reference). This is diode-ORed with the USB input into the same charger IC, so solar and USB can both be present (USB will simply dominate if both are connected, same as it would on any diode-ORed design).
3. **Battery only** — a single-cell Li-ion/LiPo battery on the BAT+ terminal (J3 pin 30, plus GND) will power the board with no external input connected at all.

Any combination of these can be present at once — the charging IC handles the arbitration.

## Charge status at a glance

| LED | Meaning |
|---|---|
| **D2 (PGOOD)** | On whenever a valid USB or solar input is present, regardless of whether a battery is attached or charging |
| **D1 (CHG)** | On while a connected battery is actively charging; goes off once charging completes or if no battery is present |

If you plug in USB and PGOOD doesn't light, that's a hardware fault worth reporting (see [Test Packages](testing.md)) — it should light within about a second of any valid input appearing, independent of any firmware running on the ESP32 (the charger IC drives these LEDs directly, with no MCU involvement).

## The 3.3V rail

The board runs its own buck converter (not a simple linear regulator) to step the charger's system rail down to a clean 3.3V for the MCU and peripherals, regardless of which of the three power sources above is active. Expect 3.30V ± 3% at the 3V3 pin (J3 pin 26) under any power source.

## Deep sleep

The ESP32-S3 supports a true hardware deep sleep mode that drops its own current draw to the microamp range, waking on a timer (or other configured source) and effectively restarting from scratch — there's no "resume," `setup()` runs again from the top. [`examples/04_Deep_Sleep`](https://github.com/samudraladinesh/IINOT-s-ESP32-S3-Boards/blob/main/examples/04_Deep_Sleep/04_Deep_Sleep.ino) is a minimal, verified example: it prints a boot counter and wake-cause before each sleep cycle so you can confirm from the Serial Monitor that it's genuinely cycling through deep sleep rather than just repeatedly resetting.

A few things worth knowing if you're chasing battery life:

- The sketch detaches the native-USB console (`Serial.end()`) before sleeping — expect your USB-C port to visibly disconnect and re-enumerate on every wake cycle. That's expected behavior, not a fault.
- **Putting the ESP32-S3 to sleep does not reduce the charger IC's or buck regulator's own quiescent current** — both stay fully active the whole time the board has any power source connected, since neither is gated by an MCU-controlled enable signal on this board. Your real power-budget floor for battery-life calculations is the ESP32's deep sleep current *plus* those two ICs' own quiescent draw, not the ESP32 spec alone.
- IO12/13/14 (ADC2) and anything you've driven high/low on other GPIOs will float during deep sleep (pins are isolated to minimize leakage) — don't rely on a GPIO holding its level across a sleep cycle without additional latching hardware.

## Recommended battery capacity

The board's charge-current setting is designed around batteries up to roughly 800 mAh capacity (per the design's resistor-set charge current). If you're using something meaningfully larger, check that the charger's fixed charge-current setting is still an appropriate (not excessively slow, and importantly not excessively fast relative to your cell's own rating) C-rate for your specific battery before relying on it for repeated cycling.
