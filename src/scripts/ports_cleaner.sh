#!/bin/sh
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SD_ROOT="$(cd "$SCRIPT_DIR/../../.." && pwd)"
PORTS_DIR="$SD_ROOT/Roms/PORTS"
SHORTCUTS_DIR="$PORTS_DIR/Shortcuts"

if [ ! -d "$PORTS_DIR" ]; then
    echo "ERROR: Directory not found: $PORTS_DIR"
    exit 1
fi

# 1. Remove all subdirectories inside Roms/PORTS/Shortcuts (keep root files)
if [ -d "$SHORTCUTS_DIR" ]; then
    for dir in "$SHORTCUTS_DIR"/*/; do
        [ -d "$dir" ] || continue
        rm -rf "$dir"
        echo "REMOVED: $dir"
    done
fi

# 2. Clean all files inside Imgs and Manuals (keep empty directories)
clean_dir() {
    if [ -d "$1" ]; then
        rm -rf "$1"/*
        echo "CLEANED: $1"
    fi
}

clean_dir "$PORTS_DIR/Imgs"
clean_dir "$PORTS_DIR/Manuals"