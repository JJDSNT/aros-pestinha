# Current state

P0 and P1 are accepted. P1 qualification is limited to hosted x86_64.
P2 is accepted in the documented hosted profile. P3 is authorized under
ISSUE-0003, with deterministic behavior retained as control and fallback. P1 runs a deterministic native Kitty
on hosted Workbench with original provisional art. Both graphics profiles
passed the native interaction and repeated lifecycle controls.
[Evidence](../docs/evidence/p1-hosted/README.md) [Build and test](../docs/build-and-test.md) ·
[Rights](issues/ISSUE-0001.md) · [Graphics](issues/ISSUE-0002.md)

The [Android review](../docs/android-port-review.md) pins the release
source with the original Python brain and native Java body/world.
P3 begins with the existing host trajectory comparison on the original
network, then requires native and behavior validation.
[Integration evidence](../docs/agent-integration-review.md)

Inference E5 and agents D4 remain accepted. E6 and MCP expansion remain
paused. ISSUE-0003 stays linked to P2 and the optional P3/P4 experiments.

P2 at c5fac3e passed direct, D1 and D2 comparison, persistence,
and deferred lifecycle handling while the Workbench continues to
process input. The maintainer accepted these results within the hosted scope. The tested path
required no sibling library changes. [Implementation and limits](../docs/p2-agent-qualification.md)

P3 first increment validated the full original model through the inference
SDK. D3 rejected its 30-input/55-output shape at the current vector limit;
the same context accepted a small control. Workbench cognition remains a
next gate. [Evidence and proposed interventions](../docs/p3-cognitive-investigation.md)
