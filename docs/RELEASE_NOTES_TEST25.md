# Diorama MR test 25

This diagnostic build keeps the capture-recovery fix from test 24 and adds
lightweight scene-complexity measurements for investigating heavy levels.

- Every ten seconds in a diorama, the log records GX draws, renderer batches,
  VR indices, blended geometry, EFB copies, screen effects and texture count.
- The game's existing actor-frustum tests report how much is already culled
  and how many visible tests fall below projected-size thresholds of 1%, 0.5%
  and 0.25% of the view height.
- The measurements do not hide objects or otherwise alter level rendering.
  They are intended to choose a conservative culling threshold from several
  representative levels before enabling any optimization.
