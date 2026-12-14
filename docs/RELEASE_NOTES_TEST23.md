# 0.1.28 Diorama MR test 23

After a Meta system overlay returns focus, this build watches the runtime's
`/perfmetrics_meta/compositor/dropped_frame_count` counter for four seconds.
It does not use `xrWaitFrame` cadence and does not react to frames discarded
while the system menu itself is open.

If at least twelve additional compositor frames are dropped across three
separate samples while the game is focused, the app destroys and recreates
its OpenXR session and all session-owned swapchains, spaces, passthrough and
UI layers. The emulated game process, current level, saves and Diorama MR
settings remain in memory. A ten-second cooldown prevents a recovery loop.

`PETARI_XR_RESET_MS` remains available in `petari_debug.env` as a one-shot
test hook for validating the session reconstruction without recording video.
