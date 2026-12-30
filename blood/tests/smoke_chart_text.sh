#!/usr/bin/env bash
# Xvfb smoke for the Arbor chart text overlay (ring center total + treemap
# item labels, truncation and contrast ink).
#
# The blood-gtk v0.4.0 canvas command buffer has no text primitive, so the
# Blood side packs label descriptors (src/charttext.blood) and the worktree
# gioextra Cairo shim draws them on a hooked GtkDrawingArea. The shim also
# writes the last frame's resolved labels to $ARBOR_CHART_TEXT_DUMP; this
# script drives the real GTK4 app under a private Xvfb/dbus session and
# asserts on that dump plus PNG screenshots.
#
# Usage: tests/smoke_chart_text.sh
# Env:
#   BIN        app binary (default: <blood>/arbor; built if missing)
#   EVIDENCE   directory for PNG/dump/log output (default: a temp dir)
#   DISP       X display to use (default: auto-pick :2xx)
#
# Exit codes: 0 pass, 1 failure, 77 GUI tooling unavailable (skip).
set -u

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
BLOOD_DIR=$(CDPATH= cd -- "$SCRIPT_DIR/.." && pwd)
BIN="${BIN:-$BLOOD_DIR/arbor}"

for tool in Xvfb dbus-daemon xdotool import; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "SKIP: $tool not available; chart text GUI smoke cannot run"
        exit 77
    fi
done

if [ ! -x "$BIN" ]; then
    if command -v blood >/dev/null 2>&1; then
        echo "==> $BIN missing; building release binary"
        ( cd "$BLOOD_DIR" && \
          TMPDIR="${TMPDIR:-/var/cache/zstd5/tmp}" BLOOD_JOBS=2 \
          flock -w 420 /tmp/ai-agent/arbor-build.lock \
          nice -n 19 ionice -c3 blood build --release arbor.main -o arbor ) || {
            echo "FAIL: could not build $BIN"; exit 1; }
    else
        echo "FAIL: BIN=$BIN not found and blood CLI unavailable"; exit 1
    fi
fi

WORK=$(mktemp -d /tmp/arbor-chart-smoke.XXXXXX)
EVIDENCE="${EVIDENCE:-$WORK}"
mkdir -p "$EVIDENCE"
FIX="$WORK/fixture-basic"
mkdir -p "$FIX/large" "$FIX/docs"
# Sparse files: apparent sizes drive the treemap without writing 100+ MB.
truncate -s 67108864 "$FIX/large/big-64MiB.bin"
truncate -s 33554432 "$FIX/large/big-32MiB.bin"
truncate -s 10485760 "$FIX/large/big-10MB.bin"
head -c 200000 /dev/urandom > "$FIX/docs/report.txt"
head -c 12000 /dev/urandom > "$FIX/docs/notes.txt"
head -c 4096 /dev/urandom > "$FIX/sparse-10MiB.bin"
head -c 4096 /dev/urandom > "$FIX/long-name-LLLLLLLLLLLLLLLL.bin"

HOME_DIR="$WORK/home"
STATE_DIR="$HOME_DIR/.local/state/arbor"
mkdir -p "$STATE_DIR" "$HOME_DIR/.config" "$HOME_DIR/.cache" "$WORK/run"
cat > "$STATE_DIR/state.json" <<'JSON'
{"recents":[],"ignored":[],"recursive_mounts":false,"show_chart":true,"cache_scans":true,"window_size":{"width":960,"height":600}}
JSON

DISP="${DISP:-:$((220 + RANDOM % 60))}"
BUS_SOCK="$WORK/run/bus"
cat > "$WORK/run/bus.conf" <<EOF
<!DOCTYPE busconfig PUBLIC "-//freedesktop//DTD D-Bus Bus Configuration 1.0//EN"
 "http://www.freedesktop.org/standards/dbus/1.0/busconfig.dtd">
<busconfig>
  <type>session</type>
  <listen>unix:path=$BUS_SOCK</listen>
  <auth>EXTERNAL</auth>
  <policy context="default">
    <allow send_destination="*" eavesdrop="true"/>
    <allow eavesdrop="true"/>
    <allow own="*"/>
  </policy>
</busconfig>
EOF

dbus-daemon --config-file="$WORK/run/bus.conf" --nofork --nopidfile >"$EVIDENCE/bus.log" 2>&1 &
BUS_PID=$!
Xvfb "$DISP" -screen 0 1280x860x24 -nolisten tcp -noreset >"$EVIDENCE/xvfb.log" 2>&1 &
XVFB_PID=$!
sleep 0.8

export DISPLAY="$DISP"
export DBUS_SESSION_BUS_ADDRESS="unix:path=$BUS_SOCK"
export HOME="$HOME_DIR"
export XDG_CONFIG_HOME="$HOME_DIR/.config"
export XDG_STATE_HOME="$HOME_DIR/.local/state"
export XDG_CACHE_HOME="$HOME_DIR/.cache"
export XDG_RUNTIME_DIR="$WORK/run"
export GSETTINGS_BACKEND=memory ARBOR_LANG=en GSK_RENDERER=cairo
export LC_ALL=C
export NO_AT_BRIDGE=1 GTK_A11Y=none
# fatal-warnings is intentionally omitted: under Xvfb+cairo the pre-existing
# GTK "gdk_frame_timings_submitted" warning can abort an otherwise healthy
# run (reproduced on the unmodified base commit too).
export G_DEBUG=fatal-criticals
export ARBOR_CHART_TEXT_DUMP="$EVIDENCE/dump-live.txt"

"$BIN" "$FIX" >"$EVIDENCE/app.log" 2>&1 &
APP=$!

cleanup() {
    kill -TERM "$APP" 2>/dev/null
    for _ in $(seq 1 20); do kill -0 "$APP" 2>/dev/null || break; sleep 0.1; done
    kill -KILL "$APP" 2>/dev/null
    kill "$XVFB_PID" "$BUS_PID" 2>/dev/null
    wait "$APP" "$XVFB_PID" "$BUS_PID" 2>/dev/null
}
trap cleanup EXIT

fail() { echo "FAIL: $*"; echo "Evidence kept in: $EVIDENCE"; exit 1; }

# Wait for the rings center label.
RINGS_DUMP="$EVIDENCE/rings-dump.txt"
for _ in $(seq 1 200); do
    kill -0 "$APP" 2>/dev/null || { cat "$EVIDENCE/app.log"; fail "app exited during scan"; }
    if grep -q '^center ' "$ARBOR_CHART_TEXT_DUMP" 2>/dev/null; then
        cp "$ARBOR_CHART_TEXT_DUMP" "$RINGS_DUMP"; break
    fi
    sleep 0.1
done
[ -s "$RINGS_DUMP" ] || fail "no ring center label was drawn"
grep -Eq '^center .*text=[0-9]' "$RINGS_DUMP" \
    || fail "center label has no size text: $(cat "$RINGS_DUMP")"
import -display "$DISP" -window root "$EVIDENCE/01-rings.png" 2>/dev/null \
    || fail "rings screenshot capture failed"

# Switch to the Treemap chart (toggle center in the fixed 960x600 layout).
WID=$(xdotool search --pid "$APP" 2>/dev/null | head -1)
TX=848; TY=483
if [ -n "$WID" ]; then
    eval "$(xdotool getwindowgeometry --shell "$WID" 2>/dev/null)"
    TX=$(( ${X:-0} + 848 )); TY=$(( ${Y:-0} + 483 ))
fi
xdotool mousemove "$TX" "$TY" click 1

TREE_DUMP="$EVIDENCE/tree-dump.txt"
for _ in $(seq 1 100); do
    if grep -q 'big-64MiB.bin' "$ARBOR_CHART_TEXT_DUMP" 2>/dev/null; then
        sleep 0.4
        cp "$ARBOR_CHART_TEXT_DUMP" "$TREE_DUMP"; break
    fi
    sleep 0.1
done
[ -s "$TREE_DUMP" ] || fail "treemap item labels never appeared"
import -display "$DISP" -window root "$EVIDENCE/02-treemap.png" 2>/dev/null \
    || fail "treemap screenshot capture failed"
grep -q 'big-32MiB.bin' "$TREE_DUMP" || fail "missing big-32MiB label"
# The narrow big-10MB tile is ellipsized rather than overflowing.
grep -q $'\xe2\x80\xa6' "$TREE_DUMP" || fail "expected an ellipsized label, got: $(cat "$TREE_DUMP")"
# The Blood contrast helper picks either reference-dark ink (0.12) on light
# tiles or near-white ink (1.00) on dark tiles; the optimal choice itself is
# unit-tested in core_tests.blood. Here we assert a valid contrast ink reaches
# the renderer (palette hue depends on sibling ordering).
INK_LINE=$(grep 'big-64MiB.bin' "$TREE_DUMP" || true)
printf '%s\n' "$INK_LINE" | grep -Eq 'ink=(0\.12,0\.12,0\.12|1\.00,1\.00,1\.00)' \
    || fail "expected a contrast ink on the big-64 tile: $(cat "$TREE_DUMP")"

for png in "$EVIDENCE/01-rings.png" "$EVIDENCE/02-treemap.png"; do
    [ -s "$png" ] || fail "missing screenshot $png"
    file "$png" | grep -q 'PNG image data' || fail "not a PNG: $png"
done

echo "PASS: chart text smoke"
echo "--- ring label ---"; grep '^center ' "$RINGS_DUMP"
echo "--- treemap labels ---"; grep '^item ' "$TREE_DUMP"
echo "Screenshots: $EVIDENCE/01-rings.png $EVIDENCE/02-treemap.png"
echo "App log: $EVIDENCE/app.log"
