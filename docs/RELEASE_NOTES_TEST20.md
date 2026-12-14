# 0.1.25 Diorama MR test 20

Superseded by test 21. Quest logs showed that the same fault also occurs with
SpaceWarp disabled, so delaying SpaceWarp did not address its cause.

Test 19 correctly reset the application's frame and motion history after the
Quest recording overlay, but headset logs showed that Horizon OS continued to
destabilize Application SpaceWarp for several seconds after returning focus.

This build keeps SpaceWarp disconnected for five seconds after focus returns.
During that interval the app uses its ordinary paired 120 Hz renderer, which
does not depend on the capture compositor's synthesis history. SpaceWarp is
re-enabled with fresh motion history only after the system has settled.

The high-resolution adaptive Quest icon introduced in test 19 is retained.
