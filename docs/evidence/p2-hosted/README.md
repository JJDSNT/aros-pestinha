# P2 hosted evidence

The maintainer accepted P2 at c5fac3e within the hosted scope below.

The Workbench experiment used the [P1 matched image](../p1-hosted/README.md)
and agents.library v4 from the accepted D4 hosted build at 4e9bdb9.
The experiment used its D1/D2 vectors. Neither inference.library nor
mcp.library was present in the guest.

- agents.library SHA-256 `554114248ce07078ca581da3b40a2a3e71a6180a15a75082c74a913edc3cc107`
- Kitty with D1/D2 support SHA-256 `341ea1e0381d8008691c657acd4212735978818852651c59d13e1473bc830fd4`

| Control | Observed result |
|---|---|
| Direct, D1, D2 | Same behavior digest 9bec628b and settled position (94,68) over 165 ticks with identical starting state. [Direct](p2-direct.log) · [D1](p2-d1.log) · [D2 with held probe](p2-d2.log) |
| Persistence | A KITTY1 input migrated to stable local key kitty with KITTY2. A fresh D2 instance restored position (94,68), phase 5, offset 4 and direction 1. [Snapshot](p2-snapshot) · [Restart](p2-restart.log) |
| Saturation and cancellation | Probe held work from tick 2. Admission refused at 12. Cancellation at 20 left an unknown effect and a nonquiescent result. The late reply at 30 clarified no effect without rewriting the cancelled outcome. At that point, a retained result still blocked admission. Release at 40 restored capacity, demonstrated by readmission at 42. [Trace](p2-d2.log) |
| Interaction and teardown | The body handled clicks at ticks 2 and 30 during pending and retained states. A separate close at tick 2 cancelled and drained the pending work. Every run returned zero and restored its allocated signal mask. [Input](p2-ui.log) · [Close](p2-close.log) |

| While a request is pending | While a terminal result is retained |
|---|---|
| ![Kitty responding on the Workbench while a request is pending](kitty-pending.png) | ![Kitty responding on the Workbench while an operation result is retained](kitty-retained.png) |

This evidence uses a deterministic local test provider. Goal selection,
policy, physical desktop interaction and state storage are application
responsibilities. It demonstrates neither latency bounds nor forced
task removal recovery. The full-path stack, constrained memory, SMP,
independent SDKs and physical m68k remain unqualified.

The P1 Workbench script also passed with the standalone P2 build and
all three libraries absent. Alpha and plain interaction, corrupted-state
recovery, 20 balanced open/close cycles and the compositing-budget
fallback all passed. The standalone binary was 51,336 bytes and the
optional-coordinator build was 59,216 bytes. These are file sizes.
The standalone SHA-256 was
`b0b7e13d56c4e30bf55ddb8acdc7949509e984a82cae242a0c65a8c15a5644d0`.
[Direct regression logs](direct-regression/)
