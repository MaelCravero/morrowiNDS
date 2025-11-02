#!/usr/bin/env python3

import bpy

import yaml
import json
import shutil
import sys

from pathlib import Path
from dataclasses import dataclass

from wand.image import Image
from architectds.architectds import NitroFS, Arm9Binary, NdsRom

# Scale factor for imported meshes.
SCALE = 5

# List of assets to convert
ASSETS_YML = Path("assets.yml")
ASSETS_DIR = Path("assets")
TEXTURES_DIR = ASSETS_DIR / "textures"
MESHES_DIR = ASSETS_DIR / "meshes"
ICONS_DIR = ASSETS_DIR / "icons"

BUILD_MISC = Path("build/misc")
BUILD_MESHES = Path("build/meshes")
BUILD_MODELS = Path("build/models")
BUILD_TEXTURES = Path("build/textures")
BUILD_ICONS = Path("build/icons")

all_build_dirs = [
    Path("build"),
    BUILD_MISC,
    BUILD_MESHES,
    BUILD_MODELS,
    BUILD_TEXTURES,
    BUILD_ICONS,
]


def icon_to_png(icon_path: Path) -> None:
    print(f"Converting icon {icon_path}...")
    assert icon_path.is_file()

    out_path = BUILD_ICONS / icon_path.name.replace("\\", "_")

    with Image(filename=icon_path).convert("png") as png:
        png.save(filename=out_path.with_suffix(".png"))
        px = png[1][1]  # Get value of a corner pixel for background transparency

    bg_red = int(px.red * 255)
    bg_green = int(px.green * 255)
    bg_blue = int(px.blue * 255)

    with open(out_path.with_suffix(".grit"), "w") as grit:
        # 16 bit texture bitmap, set black as transparent
        # FIXME transparency is broken on some icons (e.g. bottles)
        grit.write(f"-gx -gb -gB16 -gT{bg_red:02x}{bg_green:02x}{bg_blue:02x}\n")


def downscaled_size(img: Image) -> tuple[int, int]:
    width, height = img.width, img.height
    assert width % 8 == 0 and height % 8 == 0
    min_dim = min(width, height)
    assert min_dim >= 8
    if min_dim == 8:
        return width, height

    # TODO some textures (such as faces) shouldn't be downscaled as much
    scale = 16 / min_dim
    return int(width * scale), int(height * scale)


def texture_size(texture_file: Path) -> tuple[int, int]:
    with Image(filename=texture_file) as img:
        return downscaled_size(img)


def texture_to_png(texture_path: Path) -> None:
    print(f"Converting texture {texture_path}")
    assert texture_path.is_file()

    out_path = BUILD_TEXTURES / texture_path.name.replace("\\", "_")

    with Image(filename=texture_path) as texture:
        width, height = downscaled_size(texture)

        texture.resize(width, height)
        texture.convert("png").save(filename=out_path.with_suffix(".png"))

    with open(out_path.with_suffix(".grit"), "w") as grit:
        # 16 bit texture bitmap, force alpha bit to 1
        grit.write("-gx -gb -gB16 -gT! \n")


@dataclass
class MeshMeta:
    name: str
    texture: str

    def __init__(self, name, texture):
        self.name = name
        self.texture = texture


def process_nif(nif_path: Path) -> list[MeshMeta]:
    """
    Extract meshes from a nif to .obj files and convert its textures. Generate
    a metadata file with names of all meshes, associated textures and texture
    sizes for this nif file.
    """
    print(f"Converting mesh {nif_path}")
    assert nif_path.is_file()

    # Delete initial scene content
    bpy.ops.wm.read_factory_settings(use_empty=True)
    # bpy.ops.object.select_all(action="SELECT")
    # bpy.ops.object.delete()

    # TODO auto-install add-on
    bpy.ops.preferences.addon_enable(module="io_scene_mw")

    # Import nif file
    bpy.ops.import_scene.mw(filepath=str(nif_path))

    # Save the selection of all parts of the nif for iteration.
    selection = bpy.context.selected_objects

    # Bounding box dimensions
    dim_x = 0
    dim_y = 0
    dim_z = 0

    meta = []
    for obj in selection:
        # Include this object in bounding box
        dim_x = max(dim_x, SCALE * obj.dimensions.x)
        dim_y = max(dim_y, SCALE * obj.dimensions.y)
        dim_z = max(dim_z, SCALE * obj.dimensions.z)

        if obj.type != "MESH":
            continue

        # Deselect all, select only one object at a time.
        bpy.ops.object.select_all(action="DESELECT")
        obj.select_set(True)

        obj.scale = (SCALE, SCALE, SCALE)

        name = bpy.path.clean_name(obj.name)

        path = BUILD_MODELS / name

        # Skip unnamed dummy objects.
        if "Object" in obj.name:
            continue

        # Get texture name for this mesh. Extensions and casing are inconsistent
        # between .nif files and the .bsa archive, so we normalize it to
        # lowercase with no extension.
        material = obj.material_slots[0].name
        texture = bpy.data.materials[material].mw.texture_slots[0]

        texture_name = texture.texture_node.image.name
        if "." in texture_name:
            texture_name = texture_name.split(".")[0]
        texture_name += ".dds"

        # TODO decimate
        if len(obj.data.polygons) > 30:
            modifier = obj.modifiers.new("DecimateMode", "DECIMATE")
            modifier.use_collapse_triangulate = True
            modifier.ratio = 0.3

        obj_path = path.with_suffix(".obj")

        # Export the selected mesh to .obj
        # bpy.ops.wm.obj_export(
        #     filepath=str(path.with_suffix(".obj")), export_selected_objects=True
        # )

        bpy.ops.wm.obj_export(filepath=str(obj_path), export_selected_objects=True)

        # Remove unsupported "l" lines from resulting .obj
        with open(obj_path, "r") as f:
            lines = [l for l in f.readlines() if l[0] != "l"]

        with open(obj_path, "w") as f:
            f.writelines(lines)

        # Remove .mtl generated along with .obj
        path.with_suffix(".mtl").unlink(missing_ok=False)

        # TODO remove decimate

        texture_file = Path("assets/textures") / texture_name

        tex_size = texture_size(texture_file)

        with open(path.with_suffix(".json"), "w") as f:
            json.dump({"texture": tex_size}, f)

        # Fill metadata list for this mesh
        meta.append(MeshMeta(name, texture_name))

    return (dim_x, dim_y, dim_z), meta


def write_metadata(
    nif_path: Path, dims: tuple[float, float, float], metadata: MeshMeta
):
    with open(BUILD_MESHES / nif_path.name, "w") as f:
        f.write(f"{dims[0]:.2f} {dims[1]:.2f} {dims[2]:.2f}\n")
        for m in metadata:
            f.write(f'"{m.name}"\n')
            f.write(f'"{m.texture}"\n')


def convert_assets():
    morrowind_esm = ASSETS_DIR / "Morrowind.esm"
    assert morrowind_esm.is_file()
    morrowind_dst = BUILD_MISC / morrowind_esm.name

    if not morrowind_dst.is_file():
        print(f"Copying {morrowind_esm}...")
        shutil.copy(str(morrowind_esm), str(BUILD_MISC / morrowind_esm.name))

    with open(ASSETS_YML, "r") as assets:
        data = yaml.load(assets, Loader=yaml.FullLoader)

        textures: set[str] = set()

        for icon in data["icons"]:
            icon_to_png(ICONS_DIR / icon)

        for mesh in data["meshes"]:
            mesh_path = MESHES_DIR / mesh
            dims, metadata = process_nif(mesh_path)
            write_metadata(mesh_path, dims, metadata)
            textures.update({m.texture for m in metadata})

        for texture in textures:
            texture_to_png(TEXTURES_DIR / texture)


if "-c" not in sys.argv and "-fast" not in sys.argv:
    for dir in all_build_dirs:
        dir.mkdir(exist_ok=True)

    convert_assets()

if "-fast" in sys.argv:
    sys.argv.remove("-fast")

nitrofs = NitroFS()
nitrofs.add_nitro_engine_obj(in_dirs=[str(BUILD_MODELS)], out_dir="models")
nitrofs.add_grit(in_dirs=[str(BUILD_TEXTURES)], out_dir="textures")
nitrofs.add_grit(in_dirs=[str(BUILD_ICONS)], out_dir="icons")
nitrofs.add_files_unchanged(in_dirs=[str(BUILD_MESHES), str(BUILD_MISC)])
# TODO add proper font support. This just uses the font of the ne+nflib example.
nitrofs.add_files_unchanged(in_dirs=["assets/fnt"], out_dir="fnt")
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

nds = NdsRom(
    binaries=[arm9, nitrofs], nds_path="MorrowiNDS.nds", game_title="MorrowiNDS"
)

nds.generate_nds()
nds.run_command_line_arguments()
