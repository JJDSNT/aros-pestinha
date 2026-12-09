# Application architecture

## Responsibilities

| Component | Owns |
|---|---|
| Pestinha | Character identity across restarts, presentation, local observations, animation, explicit preferences and policy, versioned snapshots, mapping typed decisions to desktop actions. |
| agents.library | Live agent lifecycle, coordination of observations and operations, bounded admission, explicit authority, typed receipts and quiescence. The application defines goals and selects the authority policy. |
| inference.library | Model and session lifetime, bounded inference requests and adaptive state operations when a measurable character behavior calls for them. |
| mcp.library | Protocol, transport, outbound wire progress and provider loans through qualified interfaces. An optional D4 adapter maps selected typed operations. |

## Execution and ownership

Start with a native C application and a single owner task for Intuition, timer resources and, later, the D2 pump. Wait on IDCMP, timer completion and enabled adapter signals. Drain and reply to window messages promptly, cap work per turn, rotate across ready sources, and resume immediately when bounded pumps report more work. Use elapsed time with bounded catch-up. Surface loss, saturation or missing optional modules as ordinary application states. Keep file parsing and model loading out of interactive callbacks. Measure before introducing any additional task.

Use a persistent local character key and schema version, separate from live agent handles and operation IDs. Recreate the live agent on restart. Store preferences and allowlists separately from state and optional backend checkpoints. Store model revision with any adaptive state, reject incompatible data and fall back to a known state. Verify a temporary-write and previous-copy recovery scheme against the target filesystem before promising atomicity. Never persist operation IDs, provider loans, raw observations or credentials in character state.

Disable new admission before closing. Cancel operations using the correlated ID, continue the owner pump and account for late results and receipts until quiescent. Release retained results, detach any inbound session, close owner adapters and contexts, and then close libraries. Abort and reap outstanding timer requests before freeing their port. A terminal result does not establish native resource release. Post-send cancellation may leave external effects unknown. Never retry an uncertain action automatically. Keep callback and UI ownership valid until pending references drain.

## Optional features

P1 runs with local behavior and no agent libraries. P2 uses the agent coordinator and keeps the same visible behavior without inference or MCP. P3 may add one adaptive decision under a deterministic fallback, evaluated against the same observations and limits. P4 needs a useful typed action, explicit opt-in and a narrow allowlist. Prefer a local read-only capability for the first exercise. Skip P4 feature implementation until a concrete action is accepted. No discovery, activation, arbitrary remote commands or background data collection is required for the initial character.

## P1 implementation

The body renders the current expression into a fixed ARGB buffer, the
deterministic mind owns reaction and motion state, and the AROS owner
loop maps native messages and timer completions to those operations.
The Android port supports the same separation by combining a platform
body and world with an external brain. Its Python/NumPy runtime and app
services remain Android-specific. [Android review](android-port-review.md)

## P2 implementation

One owner task services a bounded IDCMP burst, the timer and the
optional D2 reply signal. The same typed behavior actions run
directly, via a D1 callback, or through a D2 private deferred member
with an on-owner provider. The direct mode remains the default.
Versioned KITTY2 snapshots store the local character key and
behavioral state. A new transient agent is instantiated on each
open. [Control and scope](p2-agent-qualification.md)
