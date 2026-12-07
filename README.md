<div align="center">

# SpatialHub plugins

**Build your own plugins for [SpatialHub](https://github.com/the-cave-dweller/SpatialHub), the 3D and depth runtime for
Linux, and get the scenes of its 3D screen savers.**

![3D screen saver figures floating over a desktop with windows](docs/img/scenes-over-windows.png)

<sub>The Backgrounds plugin's scenes, drawn by SpatialHub over a desktop with windows.</sub>

</div>

---

[What you get](#what-you-get) · [What's here](#whats-here) · [Backgrounds and its scenes](#backgrounds-and-its-scenes) · [The example plugin](#the-example-plugin) ·
[Write a plugin](#write-a-plugin) · [How SpatialHub installs plugins](#how-spatialhub-installs-plugins) · [Install SpatialHub](#install-spatialhub) ·
[Licence](#licence)

## What you get

<table>
<tr>
<td width="50%" valign="top">
<img src="docs/img/scene-toasters.jpg" alt="Flying toasters in 3D over a desktop with windows">
<b>Twenty screen saver scenes.</b> Drawn in 3D on the Odyssey 3D and flat on any other screen, over your windows.
<a href="#backgrounds-and-its-scenes">Scenes</a>
</td>
<td width="50%" valign="top">
<img src="docs/img/scene-cats.jpg" alt="Cats walking on top of desktop windows">
<b>They know your windows.</b> Cats walk along window edges and peek in over a maximized one.
<a href="backgrounds/scenes">Sources</a>
</td>
</tr>
<tr>
<td valign="top">
<img src="docs/img/plugin-anatomy.svg" alt="A plugin folder: plugin.conf names the panel, service, cli, viewer and layer modules">
<b>A plugin is a folder.</b> A manifest and plain C modules for the hub, a service, a command, the viewer or the game.
<a href="#write-a-plugin">Write one</a>
</td>
<td valign="top">
<img src="docs/img/plugins-page.jpg" alt="SpatialHub's Settings tiles and its Plugins page with cards">
<b>Installed from SpatialHub.</b> Settings › Plugins lists every plugin as a card with its state, switch and updates.
<a href="#how-spatialhub-installs-plugins">How</a>
</td>
</tr>
</table>

## What's here

| Folder | What it is |
| --- | --- |
| [`include/spatialhub/plugin.h`](include/spatialhub/plugin.h) | The plugin interface: the `plugin.conf` manifest, the hub's panel module ABI, services, commands and per-monitor settings. A copy of SpatialHub's own, kept identical. |
| [`examples/hello`](examples/hello) | The smallest plugin with a hub page: one switch, kept in its own settings file. |
| [`backgrounds`](backgrounds) | The **Backgrounds** plugin (Fondos): video wallpapers, 3D screen savers and the lock screen. Its manifest is here; its code is moving out of SpatialHub step by step. |
| [`backgrounds/scenes`](backgrounds/scenes) | The screen savers' **scenes**: GLSL sources, compiled SPIR-V per interface (`1/`, `2/`), meshes and an `index`. SpatialHub downloads them from here. |

Neural rendering has its own repository: **[spatialhub-neural](https://github.com/the-cave-dweller/spatialhub-neural)**.

## Backgrounds and its scenes

SpatialHub's screen savers draw these scenes in 3D on the Odyssey 3D, and flat on any other screen, over your desktop
and its windows. Twenty scenes are here:

`ball` · `bubbles` · `cats` · `gears` · `gnomes` · `knots` · `lights` · `penguins` · `pipes` · `polyhedra` · `recorded` ·
`retro` · `rodents` · `ships` · `skeletons` · `snow` · `spikyballs` · `stars` · `superquadrics` · `toast`

- Six of them (`ball`, `bubbles`, `lights`, `recorded`, `snow`, `stars`) also ship inside SpatialHub.
- The rest download on demand from **Fondos › Screen saver** and update themselves after a program update.
- Each program version reads one **interface folder** (`2/` for SpatialHub 2.6.29 and newer, `1/` for older ones), so an
  older install keeps the scenes it understands.
- To serve them from somewhere else: `scenes_url` in `~/.config/spatialhub/plugins/backgrounds.conf`, or
  `SPATIALHUB_SCENES_URL`.

## The example plugin

```sh
cc -shared -fPIC -O2 -Iinclude examples/hello/panel.c -o examples/hello/panel.so
SPATIALHUB_PLUGIN_PATH=$PWD/examples spatialhub settings
```

SpatialHub opens with a new **Hola** page whose switch is saved in `~/.config/spatialhub/plugins/hello.conf`.
`spatialhub plugin list` shows it next to SpatialHub's own plugins and the third-party tools it knows, and
`spatialhub plugin path` says where it looks.

## Write a plugin

A plugin is a folder with a **`plugin.conf`** manifest and the modules it names:

```ini
id = hello                 # folder name, settings file name and catalogue id
abi = 1                    # SHP_ABI_VERSION: a plugin of another ABI is listed but not loaded
version = 1.0.0
name = Hola
description = Un ejemplo: una página con un interruptor.
category = tools           # neural, effects, upscaling, framegen, backgrounds, stores or tools
display = any              # any, 3d or 2d
requires = desktop:kde     # optional: desktop:kde, session:wayland, layer, viewer, gpu:nvidia, gpu:rtx40
panel = panel.so           # a hub module: pages and rows
```

The modules are plain C shared objects built against [`include/spatialhub/plugin.h`](include/spatialhub/plugin.h):

- **`panel`**: exports `shp_panel_entry(host_abi)` and returns its pages and rows (switches, sliders, choices, buttons,
  notes). SpatialHub draws them in its own style, with the mouse and the controller.
- **`service`**: a separate program `spatialhub serve` keeps running (`service_when = always | desktop | session3d`),
  with or without systemd. **`cli`**: `spatialhub <id> …` runs it.
- **`viewer`** and **`layer`**: modules for SpatialHub's viewer stages and the game's Vulkan layer, as the neural
  plugin does.
- **Settings** go in `~/.config/spatialhub/plugins/<id>.conf`; a `[@<monitor>]` section holds what belongs to one
  display. Runtime state goes in `~/.local/state/spatialhub/plugins/<id>/`.
- Every struct that can grow starts with `struct_size`, and a reader checks it before touching a later field.

Keep the header identical to SpatialHub's (SpatialHub's is the reference). What is still moving out of SpatialHub
into the Backgrounds plugin: [docs/ROADMAP.md](docs/ROADMAP.md).

## How SpatialHub installs plugins

<img align="right" src="docs/img/first-run-picker.png" width="360" alt="SpatialHub's first-run plugin picker, with the essentials and the plugins by group">

- **First start:** a window lists the essentials and every plugin by group; tick what you want and press
  **Download selected**, or **Not now**.
- **Settings › Plugins** (*Complementos*): every plugin with its state (built in, installed, detected or not installed),
  its switch, **Download** or **Install**, and **Remove**. Third-party tools that cannot be downloaded reliably are only
  detected, with a link to their author.
- **Terminal:** `spatialhub plugin list | enable | disable | remove | essentials | path`.
- **Where they go:** `~/.local/share/spatialhub/plugins/<id>/` for your user, `/usr/lib/spatialhub/plugins/<id>/` from a
  distribution package. `SPATIALHUB_PLUGIN_PATH` adds folders, as in the example above.

<br clear="right">

## Install SpatialHub

The plugins need SpatialHub **3.0** or newer. One line, in a terminal:

```sh
curl -fsSL https://raw.githubusercontent.com/the-cave-dweller/SpatialHub/main/get.sh | sh
```

| Distribution | Package on the [latest release](https://github.com/the-cave-dweller/SpatialHub/releases/latest) | Install |
| --- | --- | --- |
| Arch Linux, CachyOS, EndeavourOS, Manjaro | `spatialhub-<version>-<commit>-arch-x86_64.pkg.tar.zst` | `sudo pacman -U spatialhub*-arch-x86_64.pkg.tar.zst` |
| Debian 13 | `…-debian-13-x86_64.deb` | `sudo apt install ./spatialhub*-debian-13-x86_64.deb` |
| Ubuntu 26.04 / 24.04 | `…-ubuntu-26.04-x86_64.deb` / `…-ubuntu-24.04-x86_64.deb` | `sudo apt install ./spatialhub*-ubuntu-*-x86_64.deb` |
| Fedora 45 / 44 | `…-fedora-45-x86_64.rpm` / `…-fedora-44-x86_64.rpm` | `sudo dnf install ./spatialhub*-fedora-*-x86_64.rpm` |
| openSUSE Tumbleweed | `…-opensuse-tumbleweed-x86_64.rpm` | `sudo zypper install --allow-unsigned-rpm ./spatialhub*-opensuse-tumbleweed-x86_64.rpm` |

Each package has a `.sha256` next to it and an optional `spatialhub-workshop-…` package. Prebuilt archives for source
installs and the updater: the rolling [`paquetes`](https://github.com/the-cave-dweller/SpatialHub/releases/tag/paquetes)
release. Neural rendering:
[spatialhub-neural releases](https://github.com/the-cave-dweller/spatialhub-neural/releases/latest) or
`curl -fsSL https://raw.githubusercontent.com/the-cave-dweller/spatialhub-neural/main/install.sh | sh`.
Everything else: [SpatialHub's README](https://github.com/the-cave-dweller/SpatialHub#install).

## Licence

[PolyForm Noncommercial 1.0.0](LICENSE), the same as SpatialHub: free for noncommercial use; the author keeps commercial use. Earlier commits keep CC BY-NC-SA 4.0 ([LICENSES/README](LICENSES/README)). The scenes carry their
own notices in `backgrounds/scenes` (`COPYING.toasters`) and [LICENSES/MIT-origins.txt](LICENSES/MIT-origins.txt).
