# Super Mario Galaxy Diorama MR 0.1.23 test 18

This is a pre-release of the Galatea Diorama Mods mixed-reality edition for
Meta Quest 3 and Quest 3S.

## Highlights

- Transparent room-scale Super Mario Galaxy diorama with grab, scale, zoom,
  recenter and static-world controls.
- Static Diorama is now the clean-install default. Mario is placed in front at
  the widest zoom, and the miniature stays fixed while Mario runs around the
  full gravity of a planet, including walls and its underside. Two grips can
  freely reorient it, **Align static world** can put Mario upright on demand,
  and large pipe or zone warps trigger an automatic recenter. The original
  moving presentation remains available by disabling Static Diorama.
- Headset-relative movement and spatial game audio, with distance attenuation
  and a quiet minimum volume for far-away Mario and world sounds.
- Direct level and mission selection for testing.
- Two independent passthrough treatments: an optional rendered sky background,
  and a real-room colour tint that is enabled by default and follows each
  world's palette. Either can be turned off separately.
- Dynamic resolution with a `0.70` default floor and special handling for
  water-heavy scenes.
- Restyled self-contained Windows installer for a user-owned ISO, RVZ, WBFS,
  NKit ISO or extracted disc folder, matching the Galatea Diorama Mods visual
  identity.

## Install

Use `Super-Mario-Galaxy-Diorama-MR-Installer-windows-x86_64.exe` on Windows, or
follow the manual instructions in the repository. The installer includes the
APK and required open-source tools. It does not include Super Mario Galaxy or
any Nintendo game data.

This build uses the separate Android package
`com.galateainteractive.galaxyquest.tabletopmr`, so it can remain installed
beside the upstream GalaxyQuest app.

## Credits and licenses

The Diorama MR concept, direction and testing are by Galatea Interactive and
the implementation was developed in collaboration with OpenAI Codex, on top
of the original GalaxyQuest native VR port. GalaxyQuest builds on the Petari
decompilation by SMGCommunity. DolphinTool, AMD FidelityFX CAS, Inter, Khronos
OpenXR and Android NDK components retain their respective licenses.

See `LICENSE`, `decomp/LICENSE-Petari.txt` and `THIRD_PARTY_NOTICES.md`. The
installer contains the applicable project, Python and Dolphin license files.
Its DolphinTool build corresponds to
[`f84df02055ab9610feec48e65648cac5a3c098fa`](https://github.com/dolphin-emu/dolphin/tree/f84df02055ab9610feec48e65648cac5a3c098fa),
with recursive submodules as recorded by the installer build workflow.

Super Mario Galaxy, Mario and their logos are trademarks of Nintendo. This is
an unofficial fan project, not affiliated with or endorsed by Nintendo.
