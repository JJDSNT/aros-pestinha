# AROS graphics review

Source inspection used AROS at cf305037adbc34dbe47cc1777f2a560eda58232d. The application should live on the selected public screen through Intuition and Layers. A compact native window can give Kitty a desktop presence while preserving clipping, occlusion and refresh ownership.

| Candidate | Evidence and tradeoff |
|---|---|
| Composited borderless window | rom/intuition/openwindow.c handles WA_AlphaSurface and WA_InputRegion in the relevant build configuration. workbench/tools/BoingIconBar/iconbar.c supplies both, checks LAYERCOMPOSITED and has a fallback. developer/debug/test/intuition/ contains compositor and input-region tests. Try this first as a controlled comparison. Test input outside the avatar independently from alpha. Header availability alone is insufficient. |
| Small borderless window with ordinary refresh | Intuition supports borderless windows and simple/smart refresh. Draw through the window RastPort, use a bounded frame buffer, and handle refresh and exposed regions. A visible background may be necessary. BltMaskBitMapRastPort can mask the source inside an owned RastPort. It provides neither transparent desktop composition nor click-through by itself. |
| Conventional Intuition window | Predictable hit bounds and close control, suitable as a fallback and reference test for rendering and lifecycle. The fallback makes the character visible on screens where composition is unavailable. |
| Raw screen layer or sprite | Graphics ChangeSprite manages display sprite resources with hardware and driver constraints. Layers are used internally by Intuition. Neither route establishes app input ownership or desktop stacking merely by drawing. Defer both unless a measured issue justifies a probe. Avoid painting directly over another owner’s screen or injecting input. |

Use the existing public-screen and window lifecycle (LockPubScreen, OpenWindowTagList, IDCMP, CloseWindow, UnlockPubScreen), with a timer.device request feeding Exec Wait. Validate invalidations after move, overlap, covered exposure and screen changes. Keep animation masks and hit regions in the same coordinate space. Prefer a conservative stable region initially if changing its shape with each frame is too expensive or changes interaction unexpectedly. The owner responds to hide/exit even if an optional operation stalls.

## Proposed comparison

Build the same bounded animation and pointer test with an ordinary fallback and an alpha candidate. On the exact hosted Workbench image record driver, depth, resolution and compositor configuration. Test adjacent clicks on a second window, focus when opening, avatar drag, depth changes, refresh, hide/restore and repeated close. Repeat with composition unavailable. Record pictures plus event and ownership counters, elapsed frame timing, free memory and failure paths. Choose the desktop route after these observations. Test a separate m68k/low-depth profile before making portability claims. No application graphics experiment has been executed in this delivery.

## P1 result

The matched hosted Workbench produced a visible alpha surface, distinct
hit routing, drag, hide/restore and clean close. An ordinary Intuition
window passed the paired comparison with a visible opaque background.
P1 chooses the composited profile when an alpha candidate obtains a
composited layer and uses the conventional profile as fallback.
[Native evidence and captures](evidence/p1-hosted/README.md)
