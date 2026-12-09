# P3 first increment evidence

Hosted x86_64 Workbench at AROS cf305037adbc34dbe47cc1777f2a560eda58232d,
256 MiB, GCC 10.5.0 and the boot image Developer sysroot. The native
test uses the experimental v4 inference and D3/D4 agents SDKs. MCP is
absent. The application implementation remains the accepted P2 baseline.

| Artifact | SHA-256 |
|---|---|
| inference.library | a524c174bda33d61dd161ed7a6f42933dc0810c2d5a31bd6b6a656b6d6ce62ee |
| agents.library | 554114248ce07078ca581da3b40a2a3e71a6180a15a75082c74a913edc3cc107 |
| Locally generated LIF model | f44987f39b856e35702bdcf577556963e0c00e731d74a1637409179913183bcd |

In the recorded run, synchronous batches over 2,000 ticks took
50 ms total (worst batch 10 ms) and async submission-to-result runs
over 2,000 ticks took 255 ms total (worst batch 45 ms). The guest
EClock reports 200 Hz, and async includes scheduling, wake-up and
receipt handling. These coarse observations do not set latency
guarantees. Guest free memory fell by 483,328 bytes after model
load, did not resolve the session allocation, and ended 8,416 bytes
below pre-load after release. That measurement includes guest
suballocation and allocator/runtime effects. Persistent leaks and
peak usage cannot be inferred from the snapshots. The artifact measured
491,796 bytes; the host descriptor requested 491,998 bytes and the
host session 15,674 bytes. No Workbench input latency or native stack
high-water was measured here.

[Compact native log](native-summary.log) · [Desktop controls](reference-controllers.log)
· [Android controls](android-controllers.log)

## Reproduction

Use a clean external desktop checkout at 9274909 and aros-inference
at 117dfc0. For the E2 tape replay use CPython 3.11.15, NumPy 2.2.6,
OPENBLAS_NUM_THREADS=1 and OMP_NUM_THREADS=1. Use a scratch directory
outside the repository for generated model, stimulus plan, tape and
rate logs. The host test resolves the E2 converter from the external
inference checkout.

```sh
PYTHONDONTWRITEBYTECODE=1 python tests/cognition/prepare.py \
    /path/to/aros-inference /path/to/pinned-pestinha /path/to/private-scratch
PYTHONDONTWRITEBYTECODE=1 python tests/cognition/controllers.py /path/to/pinned-pestinha
PYTHONDONTWRITEBYTECODE=1 python tests/cognition/controllers.py /path/to/android-at-8d5c674
```

Use the private output lif-host.so and the same pinned desktop checkout
with the [E2 tape generator and host replay](https://github.com/JJDSNT/aros-inference/blob/117dfc0/tests/e2/README.md)
for the spike/refractory control. The native summary from hosted.sh is
separate. Set AROS_CC, AROS_DEVELOPER, AGENTS_INCLUDE, INFERENCE_INCLUDE,
AGENTS_LIBRARY, INFERENCE_LIBRARY and LIF_CONTROL to the matching
compiler, SDKs, modules and original synthetic E2 control artifact.
Run with a disposable image and no MCP.

```sh
xvfb-run -a -s "-screen 0 1024x768x24 -nolisten tcp" \
    sh tests/cognition/hosted.sh /path/to/scratch-AROS /path/to/private-scratch
```
