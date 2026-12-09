# AROS Pestinha

AROS Pestinha is a native desktop-companion project and reference application for the AROS agent infrastructure. Kitty is the working character concept. The application will use native desktop facilities and adopt agent coordination, inference and external tools where each helps the character.

P0 was accepted. P1 introduces a deterministic Kitty for hosted x86_64
Workbench with independently drawn provisional art, animation, drag,
a click reaction and saved position. It runs without agents.library,
inference.library or mcp.library. See [build and test](docs/build-and-test.md) and the [Workbench captures](docs/evidence/p1-hosted/README.md).

- [Architecture](docs/architecture.md) and [incremental roadmap](docs/roadmap.md)
- [Original Pestinha source review and provenance](docs/original-pestinha-review.md)
- [Native graphics options](docs/aros-graphics-review.md) and [agent integration review](docs/agent-integration-review.md)
- [Build and qualification baseline](docs/build-and-test.md)
- [Development handoff](AI_context/current_state.md) and [open investigations](AI_context/issues/README.md)

The original [Pestinha](https://github.com/mille-okws/pestinha) and the [reference fork](https://github.com/JJDSNT/pestinha) are credited as the sources of the interaction and architecture research. This independent repository starts with its own documentation and history. Distribution rights for original character material and Kitty artwork are tracked separately.

The [duOCELOT Android port](https://github.com/duOCELOT/pestinha-duOCELOT)
is a second technical reference. Its platform and original brain split
informs the [Android port review](docs/android-port-review.md).
The independent code and provisional Kitty art in body.c are licensed
under GPL-3.0-or-later. [License](LICENSE)

P2 adds optional D1/D2 coordination while preserving the direct
behavior. [P2 build and evidence](docs/p2-agent-qualification.md)

P3 has a native topology probe and separate reference-controller tests.
[Investigation and integration gates](docs/p3-cognitive-investigation.md)
