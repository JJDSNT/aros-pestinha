# Kitty character and animation research

Status: exploratory reference inventory, 2026-12-08. No asset selected for import. This is a parallel art investigation, not a change to P3 or the sibling library roadmaps.

## Character identity

Kitty is the AROS mascot created by Eric Schwartz, not Sanrio's Hello Kitty. The maintainer supplied screenshots of the mascot and the Cartoonspace interpretation: black fur, voluminous white hair, yellow feline eyes, pointed ears, white hands and feet, long tail and anthropomorphic feminine anatomy. A compact desktop interpretation is possible but not approved. Preserve identity rather than assuming a generic cat or adopting the warrior costume.

- https://cartoonspace.net/the-aros-kitty/ — secondary artistic interpretation.
- https://commons.wikimedia.org/wiki/File:AROS_Dark_Kitty.png — candidate original-art reference; verify provenance and derivative rights.

## Candidate inventory

The maintainer specifically liked LorePixel, Pip, and an image repeatedly displayed for Elthen, Carysaurus and Spacebyowen. The latter image's true source is unresolved; retain all three links. Previous search previews were unreliable and are not evidence of asset identity. Inspect official previews and original files before making visual comparisons. Counts and license descriptions below are preliminary leads from the conversation, not an audited inventory.

| Candidate | Reference | Research value |
|---|---|---|
| LorePixel (E, preferred) | https://lorepixel.itch.io/pixel-art-cat | Reported 12 animations, multiple coats/tails, sprite sheets and JSON; verify modified-asset redistribution |
| Pip (G, preferred) | https://emirhan-kilic.itch.io/aseprite-mcp/devlog/1797865/pip-the-pixel-art-cat-add-an-animated-desktop-pet-to-a-web-page | Reported 18 behaviors, 92 frames, five coats, Aseprite and Shimeji resources, CC BY 4.0; inspect actual archive and license |
| Elthen | https://elthen.itch.io/2d-pixel-art-cat-sprites | Unresolved repeated-preview candidate |
| Carysaurus | https://carysaurus.itch.io/white-cat-sprites | Unresolved repeated-preview candidate |
| Spacebyowen | https://spacebyowen.itch.io/cute-pixel-pets | Unresolved repeated-preview candidate; animation metadata |
| LuizMelo | https://luizmelo.itch.io/pet-cat-pack | Natural feline movements; reported CC0 |
| Shepardskin | https://opengameart.org/content/cat-sprites | Retro locomotion; reported CC0 |
| Segel | https://opengameart.org/content/tiny-kitten-game-sprite | Compact mascot; reported CC0 |
| Last Tick | https://last-tick.itch.io/animated-pixel-cats-64x64 | Rich animation set; verify terms |
| IvoryRed | https://ivoryred.itch.io/animated-cats | Feline behavior reference; verify terms |
| Misha & Mars | https://jayp-tru.itch.io/misha-mars | Biped/quadruped transitions |
| LunaPet | https://qing1607gmailcom.itch.io/chibi-cat-girl-sprite-pack | Humanoid desktop character reference |
| Snug | https://snugmeadow.itch.io/snug-sprite-pack | Smooth cartoon reference |
| Shimeji-ee | https://github.com/Kilkakon/Shimeji-Desktop-Pet | Desktop physics and pose conventions; verify exact upstream and assets |

## Proposed animation vocabulary (36 sequences, not requirements)

| Group | Sequences |
|---|---|
| Locomotion | walk, run, jump, fall, land |
| Rest and needs | idle, sit, lie down, sleep, wake, stretch, eat |
| Emotion | happy, sad, angry, afraid, surprised, bored, curious |
| User interaction | petting, seek attention, dragged, resist drag, protest, watch cursor |
| Desktop interaction | climb wall, climb ceiling, hang, sit on edge, manipulate object, peek |
| Spontaneous behavior | play, dance, groom, mischief, celebrate |

The original Pestinha review documents motion, sleep, protest, mischief, play, emotion controllers and draggable objects/effects. P1/P2 qualify deterministic movement, interaction and drag in the native application. Neither source establishes that all 36 sequences exist. The exact Pip behavior list has not been inspected; do not infer it from Shimeji compatibility.

## Next research increment

1. Obtain official previews and, where permitted, archives for preferred candidates. Record source revision/version, creator, exact license, attribution, redistribution and derivative terms per item. Do not import unlicensed assets.
2. Produce a contact sheet of actual frames with source labels, not generic search images. Identify the repeated preview if possible; ask maintainer for screenshot if necessary.
3. Inventory Pip's actual animation names, frames, timing, anchors, dimensions, loop/transition semantics and variants. Compare against LorePixel and original Pestinha source (body/mind/world and motor outputs), Android port and native implementation. Mark confirmed, missing and unknown separately.
4. Map cognitive outputs to application actions and presentation states; distinguish an action, an emotional state and a transition. Avoid assuming one neural output equals one animation.
5. Evaluate a native C animation player with transparent frames, stable anchors/hit regions, independent animation timing and bounded memory. No Raylib dependency required. Compare sprite sizes and decoded memory; preserve procedural fallback and existing Workbench qualification.
6. Present visual alternatives to maintainer before choosing style, anatomy, resolution or importing artwork. Consider original art inspired by movement references if licensing prevents reuse.

See [original review](original-pestinha-review.md), [Android review](android-port-review.md), [graphics review](aros-graphics-review.md), and [roadmap](roadmap.md). No library change, P3 interruption or new delivery milestone is authorized by this research entry.
