# Adapted from https://github.khronos.org/glTF-Tutorials/BlenderGltfConverter/

import sys
import bpy
import argparse
import os
import subprocess

MODIFIER_NAME = "DecimateMod"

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
    output_dir = args.output_dir

    if not os.path.exists(output_dir):
        os.makedirs(output_dir)

    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.delete()

    bpy.ops.import_scene.mw(filepath=input_path)
    # bpy.ops.import_scene.nif(filepath=input_path)
    # bpy.ops.import_scene.nif(
    #     # scale_correction=0.0005,
    #     filepath=input_path)

    selection = bpy.context.selected_objects

    bpy.ops.object.select_all(action="DESELECT")

    # https://gist.github.com/lukicdarkoo/9e6ef42882fd18c34556bd7a4991c3cd
    # modifier = bpy.context.object.modifiers.new(MODIFIER_NAME, "DECIMATE")
    # modifier.ratio = 0.025
    # bpy.ops.object.modifier_apply(modifier=MODIFIER_NAME)

    # bpy.ops.export_scene.obj(filepath=output_path)

    metadata = os.path.join(output_dir, os.path.basename(input_path))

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
            obj_path = os.path.join(output_dir, name + ".obj")
            # bpy.ops.export_mesh.obj(filepath=path)
            bpy.ops.export_scene.obj(filepath=obj_path, use_selection=True)
            obj.select_set(False)

            metadata_file.write(name)
            metadata_file.write('\n')

            # Convert obj to DS Display List
            dsm_path = os.path.join(output_dir, name)

            res = subprocess.run(["python3",
                                  "/opt/blocksds/external/nitro-engine/tools/obj2dl/obj2dl.py",
                                  "--input",
                                  obj_path,
                                  "--output", dsm_path, "--texture", "256", "128"],
                                 check=False)

            mtl_path = os.path.join(output_dir, name + ".mtl")
            os.unlink(obj_path)
            os.unlink(mtl_path)

    bpy.ops.object.select_all(action="SELECT")
