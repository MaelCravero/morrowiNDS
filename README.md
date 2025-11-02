# MorrowiNDS

MorrowiNDS aims to port and run Morrowind, or at least parts of it, on the
Nintendo DS. No ROM or assets are included in this repository: you need to own
the game and build the ROM yourself.

It currently is more of a proof of concept: it can convert and import some
assets from the base game, and render parts of a single cell. There are caveats
of course, as the NDS is not built to support a full 3D open-world game, and has
very limited 3D graphics, memory and power.

## What does it look like?

![](img/mwnds.gif)

The NDS can only render 2048 polygons at once. That's not many! You can see
in the gif that some objects are only rendered as billboards (2d objects in a
3d world) to save up polygons. Even then, this is not sufficient and if you get
too many objects in your field of you, some of them will disappear due to
exceding the polygon limit.

![](img/mwnds_decimate.gif)

Since meshes need to be converted from NIF to OBJ using Blender, we can
"decimate" them to reduce the polygon count, which produces lower fidelity
meshes compared to the original but does reduce the poly count. Similarly,
texture memory is very limited so all textures are compressed as well.

## How does it work?

Everything is built on top of AntonioND's BlocksDS and Nitro Engine, which
serve as the base game engine and handles any kind of rendering.

Morrowind uses two main kind of data files:

- .bsa files are archives containing all game assets.
- .esm files are master files containing all game content, other than assets.
  This includes scripts, cell descriptions, book texts...

Since data formats inside the BSA are not compatible with Nitro Engine, the BSA
has to be extracted first, and assets need to be converted. ImageMagick handles
icons conversion, and meshes are converted using a Morrowind specific Blender
plugin.

The ESM file itself is directly included in the ROM.

The current POC loads the cell corresponding to Caius Cosades' House from the
ESM, and renders some corresponding assets.

## Build and run

### Prerequisites

These are needed to convert assets and build the ROM. Versions listed are the
ones I use, more recent versions have not been tested and may or may not work.

- [Morrowind GOTY, steam release](https://store.steampowered.com/app/22320/The_Elder_Scrolls_III_Morrowind_Game_of_the_Year_Edition/)
- [BlocksDS](https://blocksds.skylyrac.net/docs/), version 1.7.0
- [Nitro Engine](https://github.com/AntonioND/nitro-engine), version 0.15.2
- [NightFox's Lib](https://github.com/knightfox75/nds_nflib), version 1.1.8
- [Blender](https://www.blender.org/), version 3.0.1
- [io_scene_mw](https://github.com/Greatness7/io_scene_mw) (Blender plugin), version 0.8.104
- ImageMagick 6.9.11

### Clone and build

```
git clone git@github.com:MaelCravero/morrowiNDS.git
cd morrowiNDS
git submodule --init --recursive
./setup_assets.sh <path to your Morrowind Data Files>
./build.py
```

### Run

The resulting ROM is `MorrowiNDS.nds`. You can run it on hardware or in
an emulator (tested with melonDS 1.0).
