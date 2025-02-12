#!/usr/bin/env python3

from architectds.architectds import NitroFS, Arm9Binary, NdsRom

nitrofs = NitroFS()
nitrofs.generate_image()

arm9 = Arm9Binary(
    cxxflags="-Wall -Wextra -O2 -std=gnu++17",
    sourcedirs=["source"],
    includedirs=["source"],
    libs=["NE", "nflib", "nds9"],
    libdirs=[
        "${BLOCKSDS}/libs/libnds",
        "${BLOCKSDSEXT}/nitro-engine",
        "${BLOCKSDSEXT}/nflib",
    ],
)
arm9.generate_elf()

nds = NdsRom(binaries=[arm9], game_title="MorrowiNDS", nitrofsdirs=["nitrofiles"])

nds.generate_nds()
nds.run_command_line_arguments()
