#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Run under Xvfb with a dedicated writable copy of the hosted guest.
set -eu
: "${AGENTS_INCLUDE:?set the staged agents include directory}"
: "${AGENTS_LIBRARY:?set the matching tested agents.library}"
guest=$(realpath "${1:?scratch AROS image}")
out=$(realpath -m "${2:?new evidence directory}")
root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
mkdir "$out"
mkdir -p "$guest/out"
if [ -e "$guest/out/p2-direct.log" ] || [ -e "$guest/out/p2-done" ]; then
    echo "Use a fresh scratch guest" >&2
    exit 1
fi
if [ -e "$guest/Libs/inference.library" ] || [ -e "$guest/Libs/mcp.library" ]; then
    echo "Use a scratch guest without inference or MCP" >&2
    exit 1
fi
sh "$root/scripts/build.sh" "$guest/C/Kitty"
cp "$AGENTS_LIBRARY" "$guest/Libs/agents.library"
cd "$guest"
printf '%s\n' 'Run >NIL: Execute S:kitty-agents' > S/User-Startup
cat > S/kitty-agents <<'GUEST'
FailAt 21
Wait 3
Echo >SYS:out/p2prefs "KITTY1 90 68"
C:Kitty alpha SYS:out/p2prefs 165 direct >SYS:out/p2-direct.log
Echo >>SYS:out/p2-direct.log "rc $RC"
Echo >SYS:out/p2prefs "KITTY1 90 68"
C:Kitty alpha SYS:out/p2prefs 165 d1 >SYS:out/p2-d1.log
Echo >>SYS:out/p2-d1.log "rc $RC"
Echo >SYS:out/p2prefs "KITTY1 90 68"
C:Kitty alpha SYS:out/p2prefs 165 d2-probe >SYS:out/p2-d2.log
Echo >>SYS:out/p2-d2.log "rc $RC"
Copy SYS:out/p2prefs SYS:out/p2-snapshot
C:Kitty alpha SYS:out/p2prefs 1 d2 >SYS:out/p2-restart.log
Echo >>SYS:out/p2-restart.log "rc $RC"
Echo >SYS:out/p2prefs "KITTY1 90 68"
C:Kitty alpha SYS:out/p2prefs 85 d2-probe >SYS:out/p2-ui.log
Echo >>SYS:out/p2-ui.log "rc $RC"
Echo >SYS:out/p2prefs "KITTY1 90 68"
C:Kitty alpha SYS:out/p2prefs 85 d2-probe >SYS:out/p2-close.log
Echo >>SYS:out/p2-close.log "rc $RC"
Echo >SYS:out/p2-done done
Wait 2
Shutdown
GUEST
timeout 90 boot/linux/AROSBootstrap >"$out/bootstrap.log" 2>&1 &
boot=$!
trap 'kill "$boot" 2>/dev/null || true' EXIT
wait_for() {
    for i in $(seq 1 "$3"); do
        if grep -q "$2" "$1" 2>/dev/null; then return; fi
        sleep .05
    done
    echo "Missing marker $2 in $1" >&2
    exit 1
}
wait_for out/p2-ui.log 'tick=2 pending=1' 900
xdotool mousemove 156 131 click 1
import -window root -crop 800x600+0+0 +repage "$out/kitty-pending.png"
wait_for out/p2-ui.log 'tick=30 late_reply_quiescent_retained=1' 100
xdotool mousemove 156 131 click 1
import -window root -crop 800x600+0+0 +repage "$out/kitty-retained.png"
wait_for out/p2-close.log 'tick=2 pending=1' 200
xdotool mousemove 219 82 click 1
wait "$boot"
cp out/p2-*.log out/p2-snapshot "$out/"
for case in direct d1 d2 restart ui close; do
    grep -q '^rc 0$' "$out/p2-$case.log"
    grep -q 'signals_balanced=1 rc=0$' "$out/p2-$case.log"
done
for case in direct d1 d2; do
    grep -E '^(trace|position)=' "$out/p2-$case.log" >"$out/$case.trajectory"
done
cmp "$out/direct.trajectory" "$out/d1.trajectory"
cmp "$out/direct.trajectory" "$out/d2.trajectory"
for check in pending saturated cancelled_nonquiescent late_reply_quiescent_retained released readmitted; do
    grep -q " $check=1$" "$out/p2-d2.log"
done
grep -Eq '^interaction tick=([2-9]|1[0-9])$' "$out/p2-ui.log"
grep -Eq '^interaction tick=3[0-9]$' "$out/p2-ui.log"
grep -q '^probe: close drained pending work$' "$out/p2-close.log"
grep -q '^character=kitty execution=2 phase=5 ' "$out/p2-restart.log"
