#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare public native rates to the seeded host engine, and emit a compact record."""
import json
import math
from pathlib import Path
import sys

expected = json.loads(Path(sys.argv[1]).read_text())
lines = Path(sys.argv[2]).read_text().splitlines()
observed = [[float(rate) for rate in line.split()[1:]] for line in lines if line.startswith("RATES ")]
if len(expected) != 6 or len(observed) != len(expected) or any(
    len(a) != 55 or len(b) != 55 for a, b in zip(expected, observed)
):
    raise SystemExit("missing stage or population")
errors = [abs(a - b) for wanted, got in zip(expected, observed) for a, b in zip(wanted, got)]
if any(not math.isfinite(error) or error > 1e-11 for error in errors):
    raise SystemExit("seeded native rates differ from the host oracle")
if any(line.startswith("FAIL") for line in lines) or "rc 0" not in lines:
    raise SystemExit("native test failed")
for prefix in ("METRIC free_before=", "METRIC ticks=", "PASS seeded sync/async replay",
               "D3 original status=65", "D3 synthetic status=0", "PASS D3"):
    if not any(line.startswith(prefix) for line in lines):
        raise SystemExit(f"missing marker: {prefix}")
print(f"PASS seeded host/native stages={len(expected)} rates={len(errors)} max_abs={max(errors):.17g}")
for line in lines:
    if not line.startswith("RATES "):
        print(line)
