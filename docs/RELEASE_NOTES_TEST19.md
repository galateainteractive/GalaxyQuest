# 0.1.24 Diorama MR test 19

Superseded by test 22. The recording-resume experiment was removed after
device logs showed that `xrWaitFrame` remained regular while the compositor
was presenting stale frames. The adaptive launcher icon is retained.

This test build keeps the same Android package and player data as test 18.
Installing it as an update preserves the converted game files, settings and
saves.

## Changes

- Resynchronizes frame timing and Application SpaceWarp after the Quest
  system menu or recording overlay returns focus to the game. The first
  resumed frame is submitted without SpaceWarp, then two fresh frames opt out
  of extrapolation before normal synthesis resumes.
- Requests the selected display refresh rate and sustained performance levels
  again after focus returns.
- Adds a high-resolution adaptive Quest launcher icon while retaining the
  existing legacy icon as a fallback. The supplied Diorama MR artwork is kept
  unchanged; the adaptive master only adds a safe black margin for headset
  launcher masks.

## Recording-resume check

1. Start gameplay and begin a Quest camera recording.
2. Return to the game for a few seconds.
3. Open the system menu, stop the recording and return to the game.
4. Check that the scene settles immediately instead of continuing with a
   shaking or doubled image.
