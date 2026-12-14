# 0.1.28 Diorama MR test 23

Superseded by test 24. Session reconstruction worked, but a ten-second
cooldown could let the recording-start overlay consume the recovery and then
block the recording-stop overlay where the duplicated image appeared.

After a Meta system overlay returns focus, this build watches the runtime's
`/perfmetrics_meta/compositor/dropped_frame_count` counter for four seconds.
It does not use `xrWaitFrame` cadence and does not react to frames discarded
while the system menu itself is open.

If at least twelve additional compositor frames are dropped across three
separate samples while the game is focused, the app destroys and recreates
its OpenXR session and all session-owned swapchains, spaces, passthrough and
UI layers. The emulated game process, current level, saves and Diorama MR
settings remain in memory. A ten-second cooldown prevents a recovery loop.
