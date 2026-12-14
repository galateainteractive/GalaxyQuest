# 0.1.26 Diorama MR test 21

Tests 19 and 20 are superseded. Resetting or delaying SpaceWarp did not repair
the fault because Horizon OS continued starving ordinary OpenXR frames after
the built-in recorder stopped.

This build watches `xrWaitFrame` cadence only during the first two seconds
after returning from a system overlay. Three waits longer than 35 ms trigger a
single automatic Android activity cycle. That cycle gives Horizon OS the same
OpenXR `STOPPING -> IDLE -> READY -> FOCUSED` lifecycle observed when headset
standby repaired the image, while the game process and current level remain in
memory.

There is no player-facing restart button. Recovery is automatic and may show a
brief black interval while Horizon OS recreates the immersive session. If the
helper activity cannot take focus, a three-second timeout resumes the game
without repeatedly retrying.

Normal overlay returns that maintain the expected cadence do not reset the
session. A five-second cooldown prevents a recovery cycle from triggering
itself again.
