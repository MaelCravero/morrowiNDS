# Adapted from https://github.khronos.org/glTF-Tutorials/BlenderGltfConverter/

import sys
import bpy
import argparse
import os
import subprocess

MODIFIER_NAME = "DecimateMod"


class NifConvertor:
    def __init__(self, output_dir):
        self.debug = False
        self.output_dir = output_dir
        self.textures_dir = os.path.join(output_dir, "textures")

        if not os.path.exists(self.textures_dir):
            os.makedirs(self.textures_dir)

    def downscale_factor(self, nif_file):
        if "head" in nif_file:
            return 2

        if "i\\" in nif_file:
            return 8

        return 4

    def convert_texture(self, nif_file, texture_name):
        tx_input = os.path.join("assets/textures", texture_name + ".dds")

        # Get texture dims
        res = subprocess.run(
            ["convert", tx_input, "-print", "%w %h\n", "/dev/null"],
            capture_output=True, check=True
        )

        dims = res.stdout.decode().split(" ")
        assert (len(dims) == 2)

        target_size = int(dims[0]) / self.downscale_factor(nif_file)

        # Convert to PNG and resize.
        tx_convert = os.path.join(self.output_dir, "convert.png")
        res = subprocess.run(
            ["convert", tx_input, "-resize", str(target_size),
                "-print", "%w %h\n", tx_convert],
            capture_output=True, check=True
        )

        new_dims = res.stdout.decode().split(" ")

        # Copy the texture for manual checks
        if self.debug:
            tx_png = os.path.join(self.textures_dir, texture_name + ".png")
            res = subprocess.run(
                ["convert", tx_input, "-resize", "64", tx_png],
                capture_output=True
            )

        # Convert to DS format.
        tx_output = os.path.join(self.textures_dir, texture_name)
        res = subprocess.run(["/opt/blocksds/core/tools/grit/grit",
                              tx_convert,
                              "-ftb", "-fh!", "-W1", "-o" + tx_output])

        # Remove temporary conversion file
        if not self.debug:
            os.unlink(tx_convert)

        return new_dims


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Convert to OBJ")
    parser.add_argument(
        "-in",
        "--input-path",
        help="Path to the file to convert")
    parser.add_argument(
        "-out",
        "--output-dir",
        help="Path to the output dir")

    argv = sys.argv
    if "--" not in argv:
        argv = []
    else:
        argv = argv[argv.index("--") + 1:]

    args = parser.parse_args(argv)

    input_path = args.input_path
    meshes_dir = os.path.join(args.output_dir, "meshes")

    convertor = NifConvertor(args.output_dir)

    if not os.path.exists(meshes_dir):
        os.makedirs(meshes_dir)

    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.delete()

    bpy.ops.import_scene.mw(filepath=input_path)

    selection = bpy.context.selected_objects

    bpy.ops.object.select_all(action="DESELECT")

    # https://gist.github.com/lukicdarkoo/9e6ef42882fd18c34556bd7a4991c3cd
    # modifier = bpy.context.object.modifiers.new(MODIFIER_NAME, "DECIMATE")
    # modifier.ratio = 0.025
    # bpy.ops.object.modifier_apply(modifier=MODIFIER_NAME)

    # bpy.ops.export_scene.obj(filepath=output_path)

    input_file = os.path.basename(input_path)
    metadata = os.path.join(meshes_dir, input_file)

    scale = 5.0

    with open(metadata, "w") as metadata_file:
        for obj in selection:
            if (obj.type != 'MESH'):
                continue

            obj.select_set(True)
            obj.scale = (scale, scale, scale)

            name = bpy.path.clean_name(obj.name)

            if "Object" in obj.name:
                continue

            print(f"Exporting {obj.name}")
            obj_path = os.path.join(meshes_dir, name + ".obj")
            bpy.ops.export_scene.obj(filepath=obj_path, use_selection=True)

            material = obj.material_slots[0].name
            texture = bpy.data.materials[material].mw.texture_slots[0]

            texture_name = texture.texture_node.image.name[:-4].lower()

            metadata_file.write(f'"{name}"\n')
            metadata_file.write(f'"{texture_name}.img.bin"\n')

            new_dims = convertor.convert_texture(input_file, texture_name)
            metadata_file.write(f"{new_dims[0]} {new_dims[1]}")

            # Convert obj to DS Display List
            dsm_path = os.path.join(meshes_dir, name)

            res = subprocess.run(
                ["python3",
                 "/opt/blocksds/external/nitro-engine/tools/obj2dl/obj2dl.py",
                 "--input",
                 obj_path,
                 "--output", dsm_path, "--texture", new_dims[0], new_dims[1]],
                check=False
            )

            mtl_path = os.path.join(meshes_dir, name + ".mtl")
            os.unlink(obj_path)
            os.unlink(mtl_path)

    bpy.ops.object.select_all(action="SELECT")
