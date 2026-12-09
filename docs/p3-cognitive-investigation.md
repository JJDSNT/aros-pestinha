# P3 cognition investigation

P2 is accepted in its hosted profile. The application still runs the
deterministic body and mind as its ordinary Workbench path. This first
P3 increment validates the original graph through the native inference
SDK, checks separate behavioral controls and locates the boundary that
prevents use of the same graph through AgentCog.

## Scope and provenance

- Desktop checkout: [JJDSNT Pestinha at 9274909](https://github.com/JJDSNT/pestinha/tree/9274909ddfdf8d7312c52a1692f443978f346407).
- Android implementation: [duOCELOT release source at 8d5c674](https://github.com/duOCELOT/pestinha-duOCELOT/tree/8d5c67434e4b5925b6f132843e8c5fd62f8d4c10).
- Engine and reference: [inference at 117dfc0, E2 host](https://github.com/JJDSNT/aros-inference/blob/117dfc0/AI_context/research/2026-12-07-e2-host.md).
- Adapter: [accepted agents D4 implementation at 4e9bdb9](https://github.com/JJDSNT/aros-agents/blob/4e9bdb9/src/cognition.c), using its D3 vectors.

The graph contains 470 cells (180 sensory spike sources and 290 LIF
cells), 15,939 nonzero base weights, 30 input channels and 55 output
populations. The sparse wire model has 19,762 edges because it includes
3,823 zero-base edges used by plastic modulation. The graph size and
ordering derive from the E2 converter. The original code, generated
LIF file, tape, exact rate arrays and learned blob stay in scratch.
Before distributing a derived artifact, document its specific provenance,
authorization and applicable notices. The project license and provisional
Kitty art are tracked separately in ISSUE-0001.

## Separate hypotheses and results

| Hypothesis | Control and result |
|---|---|
| C engine reproduces the original neural transitions with identical draws | Reran the E2 host replay with PCG64 seed 20261207 for the source tape and topology seed 7. At 2,000 ticks every spike and refractory counter matched. Peak continuous error was 4.44e-16 in membrane potential. |
| The production SDK executes the complete graph on AROS | Serialized the same descriptor and ran the E2 stimulus and reward schedule through InfRunRequestA and InfSubmitA with the C engine RNG reset to 7. Native sync and async rates were identical, and all 330 rates matched the seeded host engine within 7.11e-15. This uses the production SplitMix64/Box-Muller stream. The public SDK supplies neither external per-tick draws nor internal spike/refractory diagnostics, so the native rate comparison and exact E2 replay are distinct controls. |
| Learned-only state can be restored | Reward and exposure changed the export. A fresh session imported and re-exported the same 2,416 bytes. Malformed import returned INF_MALFORMED and left the saved state intact. This is learned coefficients and sensory efficacy, with no temporal checkpoint or in-flight state. |
| AgentCog accepts the original binding | AgentCogOpen returned AGENT_COG_UNSUPPORTED (65) for 30 inputs and 55 outputs. The same context then accepted the E2 synthetic control with one input and three outputs. The existing source validates both tensors against COG_VECTOR=8 before binding, which identifies the constraint independently of model validity or capacity for an operation. |
| Behavioral controllers act as expected in isolation | Desktop and Android external modules both passed paired versus delayed cue learning and extinction, drive depletion/recovery and contact, and reduced preference after repeated dismissal followed by reload. These are host module controls. The Kitty policy, Workbench interaction with live inference, and the resulting behavior remain to be qualified. |

## Body, mind and environment

In the desktop app, the environment maps hover/approach, press, drag,
attention, inactivity and other observations into channel intensities.
Homeostasis maintains energy, stimulation and need for contact.
Conditioning associates a preceding cue with a consequence in a time
window. Its expectation becomes an input to the network. Reward-based
synaptic adaptation runs in the LIF engine. Episodic preference
learning records outcomes of actions, revises contextual estimates
and consolidates them separately. Motor rates feed interpretation,
emotion and controllers before an action becomes visible.

The Android service replaces desktop sensing and rendering with touch,
optional device motion, a Java body and a worker-hosted Python adapter.
It retains the neural graph, drives, cue conditioning and episodic
memory. It defines its own events, pause/rest handling and controller
cadence. The pinned versions share the homeostasis and episodic module
sources. The desktop conditioner also exposes explicit pause shifting
for pending cues. Desktop rate publication can split a frame into
at most 100-tick chunks before outer-step reward. Android bounds its
worker elapsed time and couples the resulting step to reward. Thus
ports with equivalent LIF math can generate different action traces.

For Kitty, build a bounded local observation adapter for click,
drag/motion and elapsed inactivity. Keep timestamps, cue windows,
drives, episodic policy and action interpretation in the application.
Keep the learned synaptic update, execution and model identity in
inference.library. Coordinate typed request, reward authority,
correlation, cancellation, result retention and action admission through
agents.library. Keep rendering on Kitty's owner loop. Admit one
cognitive batch at a time and bound elapsed-time catch-up. The last
committed observation may inform a later proposal. A denied, cancelled
or stale result must have an explicit disposition and cannot produce
a new visible action accidentally.

## Next gates

1. Qualify bounded full-width D3 requests without perturbing the
   small-profile resource cost. Size owned copied buffers from validated
   model tensor metadata, enforce explicit ceilings and preserve copy,
   credit, retention and quiescence guarantees. Reuse the same model and
   compare all rates against the direct native baseline. A projection
   down to eight inputs or outputs changes the model's observable
   contract and would require separate justification. Compare the existing
   inline layout with bounded per-model slot storage reserved at open.
   Measure small-model and generation costs before selecting the layout.
   [D3 storage alternatives and lifecycle criteria](https://github.com/JJDSNT/aros-agents/blob/d49de2a/docs/d3-pestinha-follow-up.md)
2. Run a native timed trace with a fixed sequence of presses, drag,
   attention and inactivity. Compare the deterministic fallback and
   adaptive proposals under the same inputs, including missing model,
   no reward and unpaired cues. Introduce one bounded visible action
   only after the interpretation and authority checks are exercised.
   Measure presentation intervals, blocked and saturated cases, close
   while pending, and release only after quiescence.
3. Compare homeostasis, cue conditioning and episodic value in separate
   traces before enabling them together. Match the proposed cadence
   and determine how rate publication and reward/eligibility boundaries
   affect comparisons across chunks. Report behavior improvement as
   its own result, with a fixed-policy negative control.
4. Persist application state separately from backend learned state.
   The D3 vectors do not expose a binding-scoped learned-state transfer.
   Qualify a bounded owner-only import/export while the binding is idle
   before wiring save and reopen. Retain model identity and test a
   mismatched artifact, interrupted write and the deterministic fallback.
   A complete execution snapshot is a separate research question.

The direct inference controls found sufficient native execution,
async receipts and learned-state handling. Exact external-draw replay
remains a diagnostic interface question, not a dependency of Kitty.
The D3 tensor-width limit is a demonstrated integration gap. Native
Workbench coexistence with adaptation, responsiveness and resource
measurements remain open at this gate. E6 and MCP expansion stay paused.

[Reproduce the tests](evidence/p3-hosted/README.md)
