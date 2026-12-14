#!/bin/sh
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SD_ROOT="$(cd "$SCRIPT_DIR/../../.." && pwd)"
EMU_DIR="$SD_ROOT/Emu"

if [ ! -d "$EMU_DIR" ]; then
    echo "ERROR: Directory not found: $EMU_DIR"
    exit 1
fi

set_label() {
    folder="$1"
    label="$2"
    cfg="$EMU_DIR/$folder/config.json"

    if [ ! -f "$cfg" ]; then
        echo "SKIPPED: $folder"
        return
    fi

    tmp="$cfg.tmp"
    if sed "s/\"label\"[[:space:]]*:[[:space:]]*\"[^\"]*\"/\"label\": \"$label\"/" "$cfg" > "$tmp" && [ -s "$tmp" ]; then
        mv -f "$tmp" "$cfg"
        echo "UPDATED: $folder -> $label"
    else
        rm -f "$tmp"
        echo "ERROR: $folder"
    fi
}

set_label "GB"      "Game Boy"
set_label "GBC"     "Game Boy Color"
set_label "GBA"     "Game Boy Advance"
set_label "NDS"     "Nintendo DS"
set_label "FC"      "Famicom"
set_label "SFC"     "Super Famicom"
set_label "N64"     "Nintendo 64"
set_label "PSX"     "PlayStation"
set_label "GG"      "Game Gear"
set_label "MS"      "Master System"
set_label "MD"      "Mega Drive"
set_label "SATURN"  "Saturn"
set_label "NGP"     "Neo Geo Pocket"
set_label "WS"      "WonderSwan"
set_label "PCE"     "PC Engine"
set_label "MSX"     "MSX"
set_label "ARCADE"  "Arcade"
set_label "JAVA"    "Java 2 Micro Edition"
set_label "PICO-8"  "PICO-8"
set_label "EASYRPG" "RPG Maker"
set_label "PORTS"   "Ports Collection"

sync