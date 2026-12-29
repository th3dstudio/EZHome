<div align="center">

<p><a href="https://th3dstudio.com/" target="_blank" rel="noopener"><img src=".github/assets/hero-banner.svg" alt="TH3D EZHome Firmware - Built on Tasmota v16.1.0 by TH3D Studio LLC" width="100%"></a></p>

<p>
  <a href="https://github.com/th3dstudio/EZHome/releases" target="_blank" rel="noopener"><img src="https://img.shields.io/badge/Firmware_Releases-GitHub-db6c04?style=for-the-badge" alt="GitHub Firmware Releases"></a>
  <a href="https://github.com/th3dstudio/EZFinder/releases/latest" target="_blank" rel="noopener"><img src="https://img.shields.io/badge/EZFinder_Windows_Tool-Download-008b9c?style=for-the-badge" alt="Download TH3D EZFinder for Windows"></a>
  <a href="https://th3dstudio.com/" target="_blank" rel="noopener"><img src="https://img.shields.io/badge/TH3D_Store-TH3DStudio.com-008b9c?style=for-the-badge" alt="TH3D Studio Store"></a>
  <a href="https://th3dstudio.com/support/" target="_blank" rel="noopener"><img src="https://img.shields.io/badge/Docs_%26_Guides-Support_Portal-006f7d?style=for-the-badge" alt="TH3D Support Portal"></a>
  <a href="https://community.th3dstudio.com/" target="_blank" rel="noopener"><img src="https://img.shields.io/badge/Discourse_Forum-Maker_Community-181a1f?style=for-the-badge" alt="TH3D Maker Community Discourse Forum"></a>
</p>

</div>

---

> [!IMPORTANT]
> **One Unified Codebase for Every TH3D EZHome Device**
>
> EZHome Firmware is custom, pre-configured [Tasmota v16.1.0](https://github.com/arendst/Tasmota) firmware built specifically for the TH3D Studio EZHome product line. Starting with V5.0, **every ESP8266 device (`EZPlug`, `EZPlug+`, `EZBulb`) and the ESP32-C3 `EZPlug V2`** are built from one unified codebase with direct **one-click HTTPS OTA updates from GitHub Releases**.

Key highlights:

- **Built on Tasmota v16.1.0** with unified hardware templates and TH3D Studio branding
- **Direct GitHub Releases HTTPS OTA** on both ESP8266 (BearSSL with multi-hop 302 redirect handling and ECDSA + RSA support) and ESP32-C3 (Tasmota safeboot + `HTTPClientLight`)
- **Automatic 2-step fallback** via shared HTTPS-capable `EZHome-minimal.bin.gz` on ESP8266 if a device ever lacks space for a single-step upgrade
- **Pre-calibrated US 120V power monitoring** (`BL0937` / `HLW8012`) tuned with a Kill-A-Watt for both `EZPlug+` and `EZPlug V2`
- **Local-first control**: Home Assistant Discovery, native Tasmota Discovery, mDNS (`<Hostname>.local`), WeMo emulation on `EZPlug` / `EZPlug+`, Matter enabled by default on `EZPlug V2`, and OctoPrint-Tasmota compatibility
- **Rock-solid Wi-Fi defaults** across all 4 products: `20.0 dBm` TX power (`19.5 dBm` max step on ESP32-C3), Wi-Fi radio no-sleep (`SetOption127 1`, keeping CPU `Sleep 50`), gratuitous ARP every 30s (`SetOption41 30`), strongest-AP boot scan (`SetOption56 1`), 44-minute stronger-AP rescan (`SetOption57 1`), and faster ~5-minute self-heal reboot (`WIFI_MAX_RETRY_RESTART 20`)
- **Smooth lighting defaults** on `EZBulb` (`light_fade` enabled, White Blend Mode enabled, default dimmer 100%)

---

<p><img src=".github/assets/header-products.svg" alt="Supported EZHome Products" width="100%"></p>

| Product | Chip / Flash | PlatformIO Env | Release Binary | US 120V Calibration (`P / U / I`) | One-Click OTA Endpoint |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **EZPlug V1** | ESP8266 (1MB DOUT) | `EZPlug` | `EZPlug.bin.gz` | N/A | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZPlug.bin.gz` |
| **EZPlug+ V1** | ESP8266 (1MB DOUT) | `EZPlugPlus` | `EZPlugPlus.bin.gz` | `12102 / 1727 / 3842` | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZPlugPlus.bin.gz` |
| **EZBulb V1** | ESP8266 (1MB DOUT) | `EZBulb` | `EZBulb.bin.gz` | N/A | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZBulb.bin.gz` |
| **EZHome Minimal** *(ESP8266 OTA fallback)* | ESP8266 (1MB DOUT) | `EZHome-minimal` | `EZHome-minimal.bin.gz` | N/A | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZHome-minimal.bin.gz` |
| **EZPlug V2** | ESP32-C3 (4MB DIO) | `EZPlugV2` | `EZPlugV2.bin` *(OTA/Web UI)*<br>`EZPlugV2.factory.bin` *(serial 0x0 only)*<br>`EZPlugV2-safeboot.bin` *(safeboot)* | `9058 / 1465 / 3142` | `https://github.com/th3dstudio/EZHome/releases/latest/download/EZPlugV2.bin` |

---

<p><img src=".github/assets/header-updating.svg" alt="Updating Your EZHome Devices" width="100%"></p>

> [!TIP]
> **Easiest Way to Find & Update Your Devices on Windows: [TH3D EZFinder](https://github.com/th3dstudio/EZFinder/releases/latest)**
>
> Download the free, open-source **[TH3D EZFinder](https://github.com/th3dstudio/EZFinder)** single-file Windows utility (`EZFinder.exe`) to automatically scan your home network for **EZPlug**, **EZPlug+**, **EZPlug V2**, **EZBulb**, **OctoPrint (EZPi)**, and **Klipper** devices. EZFinder pulls the latest EZHome firmware directly from GitHub, backs up each device's settings, checks chip compatibility, asks you to double-check every selection, skips devices that are already up to date, and updates multiple devices safely with one click.

> [!WARNING]
> **Pick the Right File for `EZPlug V2`!**
>
> Always upload **`EZPlugV2.bin`** when updating an existing plug through the Web UI (`Configuration` -> `Firmware Upgrade` -> `Upgrade by file upload`). **`EZPlugV2.factory.bin`** is ONLY for fresh serial flashing at offset `0x0` and includes the bootloader, partition table, and safeboot partition.

### 1. Initial Upgrade to `V5.0.0` (Web UI Upload or TH3D EZFinder)

Because older ESP8266 releases lacked HTTPS OTA support (and V4.1 hid the OTA menu on `EZPlug V2`), install `V5.0.0` once via the device Web UI (`Configuration` -> `Firmware Upgrade` -> `Upgrade by file upload`) or bulk-update your whole network using **[TH3D EZFinder](https://github.com/th3dstudio/EZFinder)** (`EZFinder.exe`):

- **EZPlug V1:** upload `EZPlug.bin.gz`
- **EZPlug+ V1:** upload `EZPlugPlus.bin.gz`
- **EZBulb V1:** upload `EZBulb.bin.gz`
- **EZPlug V2:** upload `EZPlugV2.bin`

> **Devices on `5.0.0-beta1` or `5.0.0-beta2`:** Those earlier betas used the single-stage high-RAM ESP8266 HTTPS OTA client. Upload `V5.0.0` once via file upload (or EZFinder) to switch to the two-stage low-RAM Range HTTPS OTA engine.

### 2. Apply Updated Defaults (Keep Wi-Fi)

After the device reboots onto `V5.0.0`, open `Console` in the Web UI and run:

```text
Reset 4
```

This resets firmware settings to EZHome defaults (including the updated US 120V power calibrations, rock-solid Wi-Fi defaults, branding, and Stable GitHub Releases OTA URL) while **preserving your Wi-Fi credentials**.

### 3. Future Updates (One-Click OTA & Channel Selector)

Once a device is running `5.0.0-beta1` or newer, open `Configuration` -> `Firmware Upgrade` in the Web UI and use the **Update Channel** dropdown under **Upgrade by web server**:

- **Stable Release** *(default after `Reset 4`)* - pulls from `/releases/latest/download/<file>`
- **Beta Release (Testing)** - pulls from the rolling pre-release tag `/releases/download/beta/<file>` so test devices stay on beta builds across updates
- **Custom URL** - reveals the raw `OTA Url` input box for custom or vanilla Tasmota URLs

Pick your channel and click **Start Upgrade**. Your chosen channel is saved on the device for future upgrades.

### Repository Branches

| Branch | Purpose |
| :--- | :--- |
| **`master`** | Current stable released firmware (`V5.0.0`) |
| **`beta`** | Active testing branch matching the rolling GitHub `beta` pre-release tag |

> [!NOTE]
> **Using Vanilla Tasmota Instead?**
>
> - **EZPlugs:** <a href="https://www.th3dstudio.com/hc/product-information/ezplug/using-the-ezplug-with-vanilla-tasmota/" target="_blank" rel="noopener">TH3D Help Center: Using the EZPlug with Vanilla Tasmota</a>
> - **EZBulbs:** <a href="https://templates.blakadder.com/ezbulb_V1.html" target="_blank" rel="noopener">Blakadder Template: EZBulb V1</a>

---

<p><img src=".github/assets/header-building.svg" alt="Compiling Firmware From Source" width="100%"></p>

All 5 build targets are pre-configured in `platformio_override.ini` and `tasmota/user_config_override.h`, leaving upstream `tasmota/my_user_config.h` completely unmodified for easy future Tasmota upgrades.

- **Windows (all targets in one click):** run `BuildEZHomeBinaries.bat` from the repo root.
- **PlatformIO CLI:**

```text
pio run
```

Compiled release artifacts are automatically copied into `Binaries/`. See [`CoreFilesChangeList.md`](CoreFilesChangeList.md) for the exact list of customized core Tasmota files.

---

<p><img src=".github/assets/header-community.svg" alt="Community, Documentation and Support" width="100%"></p>

- **<a href="https://community.th3dstudio.com/" target="_blank" rel="noopener">TH3D Maker Community (Discourse Forum)</a>** - Peer troubleshooting, smart plug automations, Home Assistant configs, and slicer profiles.
- **<a href="https://github.com/th3dstudio/EZFinder" target="_blank" rel="noopener">TH3D EZFinder (Windows App)</a>** - Official Windows subnet scanner and safe bulk firmware updater for EZHome, OctoPrint (EZPi), and Klipper devices.
- **<a href="https://github.com/th3dstudio/OrcaSlicer-EZPlug" target="_blank" rel="noopener">OrcaSlicer-EZPlug Plugin</a>** - Official TH3D Studio OrcaSlicer 2.5+ plugin for EZPlug power control and print-start wake-up.
- **<a href="https://th3dstudio.com/support/" target="_blank" rel="noopener">TH3D Support Portal</a>** - Official product guides, wiring docs, and calibration walkthroughs.
- **<a href="https://th3dstudio.com/contact-us/?topic=support" target="_blank" rel="noopener">Bug Reports &amp; US Technician Support</a>** - Report reproducible firmware issues directly to our engineering team.

### Brand Assets

Reusable EZHome logos are stored in `.github/assets/`:

- [`logo-ezhome.svg`](.github/assets/logo-ezhome.svg) / [`logo-ezhome.png`](.github/assets/logo-ezhome.png) (`512x512` square emblem)
- [`logo-ezhome-horizontal.svg`](.github/assets/logo-ezhome-horizontal.svg) / [`logo-ezhome-horizontal.png`](.github/assets/logo-ezhome-horizontal.png) (`900x240` horizontal lockup)

See [`AGENTS.md`](AGENTS.md) for official TH3D Studio branding and README guidelines.

---

<p><img src=".github/assets/header-credits.svg" alt="Credits and Licenses" width="100%"></p>

TH3D EZHome Firmware is built on top of [Tasmota](https://github.com/arendst/Tasmota) by Theo Arends and the Tasmota community. If you find Tasmota useful, please consider supporting upstream development via <a href="https://paypal.me/tasmota" target="_blank" rel="noopener">Donate to Tasmota</a>.

Maintained by **TH3D Studio LLC** (Hobart, Indiana) to provide dependable, local-first smart home firmware for the maker and 3D printing community.

### License

This program is licensed under the **[GNU General Public License v3.0 (GPL-3.0-only)](LICENSE.txt)**. If you distribute modified firmware binaries built from this code, you must comply with GPLv3 obligations and provide the corresponding source code.
