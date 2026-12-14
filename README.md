# Scripts Runner for Miyoo Mini

A lightweight native SDL 1.2 GUI application for running shell maintenance scripts directly on Miyoo Mini / Miyoo Mini Flip (Onion OS / RedOnion OS) without terminal virtual keyboard popups.

## Features

- Native dark GUI with embedded 8x8 pixel font (no external font dependencies)
- Automatic 180-degree display rotation for Miyoo Mini panels
- Auto-scans `App/ScriptsRunner/scripts/*.sh` at launch (no rebuild required when adding scripts)
- Includes a `Run All Scripts` option with real-time color-coded log output and scrolling
- Full hardware button support (D-Pad, A, B, Menu)

## Included Maintenance Scripts

- `labels_fixer.sh`: Standardizes console labels in `Emu/*/config.json`
- `n64_cleaner.sh`: Removes specified `App/*/config.json` files for N64 ports
- `ports_cleaner.sh`: Removes default subdirectories in `Roms/PORTS/Shortcuts` and cleans `Imgs`/`Manuals`

## Installation

1. Download `ScriptsRunner-v1.0.0.zip` from the **Releases** page.
2. Extract the archive directly to the root of your SD card (merges into `/mnt/SDCARD/App/ScriptsRunner/`).
3. Launch **Apps** -> **Scripts Runner** on the device.

## Controls

| Screen | Button | Action |
| :--- | :--- | :--- |
| Menu | D-Pad Up / Down | Navigate items |
| Menu | A / Start | Run selected script |
| Menu | B / Menu | Exit application |
| Log Output | D-Pad Up / Down | Scroll output |
| Log Output | A / B / Menu | Return to menu |

## Adding Custom Scripts

Place any POSIX-compliant `.sh` file inside `App/ScriptsRunner/scripts/`.
Ensure all scripts use `#!/bin/sh`, UTF-8 encoding (without BOM), and **LF** line endings.

## Building from Source

Requires Docker Desktop on Windows (PowerShell):

```powershell
.\build.ps1 -Version 1.0.0
```

The release archive will be generated at dist/ScriptsRunner-v1.0.0.zip.