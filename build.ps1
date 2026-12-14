param([string]$Version = "1.0.0")

$ErrorActionPreference = "Stop"
$OutDir = "dist/App/ScriptsRunner"

Remove-Item -Recurse -Force dist -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

docker run --rm --platform linux/arm/v7 -v "${PWD}:/work" -w /work debian:buster-slim sh -c `
  "printf 'deb http://archive.debian.org/debian buster main\ndeb http://archive.debian.org/debian-security buster/updates main\n' > /etc/apt/sources.list && apt-get -o Acquire::Check-Valid-Until=false update && apt-get install -y --no-install-recommends gcc libc6-dev libsdl1.2-dev && gcc -O2 -Wall -Wextra src/main.c -o $OutDir/scripts_runner -lSDL"

Copy-Item src/config.json, src/icon.png, src/launch.sh, src/scripts -Destination $OutDir -Recurse -Force
Compress-Archive -Path dist/App -DestinationPath "dist/ScriptsRunner-v$Version.zip" -Force