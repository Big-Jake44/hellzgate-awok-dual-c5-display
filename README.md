# Hellzgate Display Firmware for the AWOK Dual C5 Touch (White Port) — v20

<img src="images/v20_awok_slot10_portrait_native.png" alt="v20 portrait (240x320), Evil Santa, nodes 1-10 with Slot 10 shown, NODES UP 10/10 (render from the firmware drawing code, not a hardware photo)" width="240">
<img src="images/v20_awok_slot10_landscape_native.png" alt="v20 landscape (320x240), Evil Santa, nodes 1-10 with Slot 10 shown, NODES UP 10/10 (render from the firmware drawing code, not a hardware photo)" width="320">
<img src="images/v20_awok_slot10_grinch_portrait_native.png" alt="v20 portrait, Solo Evil Grinch, Neon Green theme, nodes 1-10 with Slot 10 shown (render from the firmware drawing code, not a hardware photo)" width="240">

*The three images above are renders produced by the firmware's own drawing code (host render test), not hardware photos. They were rendered before the ~55% background update, so their PCB background is the older, dimmer one.*

**~55% PCB background: before (30%) vs after (~55%)**

<img src="images/v20_awok_bg_55pct_preview.png" alt="AWOK Dual C5 Touch white port, Hellzgate v20 Slot 10: PCB background before (30% build) vs after (~55% build, original un-dimmed PCB max 0x7B7B8C scaled 1.10x, about 55% luminance), Evil Santa and Solo Evil Grinch in portrait (render, not a hardware photo)" width="900">

**Latest version: v20** (December 21, 2026). This is the Hellzgate cluster display firmware ported to the **white-port** screen chip of the **AWOK Dual C5 Touch**, built with **TouchCS9** (touch chip-select on GPIO 9), an **upright portrait default** on boot, and **Slot 10 support (nodes 1–10)**. The current v20 bin also includes the **ESP32-C5 backlight fix** (LEDC channel 0) and the **brighter ~55% PCB background**. Release: [v20](https://github.com/Big-Jake44/hellzgate-awok-dual-c5-display/releases/tag/v20). Source: [src/](src/). Bin and checksum: [bins/](bins/).

The matching CYD builds (2.8" ESP32-2432S028R and 3.2" ESP32-E) live in [Big-Jake44/hellzgate-cyd-firmware](https://github.com/Big-Jake44/hellzgate-cyd-firmware).

## Latest v20 Update (December 21, 2026)

The v20 bin in this repo and in the v20 release was rebuilt with two changes. The file name stays the same, so check the SHA-256 below to be sure you have the new one.

- **Backlight fix (ESP32-C5 LEDC channel 0).** The sketch used LEDC channel 7 for the backlight PWM, but the ESP32-C5 only has 6 LEDC channels (0–5), so attaching the backlight could fail. The AWOK C5 board now sets `#define HZ_BL_PWM_CH 0` in [src/board_config.h](src/board_config.h), so the brightness dimmer drives the backlight on GPIO 8 correctly.
- **Brighter ~55% PCB background.** The dark PCB background is regenerated from the original un-dimmed HellzGate PCB palette, scaled by 1.10× so the brightest traces reach about 55% luminance ([src/v19_bg_pal.h](src/v19_bg_pal.h)). The per-theme tints are unchanged. The comparison image at the top shows the earlier 30% background next to the new ~55% one.
- **New SHA-256:** `f082392b524278bfad1537fc9c097846e6510d60b326b7de6a6b481b312c0752` (the previous v20 build was `1235f2e0de0590900ed7f4a3e433c4c8e3b01c96ea3584e80de023e69131e00c`).

## Hardware / Board

| Item | Detail |
|---|---|
| Board | AWOK Dual C5 Touch |
| Port | **White port** (the screen chip) |
| Chip | ESP32-C5-WROOM-1U, 8 MB flash + PSRAM |
| Display | 2.8" ILI9341, 240×320 |
| Touch | XPT2046 resistive touch on the same SPI bus as the LCD |
| SD card | On the same SPI bus, CS GPIO 10 (not used by the display firmware) |

Pin map used by this build (shared SPI bus): SCLK GPIO 6, MISO GPIO 2, MOSI GPIO 7, LCD CS GPIO 23, DC GPIO 24, RST not connected, backlight GPIO 8 (HIGH = on), touch CS GPIO 9, SD CS GPIO 10. Color order is BGR, inversion off.

> **This bin is only for the white-port screen chip.** Do not flash it to the orange port or to a CYD.

## Touch CS: TouchCS9 (GPIO 9) vs TouchCS3 (GPIO 3)

The XPT2046 touch controller's chip-select pin is documented differently by different projects for this board: some list **GPIO 3**, others list **GPIO 9**. If the firmware uses the wrong one, the screen still draws, but touch does not respond.

- **This v20 bin is the `TouchCS9` build (GPIO 9)**, which is the one confirmed working on Big's hardware (December 21, 2026). The System menu shows the board as `AWOK C5 ILI9341 T9`.
- Earlier v19.1 test builds were made both ways (`TouchCS3` and `TouchCS9`). If touch does not work with this bin, the board is probably wired for GPIO 3 and needs the `TouchCS3` build instead.

## Upright Portrait Default

- On boot, v20 starts in **upright portrait (240×320)**: `HZ_DEFAULT_ROT 1`, which maps to TFT_eSPI `setRotation(2)`.
- The orientation chosen with **Rotate** in the menu is saved and used on later boots. **Refresh** returns to the portrait default.
- **First-boot touch calibration:** if no touch calibration is saved yet, the calibration screen opens automatically on first boot. Calibration always runs in **landscape** (the calibration is stored in landscape coordinates and works in every orientation). When calibration finishes, the display switches back to the saved orientation, which is portrait by default. Touch the crosshair targets with a stylus to calibrate.

## Slot 10 Support (Nodes 1–10)

- The node table shows up to **10 cluster nodes** (`V19_NODE_ROWS = 10`), IDs **1–10**, in both portrait and landscape. `NODES UP` can read `10/10`.
- The master reports node IDs starting at 0 in `/api/status`; the display shows each ID + 1, so the master's node id 9 appears as **10** (Slot 10).
- **When Slot 10 appears:** only when the HellzGate master actually reports Node 10 in `/api/status`.
  - An **ESP-NOW wireless master** (for example `0.9.8-espnow-beta.1`) can include the wireless AWOK Dual C5 **orange-port** node as Slot 10.
  - The **wired I²C FullGate `1.0.0`** master only reports its 9 wired backplane nodes, so with that master the display shows nodes 1–9 and Slot 10 stays empty. That is expected and is not a display firmware bug.
- Everything else is the v19.1 display: it joins the HellzGate master hotspot (`hellzgate`) and reads `/api/status`.

## Characters and Themes

All 6 characters from v19.1 are included. Pick one in the **Character** menu; picking a character applies and saves its default theme, and the **Colors** menu can override it afterwards.

| # | Character | Default theme |
|---|---|---|
| 1 | Punk (default character) | Neon Pink |
| 2 | Original Leprechaun | Neon Green |
| 3 | Evil Leprechaun | HZ Red |
| 4 | Night Raven | Neon Purple |
| 5 | Evil Santa (3-tone shaded `HZ` on the hat) | Neon Blue |
| 6 | Solo Evil Grinch | Neon Green |

The 7 theme colors are Neon Green, Neon Orange, Neon Pink, Neon Purple, Neon Blue, HZ Red and White.

## Flashing (Offset 0x0)

File: `Hellzgate_Display_AWOK_DualC5_WhitePort_TouchCS9_Slot10_v20_merged_0x0.bin`

This is a single merged image (bootloader, partition table, app and SPIFFS) for **8 MB** flash. Flash it at offset **0x0**. Download it from [bins/](bins/) or from the [v20 release](https://github.com/Big-Jake44/hellzgate-awok-dual-c5-display/releases/tag/v20).

### 1. Put the board in bootloader mode

1. Use a **USB-C to USB-A data cable** (not a charge-only cable) plugged into the **White Port**.
2. Hold the **BOOT** button.
3. While holding BOOT, tap **RESET** (or plug in USB).
4. Release **BOOT**. The board is now in download mode.

### 2a. Browser (WebSerial, Chrome or Edge)

- [DIY Node web flasher (manual)](https://codehedge.github.io/diy_node_web_flasher/manual.html)
- [Espressif esptool-js](https://espressif.github.io/esptool-js/)

1. Connect to the board's serial port.
2. Chip: **ESP32-C5**.
3. Add the merged bin at offset **0x0**.
4. Baud: **115200** or **460800**.
5. Program/flash, then press **RESET** when it finishes.

### 2b. Windows PowerShell (esptool)

Big runs esptool as a Python module:

```powershell
py -m esptool --chip esp32c5 --port COMx --baud 460800 write-flash 0x0 Hellzgate_Display_AWOK_DualC5_WhitePort_TouchCS9_Slot10_v20_merged_0x0.bin
```

Replace `COMx` with the board's port (for example `COM5`). `python -m esptool` works the same way. If the board does not enter download mode by itself, put it in bootloader mode first (step 1).

Optional: erasing first clears saved settings (character, color, rotation, touch calibration):

```powershell
py -m esptool --chip esp32c5 --port COMx erase-flash
```

## Verification and Checksum

| | |
|---|---|
| File | `Hellzgate_Display_AWOK_DualC5_WhitePort_TouchCS9_Slot10_v20_merged_0x0.bin` |
| Size | 8,192,000 bytes |
| SHA-256 | `f082392b524278bfad1537fc9c097846e6510d60b326b7de6a6b481b312c0752` |

Check the download:

```powershell
Get-FileHash .\Hellzgate_Display_AWOK_DualC5_WhitePort_TouchCS9_Slot10_v20_merged_0x0.bin -Algorithm SHA256
```

```bash
cd bins && sha256sum -c SHA256SUMS.txt
```

## Build

Sketch: [src/](src/) (Arduino, ESP32 core 3.3.4, TFT_eSPI).

Board: `esp32:esp32:esp32c5:FlashSize=8M,PartitionScheme=default_8MB,PSRAM=enabled`

Extra flags: `-DHZ_BOARD_AWOK_C5=1 -DHZ_AWOK_TOUCH_CS=9 -DUSER_SETUP_LOADED=1 -include <sketch>/User_Setup_AWOK_C5.h`

Merged image layout: `0x2000` bootloader, `0x8000` partitions, `0xE000` boot_app0, `0x10000` app, `0x670000` SPIFFS.

## Notes

- Deep Sleep is not available on the AWOK C5 port (no known touch-wake pin); the menu shows a short notice instead.
- v20 has not been tested on hardware yet.
