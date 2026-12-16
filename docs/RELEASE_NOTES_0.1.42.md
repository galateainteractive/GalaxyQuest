# Super Mario Galaxy Diorama MR v0.1.42

This release adds tracked Mario gloves and a compact hand HUD, and hardens
recovery after recording a video with the Meta system recorder. It was tested
on Meta Quest 3S before publication.
It keeps the separate Android package
`com.galateainteractive.galaxyquest.tabletopmr`, so it can remain installed
beside upstream GalaxyQuest.

## Highlights

- **Mario gloves are enabled by default.** Galaxy's own left and right glove
  models follow the player's hands at a calibrated physical size. The gloves
  work with controllers and standard Quest hand poses and remain the same
  real-world size at every diorama zoom.
- **The optional Hand HUD is enabled by default.** Life, star-bit and
  contextual counters are cropped into small cards above both hands. The
  normal HUD is hidden only while both hands are tracked; dialogue, character
  text, pointer interfaces and menus automatically use the full panel.
- **Meta recording recovery now covers short compositor bursts.** After the
  system recording overlay closes, a cumulative compositor stall triggers a
  clean OpenXR session rebuild even when the dropped frames arrive in only a
  few samples. This fixes the doubled image visible while moving the head
  without changing game data or saves.
- Adaptive effect quality and dynamic resolution remain enabled by default.
  Water-heavy galaxies may still benefit from lowering the resolution floor
  from 0.70 to 0.65.

## Defaults for a clean installation

- Mario gloves: on; Hand HUD: on
- Static Diorama: on
- Room color tint: on; rendered Sky background: off
- Spatial game audio: on
- Effect quality: Adaptive
- Lowest resolution: 0.70; highest resolution: 1.60
- Smooth motion/Application SpaceWarp: on at 120 Hz

Existing installations keep values already saved in `petari_vr.ini`; the new
hand options use their enabled defaults until changed.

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
