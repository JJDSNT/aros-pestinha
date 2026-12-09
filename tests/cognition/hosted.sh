#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
set -eu
: "${AROS_CC:?x86_64-aros-gcc}"
: "${AROS_DEVELOPER:?matching image Developer directory}"
: "${AGENTS_INCLUDE:?generated D4 SDK}"
: "${INFERENCE_INCLUDE:?generated v4 SDK}"
: "${AGENTS_LIBRARY:?qualified agents.library}"
: "${INFERENCE_LIBRARY:?qualified inference.library}"
: "${LIF_CONTROL:?synthetic E2 control artifact}"
guest=$(realpath "${1:?scratch AROS image}")
data=$(realpath "${2:?private directory from prepare.py}")
root=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
if [ -e "$guest/out/p3-private.log" ] || [ -e "$guest/Libs/mcp.library" ]; then
    echo "Use a fresh scratch guest without MCP" >&2
    exit 1
fi
[ "$("$AROS_CC" -dumpmachine)" = x86_64-aros ]
startup=$("$AROS_CC" --sysroot="$AROS_DEVELOPER" -print-file-name=startup.o)
[ "$(realpath "$startup")" = "$(realpath "$AROS_DEVELOPER")/lib/startup.o" ]
"$AROS_CC" --sysroot="$AROS_DEVELOPER" -std=gnu11 -O2 -Wall -Wextra -Werror \
    -I"$AGENTS_INCLUDE" -I"$INFERENCE_INCLUDE" "$root/native.c" -o "$guest/C/P3Test"
mkdir -p "$guest/out"
cp "$AGENTS_LIBRARY" "$guest/Libs/agents.library"
cp "$INFERENCE_LIBRARY" "$guest/Libs/inference.library"
cp "$LIF_CONTROL" "$guest/synthetic.lif"
cp "$data/pestinha.lif" "$data/plan.txt" "$guest/"
printf '%s\n' 'Run >NIL: Execute S:kitty-cognition' >"$guest/S/User-Startup"
cat >"$guest/S/kitty-cognition" <<'GUEST'
FailAt 21
Wait 3
C:P3Test SYS:pestinha.lif SYS:plan.txt SYS:synthetic.lif >SYS:out/p3-private.log
Echo >>SYS:out/p3-private.log "rc $RC"
Wait 1
Shutdown
GUEST
cd "$guest"
timeout 60 boot/linux/AROSBootstrap >"$data/bootstrap.log" 2>&1
python3 "$root/compare.py" "$data/expected.json" out/p3-private.log
