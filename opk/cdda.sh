#!/bin/sh
# Cataclysm: Dark Days Ahead 0.C — RetroFW 2.4+ (RS-97 Plus)
HERE="$(dirname "$0")"
cd "$HERE" || exit 1
HERE="$(pwd)"

export HOME="${HOME:-/home/retrofw}"
export SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-retrofw}"
export SDL_AUDIODRIVER="${SDL_AUDIODRIVER:-dsp}"
export SDL_FBDEV="${SDL_FBDEV:-/dev/fb0}"
export MALLOC_ARENA_MAX=2
export LD_LIBRARY_PATH="$HERE/libs:${LD_LIBRARY_PATH}"

USERDIR="${HOME}/.cataclysm-dda"
mkdir -p "$USERDIR/save" "$USERDIR/config" "$USERDIR/memorial" \
         "$USERDIR/templates" "$USERDIR/graveyard" 2>/dev/null

# Refresh bundled font config only if missing or changed.
if [ -f "$HERE/data/fontdata.json" ]; then
  if ! cmp -s "$HERE/data/fontdata.json" "$USERDIR/config/fonts.json" 2>/dev/null; then
    cp "$HERE/data/fontdata.json" "$USERDIR/config/fonts.json" 2>/dev/null || true
  fi
fi
rm -f "$USERDIR/config/fontlist.txt" 2>/dev/null || true

LOG="$USERDIR/launch.log"
if ! (: > "$LOG") 2>/dev/null; then
  LOG="/tmp/cdda.log"
fi

{
  echo "==== $(date) ===="
  echo "HERE=$HERE"
  echo "HOME=$HOME"
  echo "pwd=$(pwd)"
  echo "LD_LIBRARY_PATH=$LD_LIBRARY_PATH"
  ls -l "$HERE/cataclysm" "$HERE/libs" 2>&1
  echo "--- starting ---"
} > "$LOG" 2>/dev/null
[ "$LOG" != "/tmp/cdda.log" ] && cp "$LOG" /tmp/cdda.log 2>/dev/null

./cataclysm --userdir "$USERDIR/" >> "$LOG" 2>&1
rc=$?
echo "EXIT:$rc" >> "$LOG" 2>/dev/null
[ "$LOG" != "/tmp/cdda.log" ] && cp "$LOG" /tmp/cdda.log 2>/dev/null
exit $rc
