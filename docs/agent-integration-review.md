# Agent integration review

Baselines are [agents D4](https://github.com/JJDSNT/aros-agents/blob/296a99d/docs/d4-qualification.md), [inference E5](https://github.com/JJDSNT/aros-inference/blob/117dfc0/docs/e5-qualification.md) and [MCP checkpoint](https://github.com/JJDSNT/aros-mcp/blob/6a83bb9/AI_context/current_state.md). D4 pins MCP implementation b8e30b7. E5 proves cognitive work in one D2 owner context completed while a separate MCP operation was pending.

| Need | Existing contract | Pestinha verification |
|---|---|---|
| Identity | D1 AgentCreate, AgentStep, AgentStop and AgentDestroy manage transient agents. D2 adds bounded async members. | Application snapshot owns stable identity and restore. Current live handles have no durability contract. |
| UI progress | AgentAsyncSignal, AgentAsyncPump, Submit, Inspect, Cancel and Release, capacity and events in agents_async.h. | Qualify fairness with timer and IDCMP, overload and resync, and continued interaction when results are retained. |
| Cognitive state | Inference temporal SNN and state controls, InfSubmitA, InfCancel, InfGetCompletion, InfAckCompletion, InfCopyResult and InfReleaseRequest. D3 offers optional typed temporal and generation bindings. | Existing learning and persistence use bounded fixtures. Validate model compatibility, measured behavior and restore with the selected artifact. The original network has no demonstrated conversion or parity. |
| Authority and remote tools | D2 authorization precedes D4 routing. AgentMcpOpen/Signal/Pump use the pinned MCP submit/cancel/take/release path. AgentMcpServe supports deferred provider loans. | Type mapping and result interpretation are application policy. D4 qualifies loopback with fixed local authority. The ingress callback supplies no authenticated remote principal, a concrete limitation if remote per-principal policy is later needed. |
| Cancel and close | D2/D4 separate terminal status from quiescence. MCP retains inbound loans until dependent work is quiescent. Inference results and partials have explicit retention. | Test cancellation, late completion and unknown post-send effects while the GUI progresses. Continue draining before release, and test missing libraries separately. |

Use generated declarations or the exact documented experimental SDK. Check the D4 build profile as well as its version because D1–D3 and D4 builds can both report v4. Avoid unknown vector slots and private object fields. No blocking library defect was demonstrated. If provider discovery or activation becomes useful, evaluate the native alternatives already tracked in [MCP ISSUE-0016](https://github.com/JJDSNT/aros-mcp/blob/6a83bb9/AI_context/issues/ISSUE-0016.md).

## Evidence for the aros-agents roadmap

Pestinha supplies a native desktop case for the preserved research on
continuous non-LLM behavior, perception, programming model, learning and
persistent hosting. The following probes build on D1–D4 acceptance and
can distinguish a missing contract from an unqualified use of an existing one.

| Research question | Probe and observable result | Ownership or follow-up |
|---|---|---|
| Can a private agent remain responsive alongside the desktop? | Run the same character behavior directly and with D2. Drag, hide and request exit with a deferred provider stalled or a receipt held. Drive a bounded owner pump, saturate admission, observe cancellation and quiescence separately, and verify independent input progress and balanced cleanup. Compare input latency, CPU, memory and stack evidence. | Native desktop qualification for D2. Isolate whether any failure originates in dispatch fairness, the owner contract or the provider before proposing changes. |
| What must survive application restart? | Reopen a local snapshot and recreate the live agent. Verify stable character identity, preferences and selected behavioral state. Exercise an interrupted save and recovery. Keep external effects and pending operations out of the snapshot. | Application persistence first. Cross-process discovery, attachment to the same identity, persistent hosting or restart recovery of operations require a distinct use case before promoting roadmap research. |
| Are scalar observations and actions sufficient? | Start with events such as attention, dismissal and inactivity. If a behavior needs multiple correlated observations, timestamps or provenance, compare a bounded application context and the typed D3 path. Record the smallest trace that loses required information or forces duplicated coordination. | A possible representation gap in D1/D2. No new event or context API follows from payload shape alone. |
| Does adaptive cognition improve a behavior? | Use D3 temporal SNN to vary how often Kitty seeks attention after repeated dismissal. Replay the same stimuli against a fixed policy. Define the expected response and recovery, record the frequency of unwanted prompts and verify reset and unavailable-provider behavior. | A research test for measurable learning. Model support remains inference-owned, with application policy and experiment inputs in Pestinha. |
| Does a tool need per-user authorization? | Start with a useful, explicitly allowed outbound operation. For any later inbound case, identify whether the policy actually needs a verified identity for each remote caller. | D4's loopback callback lacks an authenticated remote principal. A concrete inbound requirement would need a coordinated D4/MCP contract review. |

Record pinned revisions, the failing scenario or measured tradeoff,
current semantics, attempted workaround and a proposed acceptance test
before opening a change in a sibling project. A successful probe also
feeds the roadmap by documenting contracts that already suffice.
[Functional delivery roadmap](https://github.com/JJDSNT/aros-agents/blob/main/docs/delivery-roadmap.md)

## Original network follow-up for P3

E2 already translated the original 470-neuron, 15,939-synapse topology
into a transient descriptor and ran it through the C engine for 2,000
host ticks. Given the recorded disturbances and rewards, all spikes
and refractory counters matched and maximum membrane error was
4.44e-16. The original topology is an external comparison input.
The native library qualification separately exercised a synthetic model.
[Host comparison](https://github.com/JJDSNT/aros-inference/blob/117dfc0/AI_context/research/2026-12-07-e2-host.md)
· [Native qualification](https://github.com/JJDSNT/aros-inference/blob/117dfc0/AI_context/research/2026-12-07-e2-native.md)

For P3, verify representation through the shipped inference SDK,
hosted performance, session persistence and behavior under live stimuli.
Keep conditioning, homeostasis and episodic policy visible as separate
comparisons. Confirm provenance before distributing any derived model
artifact. The Android adapter provides a reference for the separation of
these responsibilities. P1 requires no neural parity.

## P2 results

The hosted paired control reproduced the same deterministic behavior
through direct, D1 and D2 dispatch. A synthetic provider held a
separate request across presentation ticks and a real input event.
D2 credit, cancellation, late reply, retention and quiescence were
sufficient in that scope. The stable local character state stayed in
Pestinha. Cross-process identity, richer observations, forced teardown
and non-cooperative providers remain separate questions.
[Method](p2-agent-qualification.md) · [Native traces](evidence/p2-hosted/README.md)

The P3 follow-up observed 30 inputs and 55 outputs on the native SDK
and confirmed the D3 bound of eight entries per tensor. The small
control opened in the same context. [P3 evidence](p3-cognitive-investigation.md)
