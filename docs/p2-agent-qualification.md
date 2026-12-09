# P2 agent coordination on Workbench

The direct P1 action policy is the control. P2 uses the same body and
mind in direct mode, through a D1 owner callback, and through a D2
member with a local deferred provider. Only the observation/action
dispatch changes. The visual provider stays on the application task.
It handles one admitted action, replies through the original packet
and consumes its quiescent retained result before release. There is no
wait on an external worker in this path. Input and timer events remain
owned by the desktop application.

## Owner loop and state

Every owner turn checks the coordinator with a budget of four replies,
services up to eight IDCMP messages and checks the outstanding timer.
Reaching a batch limit continues processing without depending on a fresh
signal. Actual refresh stays on IDCMP, and the behavior and periodic
presentation clocks remain at the same P1 cadence for comparison.
Separate cadence or time-based simulation is future work if the
application needs it. The loop keeps at most one outstanding timer
request and always reaps it before shutdown.

KITTY2 stores the local identity key, position, phase, movement offset
and direction. The preferences path scopes this single-character
identity. KITTY1 positions load with defaults for the new fields and
are upgraded on save. Startup recreates the transient agent and its
ports. No operation IDs, provider pointers or outstanding operations
are persisted. A temporary file and rename protect normal writes;
crash-atomic recovery across filesystems is outside this evidence.

## Validation

Build with matching AROS_CC and AROS_DEVELOPER. Set AGENTS_INCLUDE to
the generated D4-stage include directory and AGENTS_LIBRARY to the
corresponding binary when running the agent qualification. Only D1/D2
vectors are used. The standalone build omits AGENTS_INCLUDE and
requires no agent library. The combined build defaults to direct mode.
Explicitly selecting an unavailable agent mode reports failure and
closes the window rather than silently changing the selected profile.

```sh
xvfb-run -a -s "-screen 0 1024x768x24 -nolisten tcp" \
    sh tests/agent-workbench.sh /path/to/scratch-AROS /path/to/new-evidence
```

The runner starts the modes from the same saved-state input, compares
per-tick behavior digests and final position after movement settles,
then reopens the saved snapshot with a fresh D2 instance. The probe
mode adds a separate deferred member with one credit. It holds work
across visual ticks, verifies full admission, cancels, observes
nonquiescent cancellation, returns a late no-effect reply, retains the
quiescent result, releases it and admits a new action. The Workbench
driver clicks Kitty while the operation is pending and again while
the cancelled result is retained. A separate early close exercises
cancel, packet return and release with pending work. Timing marks are
behavior ticks, without an end-to-end input latency calibration.

## Contract findings

D1 scalar typed observations and deterministic callbacks are sufficient
for local continuous maintenance when an application owns observations,
time and rendering. D2 is sufficient for coordinating this same
behavior alongside a stalled deferred member, with bounded credits and
explicit effect and quiescence rules. The native test scope is a
cooperative local provider that returns all packets. This does not
qualify arbitrary providers, new observation shapes, forced task death,
persistent hosting or global identity. No agents.library implementation
change was needed.

The D2 probe is an application test, not a behavior or a recovery API.
Preserve the separate P3 native neural topology and controller
experiments. Numerical equivalence in the prior E2 host fixture does
not establish behavioral parity.
