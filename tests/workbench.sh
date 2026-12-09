#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# Run under xvfb-run. GUEST must be a dedicated writable copy of the image.
set -eu
: "${AROS_CC:?set the path to x86_64-aros-gcc}"
: "${AROS_DEVELOPER:?set the Developer directory from the boot image}"
guest=$(realpath "${1:?scratch AROS image}")
out=$(realpath -m "${2:?new evidence directory}")
root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
mkdir "$out"
mkdir -p "$guest/out"
if [ -e "$guest/out/alpha.log" ] || [ -e "$guest/out/done" ]; then
    echo "Use a fresh scratch guest" >&2
    exit 1
fi
sh "$root/scripts/build.sh" "$guest/C/Kitty"
"$AROS_CC" --sysroot="$AROS_DEVELOPER" -std=gnu11 -O2 -Wall -Wextra -Werror \
    "$root/tests/witness.c" -o "$guest/C/Witness"
"$AROS_CC" --sysroot="$AROS_DEVELOPER" -std=gnu11 -O2 -Wall -Wextra -Werror \
    "$root/tests/surface-budget.c" -o "$guest/C/SurfaceBudget"
cd "$guest"
cat > S/User-Startup <<'GUEST'
Run >NIL: Execute S:kitty-tests
GUEST
cat > S/kitty-tests <<'GUEST'
FailAt 21
Wait 3
Echo >SYS:out/prefs "intentionally corrupt"
Run >NIL: C:Witness >SYS:out/witness.log
Wait 1
C:Kitty alpha SYS:out/prefs 240 >SYS:out/alpha.log
Echo >>SYS:out/alpha.log "rc $RC"
Copy SYS:out/prefs SYS:out/recovered.prefs
Echo >SYS:out/prefs "KITTY1 90 68"
C:Kitty plain SYS:out/prefs 240 >SYS:out/plain.log
Echo >>SYS:out/plain.log "rc $RC"
Execute S:kitty-cycles
Run >NIL: C:SurfaceBudget >SYS:out/budget.log
Wait 1
C:Kitty auto SYS:out/prefs 2 >SYS:out/fallback.log
Echo >>SYS:out/fallback.log "rc $RC"
Wait 4
Echo >SYS:out/done done
Wait 2
Shutdown
GUEST
for i in $(seq 1 20); do
    mode=plain
    if [ "$((i % 2))" -eq 1 ]; then mode=alpha; fi
    printf 'C:Kitty %s SYS:out/prefs 2 >>SYS:out/cycles.log\n' "$mode"
    printf 'Echo >>SYS:out/cycles.log "cycle %s rc $RC"\n' "$i"
done > S/kitty-cycles
timeout 70 boot/linux/AROSBootstrap >"$out/bootstrap.log" 2>&1 &
boot=$!
trap 'kill "$boot" 2>/dev/null || true' EXIT
wait_for() {
    for n in $(seq 1 400); do
        if grep -q "$2" "$1" 2>/dev/null; then return; fi
        sleep .05
    done
    echo "Missing marker $2 in $1" >&2
    exit 1
}
shot() {
    import -window root -crop 800x600+0+0 +repage "$out/$1.png"
}
wait_for out/alpha.log initial
shot workbench-alpha
xdotool mousemove 97 78 click 1
xdotool mousemove 156 131 mousedown 1
sleep .25
xdotool mousemove 209 158
sleep .3
xdotool mouseup 1
sleep .25
shot workbench-drag
xdotool mousemove 209 158 click 2
sleep .45
shot workbench-hidden
sleep 2
shot workbench-restored
xdotool mousemove 272 109 click 1
wait_for out/plain.log initial
shot workbench-plain
xdotool mousemove 97 110 click 1
xdotool mousemove 160 75 mousedown 1
sleep .25
xdotool mousemove 200 95
sleep .25
xdotool mouseup 1
sleep .35
shot workbench-plain-moved
xdotool mousemove 196 145 click 2
sleep .35
shot plain-hidden
sleep 2
shot plain-restored
xdotool mousemove 140 101 click 1
wait "$boot"
cp out/alpha.log out/plain.log out/witness.log out/cycles.log out/recovered.prefs out/budget.log out/fallback.log "$out/"
grep -q '^preferences: invalid, using defaults$' "$out/alpha.log"
grep -q '^initial=90,68 active=0$' "$out/alpha.log"
grep -q '^initial=90,68 active=0$' "$out/plain.log"
grep -q '^witness press screen=97,78$' "$out/witness.log"
grep -Eq '^input presses=1 drags=[1-9]' "$out/alpha.log"
grep -Eq '^position=1[34][0-9],9[0-9] ticks=' "$out/alpha.log"
grep -Eq '^position=1[234][0-9],8[0-9] ticks=' "$out/plain.log"
grep -Eq 'hide=1 restore=1$' "$out/alpha.log"
grep -Eq 'hide=1 restore=1$' "$out/plain.log"
grep -Eq '^position=.* ticks=[0-9]{1,2}$' "$out/alpha.log"
[ "$(grep -c '^cycle .* rc 0$' "$out/cycles.log")" -eq 20 ]
[ "$(grep -c 'signals_balanced=1 rc=0' "$out/cycles.log")" -eq 20 ]
grep -q '^rc 0$' "$out/alpha.log"
grep -q '^rc 0$' "$out/plain.log"
grep -q '^budget fixture released$' "$out/budget.log"
grep -q '^alpha: composited window unavailable$' "$out/fallback.log"
grep -q '^profile=plain$' "$out/fallback.log"
grep -q '^rc 0$' "$out/fallback.log"
