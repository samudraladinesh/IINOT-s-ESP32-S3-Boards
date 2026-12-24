# Installing the IINOT ESP32-S3 Devboard definition

This adds a new entry to Arduino's **Tools > Board** menu —
**"IINOT ESP32-S3 Devboard (N8R8)"** — with the right settings
(USB CDC On Boot, USB Mode, Flash Size, PSRAM, Partition Scheme)
already filled in, so you don't have to configure six submenus by
hand and get one of them wrong.

It works by adding a `boards.local.txt` file alongside the ESP32
core's own `boards.txt`, and a new `variants/iinot_esp32s3/` folder
next to the core's existing variants. This is a standard, documented
Arduino mechanism (supported since Arduino IDE 1.6.6) for adding to
a board package without editing — or being overwritten by future
updates to — its own files.

**Prerequisite:** you need the `esp32` board package (by Espressif
Systems) already installed via Arduino's Boards Manager. If you've
flashed this board before, you already have it.

## Step 1 — find your installed ESP32 core folder

This is **not** your sketchbook folder. It's inside Arduino's own
data directory:

- **Windows:** `%LOCALAPPDATA%\Arduino15\packages\esp32\hardware\esp32\<version>\`
- **macOS:** `~/Library/Arduino15/packages/esp32/hardware/esp32/<version>/`
- **Linux:** `~/.arduino15/packages/esp32/hardware/esp32/<version>/`

`<version>` is whatever you have installed (e.g. `3.0.7`) — if you
have more than one version installed, do this for whichever one you
actually build with (check Tools > Board > Boards Manager, or the
version shown next to "esp32" there).

You should see the core's own `boards.txt` directly inside that
folder — if you do, you're in the right place.

## Step 2 — copy in the variant folder

Copy this repo's `boards/iinot_esp32s3/variants/iinot_esp32s3/`
folder into that core folder's own `variants/` directory, so you end
up with:

```
.../esp32/hardware/esp32/<version>/variants/iinot_esp32s3/pins_arduino.h
```

## Step 3 — add boards.local.txt

Copy this repo's `boards/iinot_esp32s3/boards.local.txt` into the
core folder itself (same level as the core's own `boards.txt`):

```
.../esp32/hardware/esp32/<version>/boards.local.txt
```

If a `boards.local.txt` already exists there (from some other
customization), **append** our file's contents to the end of it
instead of replacing it.

## Step 4 — restart Arduino IDE

Fully quit and reopen the IDE (a reload of the sketch tab alone isn't
always enough for Arduino IDE 2.x to re-scan board definitions).

Go to **Tools > Board** and type "IINOT" in the board search box —
it'll show up under the esp32 group as **"IINOT ESP32-S3 Devboard
(N8R8)"**. Select it. You're done — CDC serial output, flash size,
and PSRAM are now all set correctly by default.

## After an ESP32 core update

Updating the `esp32` package via Boards Manager installs a **new**
version folder (e.g. `3.0.8` alongside your old `3.0.7`) rather than
modifying the old one in place. `boards.local.txt` and the variant
folder you copied into the old version folder won't automatically
carry over — repeat steps 1–3 for the new version folder after an
update, or just keep using the old version until you do (Arduino
lets you select which installed core version to build with).

## Sanity-checking it worked

Flash the `BoardCheck` example from the companion `IINOT_BoardGuard`
library (`libraries/IINOT_BoardGuard/examples/BoardCheck/`) in this
repo. If the board definition isn't installed, or a generic board
profile is still selected, that sketch **fails to compile** with an
explicit message telling you so, rather than silently producing no
serial output.
