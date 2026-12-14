# Diorama MR test 27

This diagnostic build marks every draw emitted by Galaxy's JPA particle
system. It does not reduce effects or otherwise change the rendered image.

The ten-second renderer report now separates particle draws, batches, total
indices and blended indices, including their share of all blended geometry
and VR draws. A representative heavy scene can therefore tell us whether a
renderer-wide adaptive effects-quality option would recover meaningful GPU
headroom without stage-specific changes.
