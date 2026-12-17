#!/bin/sh
# Headless Multi-Disc M3U Generator for Scripts Runner (Onion OS / RedOnion OS)
# Default mode: -md (one hidden folder ".Game_Name" per game)
# Credits: gotbletu, adapted by Onion Team

count_m3u="/tmp/count_m3u_$$"
ROMS_ROOT=${M3U_ROMS_ROOT:-/mnt/SDCARD/Roms}
CUE_GEN=${M3U_CUE_GEN:-/mnt/SDCARD/.tmp_update/script/cue_gen.sh}

# Target systems (edit folder names here to match /mnt/SDCARD/Roms)
DIR_LIST="PS SEGACD NEOCD PCE PCFX AMIGA SATURN MSX"

EXT_INT="cue|gdi|chd|pbp|iso|dsk"

find_discs() {
  find "$1" -maxdepth 1 ! -iname '*.m3u' -type f -iname "$2" \( -iname '*.cue' -o -iname '*.gdi' \
    -o -iname '*.chd' -o -iname '*.pbp' -o -iname '*.iso' -o -iname '*.dsk' \)
}

glob_escape() {
  printf '%s' "$1" | sed 's/[][*?\\]/\\&/g'
}

helpmsg() {
  echo "desc: create m3u playlist for multi disc games [$EXT_INT]"
  echo "usage: ${0##*/} [-md | -sd | -h]"
  echo "  -md  multiple \".Game_Name\" directories (default)"
  echo "  -sd  single \".multi-disc\" directory"
}

if [ "$1" = -h ] || [ "$1" = --help ]; then
  helpmsg
  exit 0
elif [ "$1" = -sd ]; then
  TARGETFOLDER="-sd"
else
  TARGETFOLDER="-md"
fi

echo 0 >"$count_m3u"

if [ -f "$CUE_GEN" ]; then
  sh "$CUE_GEN"
fi

if [ "$TARGETFOLDER" = -sd ]; then
  DIR_NAME=".multi-disc"
fi

for dir in $DIR_LIST; do
  full_path="$ROMS_ROOT/$dir"
  if [ -d "$full_path" ]; then
    echo "Scanning $full_path..."
    cd "$full_path" || continue

    ### TYPE 1: TitleOfGame (USA) (Disc 1).chd
    find_discs . "*([Dd][Ii][Ss][KkCc] 1).*" | while IFS= read -r line; do
      FILE_NAME="$(printf '%s' "${line%.*}" | sed 's@^\./@@' | sed 's@ ([Dd][Ii][Ss][KkCc] 1)@@g')"
      if [ "$TARGETFOLDER" = -md ]; then
        DIR_NAME=".$(printf '%s' "${line%.*}" | sed 's@^\./@@' | sed 's@ ([Dd][Ii][Ss][KkCc] 1)@@g')"
        DIR_NAME="${DIR_NAME%"${DIR_NAME##*[![:space:]]}"}"
      fi
      SEARCH_NAME="$(glob_escape "${line%.*}" | sed 's@^\./@@' | sed 's@([Dd][Ii][Ss][KkCc] 1)@([Dd][Ii][Ss][KkCc] ?)@g')"
      mkdir -p "$DIR_NAME"
      echo "  [+] $FILE_NAME.m3u -> $DIR_NAME"
      count=$(cat "$count_m3u")
      count=$((count + 1))
      echo "$count" >"$count_m3u"
      sync
      find . -maxdepth 1 ! -iname '*.m3u' -type f -iname "$SEARCH_NAME.*" -exec mv -n -- '{}' "$DIR_NAME" \;
      find_discs "$DIR_NAME" "$SEARCH_NAME*.*" | sed -e 's@^\./@@' | sort >"$FILE_NAME".m3u
    done

    ### TYPE 2: AnotherTitleOfGame (USA) (Disc 1) (Rev 2).chd
    find_discs . "*([Dd][Ii][Ss][KkCc] 1) *.*" | while IFS= read -r line; do
      FILE_NAME="$(printf '%s' "${line%.*}" | sed 's@^\./@@' | sed 's@ ([Dd][Ii][Ss][KkCc] 1)@@g')"
      if [ "$TARGETFOLDER" = -md ]; then
        DIR_NAME=".$(printf '%s' "${line%.*}" | sed 's@^\./@@' | sed 's@ ([Dd][Ii][Ss][KkCc] 1)@@g')"
        DIR_NAME="${DIR_NAME%"${DIR_NAME##*[![:space:]]}"}"
      fi
      SEARCH_NAME="$(glob_escape "${line%.*}" | sed 's@^\./@@' | sed 's@([Dd][Ii][Ss][KkCc] 1)@([Dd][Ii][Ss][KkCc] ?)@g')"
      mkdir -p "$DIR_NAME"
      echo "  [+] $FILE_NAME.m3u -> $DIR_NAME"
      count=$(cat "$count_m3u")
      count=$((count + 1))
      echo "$count" >"$count_m3u"
      sync
      find . -maxdepth 1 ! -iname '*.m3u' -type f -iname "$SEARCH_NAME.*" -exec mv -n -- '{}' "$DIR_NAME" \;
      find_discs "$DIR_NAME" "$SEARCH_NAME*.*" | sed -e 's@^\./@@' | sort >"$FILE_NAME".m3u
    done

    ### TYPE 3: AmstradMSXTitleOfGame (19xx)(Developer)(Disc 1 of 3).dsk
    find_discs . "*([Dd][Ii][Ss][KkCc] 1 of ?).*" | while IFS= read -r line; do
      FILE_NAME="$(printf '%s' "${line%.*}" | sed 's@^\./@@' | sed 's@([Dd][Ii][Ss][KkCc] 1 of .*)@@g')"
      if [ ! -f "$FILE_NAME.m3u" ]; then
        FILE_NAME="${FILE_NAME%"${FILE_NAME##*[![:space:]]}"}"
      fi
      if [ "$TARGETFOLDER" = -md ]; then
        DIR_NAME=".$(printf '%s' "${line%.*}" | sed 's@^\./@@' | sed 's@([Dd][Ii][Ss][KkCc] 1 of .*)@@g')"
        DIR_NAME="${DIR_NAME%"${DIR_NAME##*[![:space:]]}"}"
      fi
      SEARCH_NAME="$(glob_escape "${line%.*}" | sed 's@^\./@@' | sed 's@([Dd][Ii][Ss][KkCc] 1 of@([Dd][Ii][Ss][KkCc] ? of@g')"
      mkdir -p "$DIR_NAME"
      echo "  [+] $FILE_NAME.m3u -> $DIR_NAME"
      count=$(cat "$count_m3u")
      count=$((count + 1))
      echo "$count" >"$count_m3u"
      sync
      find . -maxdepth 1 ! -iname '*.m3u' -type f -iname "$SEARCH_NAME*.*" -exec mv -n -- '{}' "$DIR_NAME" \;
      find_discs "$DIR_NAME" "$SEARCH_NAME*.*" | sed -e 's@^\./@@' | sort >"$FILE_NAME".m3u
    done
  fi
done

total=$(cat "$count_m3u")
rm -f "$count_m3u"
echo "Done: $total playlist(s) created."
