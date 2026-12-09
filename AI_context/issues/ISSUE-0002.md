# ISSUE-0002 — Native graphics and input

P1 graphics acceptance is complete in the qualified hosted profile. The paired alpha/input-region and conventional window test passed on hosted x86_64. Select alpha when the screen provides a composited layer and retain the conventional window as a fallback. The automatic fallback passed while the screen surface budget was occupied. Dedicated driver and depth controls remain open. [Probe plan](../../docs/aros-graphics-review.md)

P1 now has explicit alpha and plain profiles and a paired Workbench test
with a second Intuition window as an input witness. Use the matched SDK
and preserve screenshots and native traces. [Procedure](../../docs/build-and-test.md)
