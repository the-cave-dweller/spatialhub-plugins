# Backgrounds: what is left to move

[Back to the README](../README.md)

Already in SpatialHub's tree on the way out: one header for both screen-saver drivers' scene logic (`src/saver_scene.h`), the
screen savers' keeper as a registered child of `serve` (`src/service_children.h`), a configurable scene address, and the Fondos
switch tied to the catalogue. Next, in order:

1. the 2D driver (`spatialhub screensaver`) as this plugin's `bin/screensaver`, built against a small SpatialHub library;
2. the keeper as this plugin's `bin/service`, with serve's state in a state file;
3. the Fondos page as `panel.so` (needs video-preview rows in the panel ABI);
4. the Full 3D driver's scene behind the viewer's scene stage;
5. wallpapers, lock screen, scene downloads, libmpv video and the Plasma packages here; SpatialHub then builds and runs
   without them and its Fondos tab hides itself.
