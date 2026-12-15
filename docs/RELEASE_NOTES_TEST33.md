# Super Mario Galaxy Diorama MR 0.1.38 test 33

This release consolidates the headset-tested Diorama MR build and keeps the
separate Android package `com.galateainteractive.galaxyquest.tabletopmr`, so it
can remain installed beside upstream GalaxyQuest.

## Highlights

- **Adaptive effect quality is the clean-install default.** Newly emitted 3D
  smoke, trails, sparks and explosions stay at 100% normally and step to 75%
  or 50% only after sustained GPU pressure. Existing effects finish normally;
  HUD effects, gameplay objects, projectiles, collisions and game logic are
  unchanged. Original and Reduced remain available for comparison.
- **Dynamic resolution remains enabled by default**, ranging from 0.70 to
  1.60 times Meta's recommended eye size. It rises again whenever the scene
  has GPU headroom. Water-heavy galaxies may still benefit from manually
  lowering the floor to 0.65.
- **Quest recording recovery is hardened.** When the system recording overlay
  leaves the eye compositor presenting a stale or doubled frame, the app
  rebuilds the OpenXR session and resumes the game without changing save data.
- **The Quest launcher icon uses the direct 512 px artwork.** The adaptive
  layer that caused the headset to shrink the logo twice was removed; the
  upper wordmark receives a subtle launcher-size prefilter while Diorama MR
  remains unchanged.

## Defaults for a clean installation

- Static Diorama: on
- Room color tint: on; rendered Sky background: off
- Spatial game audio: on
- Effect quality: Adaptive
- Lowest resolution: 0.70; highest resolution: 1.60
- Smooth motion/Application SpaceWarp: on at 120 Hz

Existing installations keep values already saved in `petari_vr.ini`.

## Install

Use `Super-Mario-Galaxy-Diorama-MR-Installer-windows-x86_64.exe` with your own
Super Mario Galaxy ISO, RVZ, WBFS, NKit ISO or extracted disc folder. The
release contains no Nintendo game data. Updating the APK preserves converted
game files, settings and saves.

## Credits and licenses

The Diorama MR concept, direction and testing are by Galatea Interactive and
the implementation was developed in collaboration with OpenAI Codex, on top
of bigmak94's GalaxyQuest native VR port and the Petari decompilation by
SMGCommunity. See `LICENSE`, `decomp/LICENSE-Petari.txt` and
`THIRD_PARTY_NOTICES.md` for the project and bundled component notices.
