#!/bin/sh
SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
SD_ROOT="$(cd "$SCRIPT_DIR/../../.." && pwd)"
APP_DIR="$SD_ROOT/App"

if [ ! -d "$APP_DIR" ]; then
    echo "ERROR: Directory not found: $APP_DIR"
    exit 1
fi

# Remove config.json for listed N64 apps
while IFS= read -r game; do
    case "$game" in
        ""|\#*) continue ;;
    esac

    cfg="$APP_DIR/$game/config.json"
    if [ -f "$cfg" ]; then
        rm -f "$cfg"
        echo "REMOVED: $game"
    else
        echo "SKIPPED: $game"
    fi
done << 'EOF'
BanjoKazooie
DrMario64
NewTetris
Pilotwings64
MajorasMask
HarvestMoon64
PerfectDark
MarioKart64
DiddyKongRacing
OcarinaOfTime
GoldenEye
FZeroX
StarFox64
PaperMario
SuperSmashBros
SuperMario64
EOF