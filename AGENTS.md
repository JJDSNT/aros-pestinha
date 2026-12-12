# Development guidance

Start at AI_context/current_state.md. Keep decisions, evidence and limits in English. Pin sources, image, SDK and artifacts for native claims. Preserve optional dependency and library ownership boundaries. Audit redistribution rights before import. P0 is accepted. Preserve the P1 qualification boundaries and record new claims with native evidence.

## Endianness independence (required)

Follow the [shared endianness policy](https://github.com/JJDSNT/aros-sdk/blob/main/POLICY.md#7-endianness-independence). Design portable code for both little-endian and big-endian targets; never implicitly depend on host byte order. Use explicit format/protocol conversions at binary boundaries, preserving existing native ABI semantics. Do not infer big-endian runtime qualification from cross-compilation or host tests.

Retrospective audit: schedule an explicit open work item in the existing tracker or backlog at the next relevant development cycle. Apply the requirement immediately to new or modified code.

Audit focus: model/state representation, weight and numeric serialization, SNN replay fixtures, inference integration and native boundaries. Record exact revisions, configurations, findings, corrective actions, byte-vector/interoperability tests and actual LE/BE qualification or blockers. Preserve approved priorities and Express scope.

## AROS toolchains, SDKs and shared workspaces

AROS toolchains, SDKs and working rules live in `~/aros-sdk` (own git repository, https://github.com/JJDSNT/aros-sdk). Follow `~/aros-sdk/POLICY.md` and `~/aros-sdk/WORKFLOW.md`; read and update `~/aros-sdk/WORKSPACES.md` before creating, switching, building in, testing with or deleting any AROS worktree, build, image or shared host resource. Work only in directories your agent owns.
