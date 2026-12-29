# TH3D EZHome Firmware

Custom Tasmota `v16.1.0` firmware for the entire TH3D EZHome product line, unified into a single codebase and build system with working one-click HTTPS OTA updates from GitHub Releases.

## Supported Products

| Product | Chip | PlatformIO Env | Release Binary | OTA URL |
| --- | --- | --- | --- | --- |
| **EZPlug V1** | ESP8266 | `EZPlug` | `EZPlug.bin.gz` | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZPlug.bin.gz` |
| **EZPlug+ V1** | ESP8266 | `EZPlugPlus` | `EZPlugPlus.bin.gz` | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZPlugPlus.bin.gz` |
| **EZBulb V1** | ESP8266 | `EZBulb` | `EZBulb.bin.gz` | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZBulb.bin.gz` |
| **EZHome Minimal** (ESP8266 fallback) | ESP8266 | `EZHome-minimal` | `EZHome-minimal.bin.gz` | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZHome-minimal.bin.gz` |
| **EZPlug V2** | ESP32-C3 | `EZPlugV2` | `EZPlugV2.bin` / `EZPlugV2.factory.bin` | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZPlugV2.bin` |

## Features

- Built on **Tasmota v16.1.0**
- Single unified repo supporting ESP8266 (`EZPlug`, `EZPlug+`, `EZBulb`) and ESP32-C3 (`EZPlug V2`)
- **Direct GitHub Releases HTTPS OTA** on both ESP8266 (via BearSSL with multi-hop 302 redirect handling and ECDSA + RSA support) and ESP32-C3 (via Tasmota safeboot + `HTTPClientLight`)
- Automatic 2-step OTA fallback to shared HTTPS-capable `EZHome-minimal.bin.gz` on ESP8266 if a device ever lacks space for a single-step upgrade
- Pre-configured US 120V Kill-A-Watt power monitoring calibrations for both `EZPlug+` and `EZPlug V2`
- Home Assistant Discovery and native Tasmota Discovery enabled
- WeMo emulation enabled on `EZPlug` / `EZPlug+`
- Matter support enabled by default on `EZPlug V2`
- Light fade and White Blend Mode enabled by default on `EZBulb`
- TH3D Blue UI branding and EZHome footer

## Updating Devices

### Initial Flash to V5.0

Because older releases lacked ESP8266 HTTPS OTA support (and V4.1 hid the OTA menu on `EZPlug V2`), perform an initial upgrade to V5.0 by uploading the matching binary via the device web UI (`Configuration` -> `Firmware Upgrade` -> `Upgrade by file upload`):

- **EZPlug V1:** upload `EZPlug.bin.gz`
- **EZPlug+ V1:** upload `EZPlugPlus.bin.gz`
- **EZBulb V1:** upload `EZBulb.bin.gz`
- **EZPlug V2 (existing device):** upload `EZPlugV2.bin` (use `EZPlugV2.factory.bin` only for fresh serial flashing at offset `0x0`)

### Reset Firmware Defaults (Keep Wi-Fi)

After the initial flash to V5.0, open the device `Console` and run:

```text
Reset 4
```

This applies the updated product defaults, power calibration constants, and the new GitHub Releases OTA URL while keeping your Wi-Fi settings intact.

### Future Updates (One-Click OTA)

Once on V5.0, go to `Firmware Upgrade` and click **Start Upgrade** under **Upgrade by web server**. Devices will pull the latest release directly from GitHub Releases over HTTPS.

## Building All Binaries

Run `BuildEZHomeBinaries.bat` on Windows, or run `pio run` from the repository root. All 5 environments build automatically from `platformio_override.ini`.

## Using EZHome Products with Vanilla Tasmota

- **EZPlugs:** [https://www.th3dstudio.com/hc/product-information/ezplug/using-the-ezplug-with-vanilla-tasmota/](https://www.th3dstudio.com/hc/product-information/ezplug/using-the-ezplug-with-vanilla-tasmota/)
- **EZBulbs:** [https://templates.blakadder.com/ezbulb_V1.html](https://templates.blakadder.com/ezbulb_V1.html)

## License

This program is licensed under GPL-3.0-only, based on [Tasmota](https://github.com/arendst/Tasmota) by Theo Arends.
