# Roadmap

P0 was accepted. P1 was accepted within its hosted x86_64 qualification scope. P2 is authorized under ISSUE-0003. The P1 increment passed the hosted x86_64 graphics and lifecycle controls under ISSUE-0001 and ISSUE-0002. [Qualification](evidence/p1-hosted/README.md) The order below preserves an executable baseline at each subsequent increment.

| Stage | Deliverable | Acceptance |
|---|---|---|
| P0 Foundation | Pinned references, rights inventory, build and graphics experiment plan, integration and issue records | Review this repository. Confirm the probe inputs and permission or original authorship for any artwork before distribution. |
| P1 Native character | Small Workbench companion, idle/move/drag/reaction, hide and exit, native fallback and basic preferences | Hosted Workbench comparison covers composition on/off, focus and unrelated input, refresh, and 20 start/exit cycles with no app-owned resources outstanding. Recover from one deliberately corrupt preferences file. |
| P2 Agent behavior | Persistent local identity, transient D1 agent, bounded D2 observation and action coordination | Restart restores the expected state and recreates a live agent. Verify authority denial, overload and cancellation while UI remains responsive, with inference and MCP absent. |
| P3 Optional cognition | One SNN experiment, for example adaptation of how often the pet requests attention after repeated dismissal | Compare deterministic traces against no adaptation, define bounded change and recovery, and verify reset/save/load and the disabled or unavailable path. Qualify responsiveness with work pending before adding real desktop behavior. |
| P4 External capabilities | One user-meaningful typed tool path; add inbound use only when justified | Allow and deny explicitly, exercise unavailable service and post-send cancellation, preserve unknown effects and drain late receipts. Continue desktop animation and local decisions during a stall. Use qualified loopback first. |
| P5 Integrated qualification | Hosted run matrix, sustained operation, cost and failure analysis | Compare native-only and enabled profiles. Run scripted repeated cycles and a one-hour soak, record timing and resource deltas, and triage proven library gaps with reproduction in their owners. |

P2 supplies the first evidence for aros-agents through a paired direct/D2 desktop test and a restart from local state. Keep scalar representation and adaptation as separate hypotheses. [Cross-project evidence plan](agent-integration-review.md#evidence-for-the-aros-agents-roadmap)

P3 and P4 can be independently tested after P2. Cross-library composition becomes relevant when both add demonstrable value. Use [build and test](build-and-test.md) to capture environment and metrics. E6 remains planned but paused behind Pestinha. MCP transport expansion, OpenCode follow-up and ABI stabilization remain deferred.

The [Android port review](android-port-review.md) reinforces separate
body, mind and environment contracts. In P3, start with the existing
E2 host comparison of the original 470 LIF neurons and 15,939 synapses.
Qualify the original graph through the native SDK before any parity or
resource claim. Conditioning, homeostasis and learning remain long-term
behavioral goals. [Neural follow-up](agent-integration-review.md#original-network-follow-up-for-p3)

P2's direct/D1/D2 control was accepted within the recorded hosted
scope. P3 is the active application increment. Compare new changes against
those traces and preserve the optional P3 and P4 scope.
[Native evidence](evidence/p2-hosted/README.md)

P3 first increment validated the original graph through the native
inference SDK and ran separate host controller controls. Complete
full-width D3 binding, visible behavior and lifecycle qualification
before evaluating P3 acceptance. [Investigation](p3-cognitive-investigation.md)
