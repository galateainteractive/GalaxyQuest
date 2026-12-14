# 0.1.27 Diorama MR test 22

This is a clean capture baseline. The recording-resume experiments from tests
19 through 21 have been removed: no SpaceWarp cooldown, frame-history reset,
cadence watchdog, helper activity, or automatic recovery remains.

The high-resolution adaptive Quest launcher icon from test 19 is retained.

Quest logs from the failed test established that the capture fault is in the
runtime/compositor path rather than the application's `xrWaitFrame` cadence.
After recording stopped, the runtime reported 21-32 FPS and 76-82 stale frames
while the application's wait loop still appeared regular. Headset standby
repaired it by performing a real OpenXR `STOPPING -> IDLE` lifecycle.
