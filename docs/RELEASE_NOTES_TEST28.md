# Diorama MR test 28

The Diorama tab now has an **Effect quality** choice:

- **Original** preserves the game's full particle emission.
- **Adaptive** uses the Quest runtime's GPU measurements to move between
  100%, 75% and 50% emission after sustained load, with slower recovery to
  avoid oscillation.
- **Reduced** holds emission at 50% for an immediate A/B comparison.

Only newly emitted 3D particles are adjusted. Existing particles finish
normally, and 2D/HUD particles, projectile objects, collisions and gameplay
are unchanged. Leaving the diorama resets Adaptive to 100% for the next scene.

The ten-second particle diagnostics from test 27 remain enabled so the effect
count and GPU response can be compared in the same cannon-heavy scene.
