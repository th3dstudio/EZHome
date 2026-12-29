# AGENTS.md - TH3D EZHome Guidelines

This file defines branding, README, and engineering guidelines for AI coding agents and contributors working in `th3dstudio/EZHome`.

## TH3D Studio Branding & README Guidelines

All TH3D Studio repositories share a consistent dark visual identity modeled after `th3dstudio/UnifiedFirmware`. Keep every README, SVG graphic, logo, and release note aligned with these rules.

### Official Color Palette

| Role | Hex | Usage |
| :--- | :--- | :--- |
| Background (primary) | `#181a1f` | Hero banner & header card start gradient |
| Background (mid) | `#131720` | Card mid gradient / subtle containers |
| Background (deep) | `#0f172a` | Card end gradient / icon backing |
| Control / Neutral pill | `#202631` | Neutral badge fill |
| Border | `#2c3440` | Card and badge outer borders |
| Divider | `#334155` | Vertical/horizontal hairlines |
| Primary Teal | `#008b9c` | Primary badges, left accent bars, subtle glow (`hover: #006f7d`, `pill fill: #0d2b33`) |
| TH3D Cyan / Blue | `#82cbe1` | Vector cube mark, `TH3D` wordmark, highlights, active UI text |
| Accent Orange | `#db6c04` | Primary CTAs, release badges, alternating section bars (`pill fill: #2e1c0d`, `soft text: #fdba74`) |
| Headings / Body / Muted | `#ffffff` / `#cbd5e1` / `#94a3b8` | Text hierarchy |
| Semantic Success / Error | `#3fb950` / `#f85149` | Status indicators |

### Top Accent Bar Gradient

Use `#008b9c` (0%) -> `#82cbe1` (48%) -> `#db6c04` (100%) on hero banners, logos, and app title headers.

### Vector Mark & Typography

- Always reuse the official TH3D isometric cube and `TH3D` vector wordmark paths verbatim from `.github/assets/hero-banner.svg`.
- Font stack for SVGs: `-apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Helvetica, Arial, sans-serif`.
- Location line when used in hero banners: `STUDIO LLC  ·  HOBART, INDIANA`.

### Required `.github/assets/` Structure

- `hero-banner.svg` (`1200x300`, `rx="16"`, 5px top gradient stripe, circuit traces, subtle TH3D cube watermark, 3 status pills).
- `header-*.svg` (`1200x76`, `rx="12"`, 6px left bar alternating `#008b9c` and `#db6c04`, 42x42 icon tile on the left, uppercase eyebrow + bold title).
- `logo-ezhome.svg` + `logo-ezhome.png` (`512x512` square emblem).
- `logo-ezhome-horizontal.svg` + `logo-ezhome-horizontal.png` (`900x240` horizontal lockup).

### README Structure Standard

1. Centered `hero-banner.svg` linked to `https://th3dstudio.com/`.
2. Centered row of `shields.io` badges using `style=for-the-badge` and brand hex colors (`db6c04` Releases, `008b9c` Store, `006f7d` Support Portal, `181a1f` Discourse Forum).
3. Horizontal rule followed by a GitHub `[!IMPORTANT]` callout summarizing the project.
4. Sections separated by full-width `.github/assets/header-*.svg` images (`width="100%"`).
5. Official TH3D links:
   - Store: `https://th3dstudio.com/`
   - Support Portal: `https://th3dstudio.com/support/`
   - Maker Community Forum: `https://community.th3dstudio.com/`
   - Contact / Bug Reports: `https://th3dstudio.com/contact-us/?topic=support`
   - Companion Tool: `https://github.com/th3dstudio/EZFinder`
   - Releases: `https://github.com/th3dstudio/EZHome/releases`

### Punctuation Rule (Strict)

- **Never use em dashes (U+2014) or en dashes (U+2013)** anywhere: not in READMEs, SVGs, docs, comments, commit messages, release notes, or UI strings. Use standard ASCII hyphens (`-`), commas, colons, parentheses, or periods.

## EZHome Repository & Firmware Rules

- **Branches:** Keep `master` at the last stable release (`V4.1` until `5.0.0` is promoted). Do all active development and testing on `beta`.
- **Rolling Beta Release:** Tag `beta` (`prerelease=true`) hosts testing binaries. Never overwrite `/releases/latest` with beta builds.
- **No Bricking Sealed Hardware:** Every build must be forensically checked before release:
  - ESP8266 targets (`EZPlug`, `EZPlugPlus`, `EZBulb`, `EZHome-minimal`): `magic=0xE9`, `DOUT (3)`, `1MB`, `40MHz`, valid gzip round-trip, and `bin + bin.gz < 1,028,096` bytes.
  - ESP32-C3 target (`EZPlugV2`): `magic=0xE9`, `DIO`, `chip_id=5`. Always remind users to upload `EZPlugV2.bin` (not `EZPlugV2.factory.bin`) via Web UI.
- **Keep Upstream Clean:** Do not modify `tasmota/my_user_config.h`. Place all EZHome configuration overrides in `tasmota/user_config_override.h` and `platformio_override.ini`, and record core file edits in `CoreFilesChangeList.md`.
- **Power Calibrations:** Preserve US 120V Kill-A-Watt BL0937/HLW8012 calibrations in `tasmota/include/tasmota.h` (`EZPlugPlus`: `12102 / 1727 / 3842`; `EZPlugV2`: `9058 / 1465 / 3142`).
