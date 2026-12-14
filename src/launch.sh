#!/bin/sh
APP_DIR="$(cd "$(dirname "$0")" && pwd)"
export LD_LIBRARY_PATH="$APP_DIR:/mnt/SDCARD/miyoo/lib:/mnt/SDCARD/.tmp_update/lib:/customer/lib:/lib:$LD_LIBRARY_PATH"
cd "$APP_DIR" || exit 1
exec "$APP_DIR/scripts_runner" "$APP_DIR/scripts"