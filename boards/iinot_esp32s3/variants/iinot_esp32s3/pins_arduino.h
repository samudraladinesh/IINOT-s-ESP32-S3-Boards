/*
 * pins_arduino.h - IINOT ESP32-S3 Devboard (N8R8) variant
 *
 * Based on Espressif's generic "esp32s3" variant (arduino-esp32 core),
 * customized for this board's actual header pinout (J2 "HEADER-L" /
 * J3 "HEADER-R") and onboard peripherals, as verified against the
 * project's schematic (SCH10). See docs/pinout.md in this repo for
 * the full, documented D0-D23 <-> GPIO <-> header-pin cross reference
 * and caveats (strapping pins, ADC2/Wi-Fi interaction, etc.) - this
 * header file only exists to make those same, already-documented
 * pins usable by name in sketches (e.g. digitalWrite(D14, HIGH)
 * instead of digitalWrite(4, HIGH)).
 *
 * Do NOT assume a D-number tracks its GPIO number 1:1 - it does not
 * (e.g. D12 = GPIO2, D20 = GPIO3). Always go by this table / the
 * pinout doc, not by pattern-matching.
 */

#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

#define USB_VID 0x303A
#define USB_PID 0x1001

// ---------------------------------------------------------------
// Onboard LEDs
// ---------------------------------------------------------------
// This board has three DISCRETE single-color LEDs, not one
// addressable/NeoPixel RGB LED - so (unlike the generic Espressif
// devkit variant this file is based on) there is no PIN_RGB_LED /
// rgbLedWrite() support here.
//
//   D1 (red)   - charger CHG* status, driven directly by the onboard
//                charge-management IC. NOT connected to any MCU GPIO.
//   D2 (blue)  - charger PGOOD* status, driven directly by the
//                charge-management IC. NOT connected to any MCU GPIO either.
//   D5 (green) - general-purpose "user" LED, the only one of the
//                three the firmware can actually control. Driven by
//                GPIO2 (shared with header pin J2.14 / D12 below).
//
// D1 and D2 cannot be blinked from a sketch - that's by design, they
// reflect the charger IC's own hardware state in real time.
static const uint8_t LED_BUILTIN = 2;  // D5, the user LED (GPIO2)
#define BUILTIN_LED LED_BUILTIN        // backward compatibility
#define LED_BUILTIN LED_BUILTIN        // allow testing #ifdef LED_BUILTIN

// ---------------------------------------------------------------
// UART0 (J2 header only - NOT wired to the USB-C connector, which
// uses the native USB peripheral on GPIO19/20 instead)
// ---------------------------------------------------------------
static const uint8_t TX = 43;  // J2.13 / D11
static const uint8_t RX = 44;  // J2.12 / D10

// ---------------------------------------------------------------
// Default I2C bus - GPIO5 / GPIO6 (J3.17 "D15" / J3.18 "D16").
//
// This board actually breaks out TWO I2C-labeled pin pairs (see
// docs/pinout.md): GPIO18/GPIO38 (J2 D7/D9) and GPIO5/GPIO6 (J3
// D15/D16). GPIO5/GPIO6 is set as the *default* here deliberately,
// to match Seeed XIAO ESP32-S3's own Wire default pins - so a sketch
// that calls plain Wire.begin() (no pin arguments) behaves the same
// on this board as it does on a XIAO, instead of needing the user to
// go figure out which GPIOs to pass in. GPIO18/38 remain fully usable,
// just not the implicit default: call Wire.begin(18, 38) explicitly
// to use that pair instead.
// ---------------------------------------------------------------
static const uint8_t SDA = 5;   // J3.17 / D15 (I2C_SDA, alt silkscreen) - matches XIAO ESP32-S3 default SDA
static const uint8_t SCL = 6;   // J3.18 / D16 (I2C_SCL, alt silkscreen) - matches XIAO ESP32-S3 default SCL

// ---------------------------------------------------------------
// Default SPI bus - SCK=GPIO7, MISO=GPIO8, MOSI=GPIO9, CS=GPIO21.
//
// Same reasoning as I2C above: this board breaks out two SPI-capable
// pin groups across J2/J3 (see docs/pinout.md for the full table),
// and this specific combination - GPIO7/8/9 - was chosen as the
// default because it exactly matches Seeed XIAO ESP32-S3's own
// default SPI pins (SCK/MISO/MOSI), so plain SPI.begin() with no
// arguments behaves identically on both boards. CS is set to GPIO21
// because that is this board's only SPI_CS net (there is no "alt"
// CS pin to choose between, unlike SCK/MISO/MOSI).
//
// The other SPI-labeled pins (GPIO15 SCK-alt / GPIO16 MOSI-alt /
// GPIO17 MISO-alt on J3/J2) remain fully usable - call
// SPI.begin(sck, miso, mosi, ss) explicitly with those pin numbers
// if your sketch needs that pair instead.
// ---------------------------------------------------------------
static const uint8_t SS   = 21;  // J2.5  / D3  (SPI_CS - this board's only CS net)
static const uint8_t MOSI = 9;   // J3.23 / D21 (SPI_MOSI, alt silkscreen) - matches XIAO default MOSI
static const uint8_t MISO = 8;   // J2.8  / D6  (SPI_MISO)                 - matches XIAO default MISO
static const uint8_t SCK  = 7;   // J3.19 / D17 (SPI_SCK, alt silkscreen)  - matches XIAO default SCK

// ---------------------------------------------------------------
// Analog (ADC) channel aliases - chip-level, unrelated to this
// board's custom headers, unchanged from the generic ESP32-S3
// variant. Reminder (see docs/pinout.md): ADC2 (A10-A19 / GPIO11-20)
// is shared with the Wi-Fi driver and reads unreliably while Wi-Fi
// is active - prefer ADC1 (A0-A9 / GPIO1-10) for anything read
// concurrently with Wi-Fi/BLE.
// ---------------------------------------------------------------
static const uint8_t A0  = 1;
static const uint8_t A1  = 2;
static const uint8_t A2  = 3;
static const uint8_t A3  = 4;
static const uint8_t A4  = 5;
static const uint8_t A5  = 6;
static const uint8_t A6  = 7;
static const uint8_t A7  = 8;
static const uint8_t A8  = 9;
static const uint8_t A9  = 10;
static const uint8_t A10 = 11;
static const uint8_t A11 = 12;
static const uint8_t A12 = 13;
static const uint8_t A13 = 14;
static const uint8_t A14 = 15;
static const uint8_t A15 = 16;
static const uint8_t A16 = 17;
static const uint8_t A17 = 18;
static const uint8_t A18 = 19;
static const uint8_t A19 = 20;

static const uint8_t T1  = 1;
static const uint8_t T2  = 2;
static const uint8_t T3  = 3;
static const uint8_t T4  = 4;
static const uint8_t T5  = 5;
static const uint8_t T6  = 6;
static const uint8_t T7  = 7;
static const uint8_t T8  = 8;
static const uint8_t T9  = 9;
static const uint8_t T10 = 10;
static const uint8_t T11 = 11;
static const uint8_t T12 = 12;
static const uint8_t T13 = 13;
static const uint8_t T14 = 14;

// ---------------------------------------------------------------
// Header pin aliases (D0-D23), matching the board's own silkscreen
// and docs/pinout.md exactly. Use these in sketches so code reads
// the same way the board is labeled.
// ---------------------------------------------------------------

// J2 "HEADER-L"
static const uint8_t D0  = 12;  // J2.2  - ADC2_CH1 (schematic text previously misprinted this as ADC2_CH2 - fixed)
static const uint8_t D1  = 13;  // J2.3  - ADC2_CH2 (schematic text previously misprinted this as ADC2_CH3 - fixed)
static const uint8_t D2  = 14;  // J2.4  - ADC2_CH3 (schematic text previously misprinted this as ADC2_CH4 - fixed)
static const uint8_t D3  = 21;  // J2.5  - SPI_CS (GPIO21 is NOT ADC-capable - outside the chip's ADC1/ADC2 GPIO range)
static const uint8_t D4  = 47;  // J2.6  - alt TX (not ADC-capable)
static const uint8_t D5  = 48;  // J2.7  - alt RX (not ADC-capable)
static const uint8_t D6  = 8;   // J2.8  - SPI_MISO (default) - also ADC1_CH7
static const uint8_t D7  = 18;  // J2.9  - I2C_SDA (secondary) - also ADC2_CH7
static const uint8_t D8  = 17;  // J2.10 - SPI_MISO (alt/secondary) - also ADC2_CH6
static const uint8_t D9  = 38;  // J2.11 - I2C_SCL (secondary) (GPIO38 is NOT ADC-capable)
static const uint8_t D10 = 44;  // J2.12 - U0RXD (not ADC-capable)
static const uint8_t D11 = 43;  // J2.13 - U0TXD (not ADC-capable)
static const uint8_t D12 = 2;   // J2.14 - shared with onboard user LED (D5 silkscreen / LED_BUILTIN) - also ADC1_CH1
static const uint8_t D13 = 1;   // J2.15 - ADC1_CH0

// J3 "HEADER-R"
static const uint8_t D14 = 4;   // J3.16 - ADC1_CH3
static const uint8_t D15 = 5;   // J3.17 - I2C_SDA (default) - also ADC1_CH4
static const uint8_t D16 = 6;   // J3.18 - I2C_SCL (default) - also ADC1_CH5
static const uint8_t D17 = 7;   // J3.19 - SPI_SCK (default) - also ADC1_CH6
static const uint8_t D18 = 15;  // J3.20 - SPI_SCK (alt/secondary) - also ADC2_CH4
static const uint8_t D19 = 16;  // J3.21 - SPI_MOSI (alt/secondary) - also ADC2_CH5
static const uint8_t D20 = 3;   // J3.22 - CAUTION: strapping pin (JTAG_EN at boot) - also ADC1_CH2. See docs/pinout.md before using as a general GPIO.
static const uint8_t D21 = 9;   // J3.23 - SPI_MOSI (default) - also ADC1_CH8
static const uint8_t D22 = 10;  // J3.24 - ADC1_CH9
static const uint8_t D23 = 11;  // J3.25 - ADC2_CH0

#endif /* Pins_Arduino_h */
