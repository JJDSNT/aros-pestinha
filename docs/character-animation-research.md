# Kitty character and animation research

Status: exploratory reference inventory, 2026-12-08. No asset selected for import. This is a parallel art investigation, not a change to P3 or the sibling library roadmaps.

## Character identity

Kitty is the AROS mascot created by Eric Schwartz, not Sanrio's Hello Kitty. The maintainer supplied screenshots of the mascot and the Cartoonspace interpretation: black fur, voluminous white hair, yellow feline eyes, pointed ears, white hands and feet, long tail and anthropomorphic feminine anatomy. A compact desktop interpretation is possible but not approved. Preserve identity rather than assuming a generic cat or adopting the warrior costume.

- https://cartoonspace.net/the-aros-kitty/ — secondary artistic interpretation.
- https://commons.wikimedia.org/wiki/File:AROS_Dark_Kitty.png — candidate original-art reference; verify provenance and derivative rights.

## Candidate inventory — free and libre assets only

Admission requires a zero-cost download (optional donations allowed) and explicit permission to use, modify and redistribute the original and modified assets in a public open-source repository. Paid packages, restrictive licenses and unconfirmed licenses are excluded from the active inventory. The maintainer's preferred eligible candidate is Pip. The previously repeated preview remains unidentified; do not treat it as evidence or admit an unidentified asset.

The following shortlist records the latest research's reported author-page license and animation counts, pending independent verification against the actual downloads. No asset is cleared for import until provenance, license and attribution have been checked.

| Candidate | Reference | Reported license | Research value |
|---|---|---|---|
| Pip (preferred) | https://emirhan-kilic.itch.io/aseprite-mcp/devlog/1797865/pip-the-pixel-art-cat-add-an-animated-desktop-pet-to-a-web-page | CC BY 4.0 | 18 behaviors, 92 frames, five coats, editable Aseprite source, GIFs and desktop interaction |
| LuizMelo Pet Cats Pack | https://luizmelo.itch.io/pet-cat-pack | CC0 | 12 sequences, six cats; natural feline behavior |
| pzUH Cat & Dog | https://opengameart.org/content/cat-dog-free-sprites | CC0 | Eight states per character; cartoon PNG sequences |
| Segel Tiny Kitten | https://opengameart.org/content/tiny-kitten-game-sprite | CC0 | Six animations; jumping and falling |
| Shepardskin Cat Sprites | https://opengameart.org/content/cat-sprites | CC0 | Walking and running; animated previews |
| Zeenaz Free Pixel Animation Cat | https://zeenaz.itch.io/free-pixel-animation-cat-6-loops | CC0 | Six loops, 16x16; emotional reactions |
| Cute Kitty Animated Set | https://opengameart.org/content/cute-kitty-animated-set | CC0 | Four animation groups |
| Cozy Cat & Dog Companions | https://bobkingg.itch.io/cozy-cat-dog-companions-sprites-pack | CC0 | Walking and idle; four feline variants; reported AI-assisted artwork, verify provenance |

| PixelPets | https://github.com/JOhnsonKC201/pixelpets | MIT (reported for code, art and sound; verify scope) | Desktop pet, 14 feline coats, procedural animation, cursor/typing/petting reactions, browser demo |
| Neco | https://github.com/winebarrel/Neco | CC0 code; public-domain sprites reported | Classic Oneko lineage; cursor pursuit, grooming, sleep and startle; verify historical sprite provenance |
| Bragorn Pixel Cat Animation Set — free preview only | https://bragorn.itch.io/pixel-cat-animation-set | CC BY 4.0 | FreePreviewPack.zip: idle 8 frames, walk 32, jump 5 or 8 (author page inconsistent); PNG/Aseprite; exclude paid premium |
| CazBee Kitty | https://caz-bee.itch.io/kitty | CC0 | 32x32, four actions (idle, walk, jump, fall) in two directions, eight rows; PNG/Aseprite |
| Maze.Bit.Boutique 16-Bit Kitty Free | https://mxmaze.itch.io/16-bit-kitty-free | CC BY 4.0 (reported) | Four sequences: idle, walk, sit, sleep; verify archive |

Prioritize Pip and LuizMelo, and investigate PixelPets as a competing functional reference, followed by pzUH and Zeenaz. The Bragorn and CazBee author pages were rechecked on 2026-12-09; other new entries retain preliminary reported license status. No visual inspection of original animations or archive audit has been completed. Neco and PixelPets require explicit asset-level provenance checks before import. CC BY assets require attribution, license notice and indication of changes; preserve asset-specific licensing separately from application code. CC0 provenance must also be recorded. Do not assume that a free download or a software license covers bundled artwork. Character identity references above are not cleared assets.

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
2. Produce a contact sheet of actual frames with source labels, not generic search images. Identify the repeated preview only if its source can satisfy the admission criteria; ask maintainer for screenshot if necessary.
3. Inventory Pip's actual animation names, frames, timing, anchors, dimensions, loop/transition semantics and variants. Compare against LuizMelo and original Pestinha source (body/mind/world and motor outputs), Android port and native implementation. Mark confirmed, missing and unknown separately.
4. Map cognitive outputs to application actions and presentation states; distinguish an action, an emotional state and a transition. Avoid assuming one neural output equals one animation.
5. Evaluate a native C animation player with transparent frames, stable anchors/hit regions, independent animation timing and bounded memory. No Raylib dependency required. Compare sprite sizes and decoded memory; preserve procedural fallback and existing Workbench qualification.
6. Present visual alternatives to maintainer before choosing style, anatomy, resolution or importing artwork. Consider original art inspired by movement references if licensing prevents reuse.

See [original review](original-pestinha-review.md), [Android review](android-port-review.md), [graphics review](aros-graphics-review.md), and [roadmap](roadmap.md). No library change, P3 interruption or new delivery milestone is authorized by this research entry.
