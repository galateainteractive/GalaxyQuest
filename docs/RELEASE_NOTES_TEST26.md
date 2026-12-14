# Diorama MR test 26

This diagnostic build extends test 25's level-independent performance logging.
It does not change the rendered image or culling policy.

- EFB copies are classified by source size, half-resolution flag, format,
  depth/color use, clear flag, unique destination and whether a later draw in
  the same frame samples the result.
- Copy area is reported in full-eye-frame equivalents, making a sequence of
  large copies distinguishable from many inexpensive small captures.
- Blended geometry is split into draw, batch and index counts, including the
  part that does not write depth and is most likely to create overdraw.
- Approximate TEV-stage and texture-use work is reported for the VR scene.

The goal is to identify a safe renderer-wide optimization that benefits all
levels, rather than adding stage-specific exceptions.
