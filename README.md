# SpatialHub plugins

Plugins for [SpatialHub](https://github.com/the-cave-dweller/SpatialHub) in its plugin format: a folder with a `plugin.conf`
manifest and the modules it names, installed in `~/.local/share/spatialhub/plugins/<id>/` (per user) or
`/usr/lib/spatialhub/plugins/<id>/` (distribution packages). The interface is `include/spatialhub/plugin.h`, a copy of SpatialHub's
own (keep them identical; SpatialHub's is the reference). A plugin's settings live in `~/.config/spatialhub/plugins/<id>.conf`,
its runtime state in `~/.local/state/spatialhub/plugins/<id>/`.

| Folder | What | State |
|---|---|---|
| `examples/hello` | the smallest plugin with a hub page (a switch kept in its settings file) | works: `cc -shared -fPIC -O2 -Iinclude examples/hello/panel.c -o examples/hello/panel.so` |
| `backgrounds` | video wallpapers, Plasma packages, lock screen, screen-saver engine, YouTube downloader | being moved out of SpatialHub |
| `backgrounds/scenes` | the screen savers' scenes: GLSL sources, compiled `<abi>/*.spv`, meshes and `<abi>/index` | content ready; SpatialHub downloads from here once its `SPATIALHUB_SCENES_URL` points at `…/spatialhub-plugins/main/backgrounds/scenes/` |

The neural rendering plugin has its own repository: [spatialhub-neural](https://github.com/the-cave-dweller/spatialhub-neural).

## Trying a plugin without installing it

    SPATIALHUB_PLUGIN_PATH=$PWD/examples spatialhub settings

`spatialhub plugin list` shows every plugin SpatialHub knows (its own and third-party tools), and `spatialhub plugin path` where it
looks.

## Backgrounds: what is left to move

Already in SpatialHub's tree on the way out: one header for both screen-saver drivers' scene logic (`src/saver_scene.h`), the
screen savers' keeper as a registered child of `serve` (`src/service_children.h`), a configurable scene address, and the Fondos
switch tied to the catalogue. Next, in order:

1. the 2D driver (`spatialhub screensaver`, `src/linux/saver.cpp`, `saver_windows`, `window_shots`) as this plugin's `bin/screensaver`,
   built against a small SpatialHub library (VkDev, ScenePass, pantallas, wm);
2. the keeper as this plugin's `bin/service`, with serve's state (busy screens, the 3D screen, a game playing) in a state file;
3. the Fondos page as `panel.so` (needs video-preview rows in the panel ABI);
4. the Full 3D driver's block of `runViewerVk` behind the viewer's scene stage;
5. `wallpaper`, `lockscreen`, `screensavers`, `wallvideo` (libmpv) and the Plasma packages here; SpatialHub then builds and runs without
   them and its Fondos tab hides itself.

## Licence

CC BY-NC-SA 4.0, the same as SpatialHub: see [LICENSE](LICENSE) and [LICENSES/README](LICENSES/README). The scenes carry their
own notices in `backgrounds/scenes` (`COPYING.toasters`) and [LICENSES/MIT-origins.txt](LICENSES/MIT-origins.txt).
