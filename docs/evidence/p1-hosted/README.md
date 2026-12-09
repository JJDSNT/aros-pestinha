# P1 hosted Workbench qualification

The maintainer accepted P1 at 24ef733 within the scope documented here.

The native Kitty used GCC 10.5.0 targeting x86_64-aros with explicit
Developer sysroot matching AROS cf305037adbc34dbe47cc1777f2a560eda58232d.
The hosted guest used 256 MiB, the X11 HIDD and an 800×600 Workbench
on a 1024×768×24 Xvfb display. The three sibling libraries were absent.

- Bootstrap SHA-256 `74215e21e65cef85288eb14c7d0bd70329dd4822da8fd0c0ede7a8ebbf98dedc`
- Kernel SHA-256 `8243593a68994c575525420ed2e8b246e73d1e0c40f1476e17cf57769eafb9b1`
- Kitty SHA-256 `d4238084781b76cd5faeaac036abcf3c3bf5e21071436a23adaf73cd77286cb2`

| Control | Observation |
|---|---|
| Composited borderless Kitty | The witness window is visible through the transparent margins and received the click at (97,78) inside Kitty's window bounds but outside its input region. A click on the body reached Kitty. The initial window was inactive. Drag moved the window from (90,68) to (143,95). Hide/restore and the separate close hit region worked. |
| Conventional Intuition Kitty | Initial window was inactive. The title bar moved it to (130,88). A click in the rectangle reached Kitty, and the witness did not log that click. Hide/restore produced an IDCMP refresh, with the body visible afterwards. The close gadget returned zero. |
| Preferences | Malformed input recovered to (90,68). Closing the alpha run saved a valid versioned record with its dragged position. Subsequent short launches tested repeated valid reads and writes. |
| Automatic fallback | A separate fixture held four full-screen composited surfaces. Kitty received an ordinary layer for the alpha candidate, closed it, reopened in plain mode and returned zero with the owner signal mask restored. The fixture then released all four surfaces. [Budget fixture](budget.log) · [Fallback log](fallback.log) |
| Lifecycle | Twenty alternating alpha/plain opens and closes all returned zero. Every iteration restored the owner task's allocated signal mask. Native cleanup closed the window, unlocked the screen and released timer, request and port. The mask observation does not measure total system memory or render resource high-water. |

For the alpha profile the screen compositor owns restoration of the
underlying window. There was no IDCMP refresh in the tested alpha path.
The plain profile delivered one refresh event on hide/restore. This
qualifies overlap with a witness window and the observed redraw path on
this image. It does not establish compatibility with other drivers,
depths or independent SDKs. Long-running performance, measured
whole-path stack, SMP and m68k remain open.

[Alpha log](alpha.log) · [Plain log](plain.log) · [Input witness](witness.log)
· [20 cycles](cycles.log) · [Recovered record](recovered.prefs)

| Composited profile | Conventional profile |
|---|---|
| ![Kitty over the witness window](workbench-alpha.png) | ![Kitty in a conventional window](workbench-plain.png) |
| [Dragged](workbench-drag.png) · [Hidden](workbench-hidden.png) · [Restored](workbench-restored.png) | [Moved](workbench-plain-moved.png) · [Restored](plain-restored.png) |
