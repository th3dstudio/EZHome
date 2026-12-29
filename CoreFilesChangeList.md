# EZHome Modified Core Files List

This file tracks every modification made on top of upstream Tasmota `v16.1.0` so future upstream upgrades stay straightforward.

## Configuration & Build (Unified)

- `platformio_override.ini` (tracked)
  - Defines all 5 EZHome build environments: `EZPlug`, `EZPlugPlus`, `EZBulb`, `EZHome-minimal`, and `EZPlugV2`.
  - Uses clean `build_flags` without upstream `ota.tasmota.com` `-DOTA_URL` overrides.
- `tasmota/user_config_override.h` (tracked)
  - Contains all product customizations formerly spread across `my_user_config.h` in `V3.0` and `V4.1`.
  - Keeps `tasmota/my_user_config.h` completely untouched from upstream.
- `.gitignore`
  - Un-ignores `platformio_override.ini` and `tasmota/user_config_override.h`.
- `BuildEZHomeBinaries.bat`
  - Builds all 5 environments relative to the repository root and copies release artifacts into `Binaries/`.

## Core Tasmota Files Modified

- `tasmota/include/tasmota_template.h`
  - ESP8266: Adds `EZPLUG_V1`, `EZPLUG_PLUS_V1`, and `EZBULB_V1` hardware templates (from `V3.0`).
  - ESP32-C3: Adds `EZPLUG_V2` hardware template (from `V4.1`).
- `tasmota/include/tasmota.h`
  - Conditional US 120V BL0937/HLW8012 Kill-A-Watt calibration defaults for `EZPLUG_PLUS_V1_BUILD` (`V3.0`: `12102`, `1727`, `3842`) and `EZPLUG_V2_BUILD` (`V4.1`: `9058`, `1465`, `3142`).
- `tasmota/tasmota_support/settings.ino`
  - Sets `Settings->light_fade = 1` by default when building `EZBULB_V1_BUILD` (from `V3.0`).
  - Applies `EZHOME_WIFI_OUTPUT_POWER` (`200` = `20.0 dBm` on ESP8266; `19.5 dBm` max step on ESP32-C3) as the default `Settings->wifi_output_power`.
- `tasmota/tasmota_xdrv_driver/xdrv_01_9_webserver.ino`
  - Restores/keeps the full OTA "Upgrade by web server" menu (`HTTP_FORM_UPG`) intact.
  - Adds the `Update Channel` dropdown (`Stable Release` / `Beta Release (Testing)` / `Custom URL`) guarded by `#ifdef OTA_URL_BETA`, hiding the raw `OTA Url` input box unless `Custom URL` is selected.
  - Customizes `HTTP_END` footer to show `EZHome 5.0.0-beta2 by TH3D Studio LLC | Tasmota <ver> Based`.
- `tasmota/tasmota_support/support_tasmota.ino`
  - Adds `EzHomeEsp8266HttpsOta()` (guarded by `ESP8266 && USE_EZHOME_ESP8266_HTTPS_OTA && USE_TLS`) using `BearSSL::WiFiClientSecure_light(16384, 512)` with `setInsecure()`, `setRSAOnly(false)`, multi-hop HTTPS 302 redirect handling with up to 2048-byte `Location` URLs (for GitHub Releases signed Azure Blob URLs), hard OOM guard before BearSSL allocation (`max_blk >= 19000`, `free_heap >= 25000`), heap-allocated 512-byte streaming buffer (off the 4KB `cont` stack), guaranteed `StartWebserver()` recovery on any failure, and automatic `HTTP_UE_TOO_LESS_SPACE` fallback to `EZHome-minimal.bin.gz`.
