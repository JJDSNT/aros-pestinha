# Original Pestinha review

Reviewed the [reference fork](https://github.com/JJDSNT/pestinha/tree/9274909ddfdf8d7312c52a1692f443978f346407) at 9274909ddfdf8d7312c52a1692f443978f346407. That commit adds an AROS port proposal above inherited upstream history, including merge 4898787. The proposal names Kitty as a future AROS character. The inspected packaged definitions are Bryan and Jorge. Treat Kitty design and artwork as a separate work item.

| Area | Source evidence | Consequence for AROS |
|---|---|---|
| Bootstrap and scheduling | main.py, pestinha/app.py and requirements.txt. Python 3.11+, PySide6, NumPy, psutil and OS-specific hooks. The Qt loop schedules frames at 16 ms, thought at 100 ms, window scans at 250 ms, sensing at 500 ms and saves at 30 s. Frames use monotonic elapsed time. | Preserve separate presentation and decision cadences with Exec waits and a timer. Select rates from measurements. |
| Body, mind and world | body/behavior.py and pet_state.py coordinate motion and physical state. mind/ supplies sleep, protest, mischief and play-related controllers. world/ provides draggable objects and effects. | Start with idle, movement, drag and a user-invoked reaction. Retain explicit state and use scripted actions as a repeatable baseline. |
| Graphics and input | body/pet.py uses a translucent frameless Qt widget, with a procedural face in body/desenho_rosto.py. Other translucent widgets house props and effects. The fireworks overlay opts out of input. controle/ and ui/ manage interactions and controls. plataforma/ implements OS-specific hooks. | Separate visible alpha from hit testing. Native focus, motion, occlusion and escape controls require their own tests. Cut window sensing and global hotkeys from the first prototype. |
| Cognition | core/nervous_system.py defines the Brain interface. docs/REDE_NEURAL.md describes 470 LIF neurons, 15,939 synapses, 30 sensory channels and 15 motor populations. Conditioning, homeostasis, emotion and episodic controllers also contribute. | Preserve the distinction between behaviors and neural state. Try a bounded adaptive behavior using the existing SNN backend before evaluating parity or model conversion. |
| Persistence and privacy | paths.py splits app preferences, permissions and routine from per-character memory. store.py writes via temporary file and replace. settings_store.py and migracao.py cover configuration and migration. Optional sensing includes window geometry and activity, with routine recording controlled by a permission. | Own a small versioned application snapshot. Test DOS replacement and recovery on the target volume. Keep observations local and minimize collection. |
| Cost | NumPy simulation, periodic window/platform queries, multiple widgets, and decoded media all have potential runtime costs. Some Linux probes invoke external desktop utilities. | No measured CPU, RSS, stack or battery baseline was obtained. Measure native costs using identical scripted input and report deltas by optional feature. |

## Provenance and reuse

The fork README declares GPL-3.0-or-later for its code and excludes images and text under assets/ from that declaration. The accompanying LICENSE is the GPL text. Independently inventory material under pets/ as well, including photos, memes, notes, signs, character configurations and generated props. The fact that the repository contains a file or a generator does not establish its redistribution terms. No standalone sound files were found among tracked files with the audio extensions inspected. Embedded audio and external sample rights were outside this review.

The first publication uses source references and original documentation. Import no implementation, artwork or original dialogue during P0. Before reuse, record path, source revision, creator or rights holder, permission, required notices, modifications and distribution decision. A direct code adaptation would need to preserve applicable GPL terms, credits and source obligations. The new application license is a project decision to settle before implementation. Use independently authored or explicitly cleared art for Kitty and any prototype distributed outside the workbench. [Rights investigation](../AI_context/issues/ISSUE-0001.md)

The [Android port review](android-port-review.md) compares the external
0.22 release source with this desktop baseline. Android rehosts the
original brain via a narrow adapter. Its Java presentation, gestures
and service lifecycle are useful as architectural evidence. P1 uses
independent C and original procedural test art.
