#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
set -eu
: "${AROS_CC:?set the path to x86_64-aros-gcc}"
: "${AROS_DEVELOPER:?set the Developer directory from the boot image}"
root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
output=${1:-"$root/build/Kitty"}
[ "$("$AROS_CC" -dumpmachine)" = x86_64-aros ]
startup=$("$AROS_CC" --sysroot="$AROS_DEVELOPER" -print-file-name=startup.o)
case "$(realpath "$startup")" in
    "$(realpath "$AROS_DEVELOPER")"/lib/startup.o) ;;
    *) echo "The compiler selected a startup object outside the image SDK" >&2; exit 1 ;;
esac
mkdir -p "$(dirname "$output")"
if [ -n "${AGENTS_INCLUDE:-}" ]; then
    set -- -DKITTY_AGENTS -I"$AGENTS_INCLUDE"
else
    set --
fi
"$AROS_CC" --sysroot="$AROS_DEVELOPER" -std=gnu11 -O2 -Wall -Wextra -Werror \
    "$@" "$root/src/main.c" "$root/src/mind.c" "$root/src/body.c" "$root/src/coord.c" -o "$output"
