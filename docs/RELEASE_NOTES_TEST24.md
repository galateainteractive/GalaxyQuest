# 0.1.29 Diorama MR test 24

Tests 19 through 22 remain removed. This build keeps only the runtime-counter
detector and real OpenXR session reconstruction validated in test 23.

The ten-second cooldown and the manual timed-reset test hook have been removed.
Every independent return from a Meta overlay can therefore be evaluated. If
starting a recording causes a reconstruction, stopping that same recording a
few seconds later can still cause the second reconstruction needed to clear
the duplicated/stale image.

Reconstruction itself does not arm the detector: the old session is marked as
replaced before the new session reaches `READY -> FOCUSED`. This prevents a
self-triggered recovery loop without relying on a timer.
