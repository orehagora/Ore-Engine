"""Ore's Blender model editor. Launch with scripts/Start Model Editor.cmd."""

import json
import subprocess
import os
import sys
import uuid
from pathlib import Path

import bmesh
import bpy
from bpy.props import EnumProperty, FloatVectorProperty, IntProperty, StringProperty
from bpy_extras.io_utils import ExportHelper, ImportHelper


def set_positions(vertices, positions):
    for index, position in positions.items():
        vertices[index].co = position


def set_uvs(uv_layer, coordinates):
    for index, coordinate in coordinates.items():
        uv_layer.uv[index].vector = coordinate


def load_model(filepath):
    source = str(Path(filepath).resolve())
    old_objects = set(bpy.data.objects)
    if "FINISHED" not in bpy.ops.import_scene.gltf(filepath=source):
        raise ValueError("Could not import the GLB or glTF file.")
    imported = [obj for obj in bpy.context.view_layer.objects if obj not in old_objects]
    for obj in bpy.context.selected_objects:
        obj.select_set(False)
    for obj in imported:
        obj["ore_model_source"] = source
        obj.select_set(True)
    if imported:
        bpy.context.view_layer.objects.active = next((obj for obj in imported if obj.type == "MESH"), imported[0])
    return imported


def fork_selection():
    originals = set(bpy.context.selected_objects)
    if not originals or "FINISHED" not in bpy.ops.object.duplicate(linked=False):
        raise ValueError("Select the model's objects to create a variant.")
    copies = [obj for obj in bpy.context.selected_objects if obj not in originals]
    if not copies:
        raise ValueError("No objects were duplicated.")
    for obj in originals:
        obj.hide_set(True)
    return copies


def texture_node(material, name):
    nodes = material.node_tree.nodes
    if name:
        node = nodes.get(name)
        if node is None or node.type != "TEX_IMAGE":
            raise ValueError("Choose an Image Texture node in the active material.")
        return node
    textures = [node for node in nodes if node.type == "TEX_IMAGE"]
    if len(textures) > 1:
        raise ValueError("This material has several textures. Choose the image node to replace.")
    if textures:
        return textures[0]
    shader = next((node for node in nodes if node.type == "BSDF_PRINCIPLED"), None)
    if shader is None:
        raise ValueError("Choose a material with an Image Texture or Principled BSDF.")
    node = nodes.new("ShaderNodeTexImage")
    material.node_tree.links.new(node.outputs["Color"], shader.inputs["Base Color"])
    return node


def switch_texture(obj, filepath, node_name=""):
    if obj.type != "MESH":
        raise ValueError("Select a mesh.")
    image = bpy.data.images.load(str(Path(filepath).resolve()), check_existing=True)
    original = obj.active_material
    material = original.copy() if original else bpy.data.materials.new("Ore texture")
    try:
        material.use_nodes = True
        node = texture_node(material, node_name)
        node.image = image
        node.interpolation = "Closest"
        material.node_tree.nodes.active = node
    except Exception:
        bpy.data.materials.remove(material)
        raise
    if obj.material_slots:
        slot = obj.material_slots[obj.active_material_index]
        slot.link = "OBJECT"
        slot.material = material
    else:
        obj.data.materials.append(material)
    return material


def export_model(filepath):
    destination = Path(filepath).resolve().with_suffix(".glb")
    selection = bpy.context.selected_objects
    if not any(obj.type == "MESH" for obj in selection):
        raise ValueError("Select at least one mesh to export.")
    if any(obj.get("ore_model_source") and Path(obj["ore_model_source"]).resolve() == destination
           for obj in selection):
        raise ValueError("Choose a different filename for the variant.")
    temporary = destination.with_name(f".ore-{uuid.uuid4().hex}.glb")
    try:
        result = bpy.ops.export_scene.gltf(filepath=str(temporary), export_format="GLB", use_selection=True)
        if "FINISHED" not in result or not temporary.is_file():
            raise ValueError("GLB export did not finish.")
        os.replace(temporary, destination)
    finally:
        temporary.unlink(missing_ok=True)


class ObjectMode:
    @classmethod
    def poll(cls, context):
        return context.mode == "OBJECT"


class EditMesh:
    @classmethod
    def poll(cls, context):
        return context.mode == "EDIT_MESH" and context.edit_object is not None


class ORE_OT_import_model(ObjectMode, bpy.types.Operator, ImportHelper):
    bl_idname = "ore_model.import_model"
    bl_label = "Import GLB / glTF"
    bl_options = {"REGISTER", "UNDO"}
    filename_ext = ".glb"
    filter_glob: StringProperty(default="*.glb;*.gltf", options={"HIDDEN"})

    def execute(self, context):
        try:
            count = len(load_model(self.filepath))
        except (OSError, RuntimeError, ValueError) as error:
            self.report({"ERROR"}, str(error))
            return {"CANCELLED"}
        self.report({"INFO"}, f"Imported {count} objects. Use Frame Selected to focus.")
        return {"FINISHED"}


class ORE_OT_fork(ObjectMode, bpy.types.Operator):
    bl_idname = "ore_model.fork"
    bl_label = "Duplicate as Variant"
    bl_description = "Duplicate the selected objects and hide the source objects in this view"
    bl_options = {"REGISTER", "UNDO"}

    def execute(self, context):
        try:
            fork_selection()
        except (RuntimeError, ValueError) as error:
            self.report({"ERROR"}, str(error))
            return {"CANCELLED"}
        return {"FINISHED"}


class ORE_OT_move_selected(EditMesh, bpy.types.Operator):
    bl_idname = "ore_model.move_selected"
    bl_label = "Move Selected Vertices"
    bl_options = {"REGISTER", "UNDO"}
    delta: FloatVectorProperty(name="Local offset", subtype="TRANSLATION", size=3)

    def execute(self, context):
        from mathutils import Vector
        delta = Vector(self.delta)
        changed = False
        for obj in context.objects_in_mode_unique_data:
            mesh = obj.data
            bm = bmesh.from_edit_mesh(mesh)
            bm.verts.index_update()
            bm.verts.ensure_lookup_table()
            positions = {v.index: v.co + delta for v in bm.verts if v.select and not v.hide}
            if positions:
                set_positions(bm.verts, positions)
                bm.normal_update()
                bmesh.update_edit_mesh(mesh, loop_triangles=True, destructive=False)
                changed = True
        if not changed:
            self.report({"WARNING"}, "Select vertices in the mesh first.")
            return {"CANCELLED"}
        return {"FINISHED"}

    def invoke(self, context, event):
        return context.window_manager.invoke_props_dialog(self)


class ORE_OT_subdivide(EditMesh, bpy.types.Operator):
    bl_idname = "ore_model.subdivide"
    bl_label = "Subdivide Selected Edges"
    bl_options = {"REGISTER", "UNDO"}
    cuts: IntProperty(name="Cuts per edge", default=1, min=1, max=20)

    def execute(self, context):
        return bpy.ops.mesh.subdivide(number_cuts=self.cuts)

    def invoke(self, context, event):
        return context.window_manager.invoke_props_dialog(self)


class ORE_OT_uv_workspace(bpy.types.Operator):
    bl_idname = "ore_model.uv_workspace"
    bl_label = "Open UV Workspace"

    @classmethod
    def poll(cls, context):
        return context.window is not None and context.active_object is not None and context.active_object.type == "MESH"

    def execute(self, context):
        workspace = bpy.data.workspaces.get("UV Editing")
        if workspace is None:
            self.report({"ERROR"}, "Add Blender's UV Editing workspace using the workspace + menu.")
            return {"CANCELLED"}
        context.window.workspace = workspace
        return {"FINISHED"}


class ORE_OT_uv_transform(EditMesh, bpy.types.Operator):
    bl_idname = "ore_model.uv_transform"
    bl_label = "Transform Selected Face UVs"
    bl_options = {"REGISTER", "UNDO"}
    scale: FloatVectorProperty(name="UV scale", size=2, default=(1, 1))
    offset: FloatVectorProperty(name="UV offset", size=2, default=(0, 0))

    def execute(self, context):
        changed = False
        for obj in context.objects_in_mode_unique_data:
            mesh = obj.data
            bm = bmesh.from_edit_mesh(mesh)
            layer = bm.loops.layers.uv.active
            if layer is None:
                continue
            for face in bm.faces:
                if not face.select or face.hide:
                    continue
                for loop in face.loops:
                    uv = loop[layer].uv
                    uv[:] = (uv.x * self.scale[0] + self.offset[0], uv.y * self.scale[1] + self.offset[1])
                changed = True
            bmesh.update_edit_mesh(mesh, loop_triangles=False, destructive=False)
        if not changed:
            self.report({"WARNING"}, "Select faces on a mesh with an active UV map.")
            return {"CANCELLED"}
        return {"FINISHED"}

    def invoke(self, context, event):
        return context.window_manager.invoke_props_dialog(self)


class ORE_OT_texture(ObjectMode, bpy.types.Operator, ImportHelper):
    bl_idname = "ore_model.texture"
    bl_label = "Replace Texture"
    bl_options = {"REGISTER", "UNDO"}
    filter_glob: StringProperty(default="*.png;*.jpg;*.jpeg;*.webp;*.tga", options={"HIDDEN"})

    @classmethod
    def poll(cls, context):
        return super().poll(context) and context.active_object is not None and context.active_object.type == "MESH"

    def execute(self, context):
        try:
            obj = context.active_object
            material = obj.active_material
            nodes = material.node_tree.nodes if material and material.node_tree else ()
            name = context.scene.ore_texture_node if sum(node.type == "TEX_IMAGE" for node in nodes) > 1 else ""
            switch_texture(obj, self.filepath, name)
        except (OSError, RuntimeError, ValueError) as error:
            self.report({"ERROR"}, str(error))
            return {"CANCELLED"}
        for area in context.screen.areas:
            if area.type == "VIEW_3D" and area.spaces.active.shading.type == "SOLID":
                area.spaces.active.shading.color_type = "TEXTURE"
        return {"FINISHED"}


class ORE_OT_export(ObjectMode, bpy.types.Operator, ExportHelper):
    bl_idname = "ore_model.export_variant"
    bl_label = "Export Selected Variant"
    filename_ext = ".glb"
    filter_glob: StringProperty(default="*.glb", options={"HIDDEN"})

    def execute(self, context):
        try:
            export_model(self.filepath)
        except (OSError, RuntimeError, ValueError) as error:
            self.report({"ERROR"}, str(error))
            return {"CANCELLED"}
        return {"FINISHED"}


class ORE_OT_local_prop(bpy.types.Operator, ImportHelper):
    bl_idname = "ore_model.local_prop"
    bl_label = "Model Prop from Reference"
    filter_glob: StringProperty(default="*.png;*.jpg;*.jpeg;*.webp", options={"HIDDEN"})
    worker: EnumProperty(name="Local model", items=[("local_modeller", "Mellum", "")], default="local_modeller")
    task: StringProperty(name="Prop brief", default="Model the pictured prop at real-world scale")

    def execute(self, context):
        root = Path(__file__).resolve().parents[2]
        ref = Path(bpy.path.abspath(self.filepath)).resolve()
        if not ref.is_relative_to(root):
            self.report({"ERROR"}, "Select a reference image inside the Ore project")
            return {"CANCELLED"}
        if context.scene.ore_prop_status.startswith("Modeling with "):
            self.report({"WARNING"}, "A modeling job is already running")
            return {"CANCELLED"}
        job = root / "work/local-ai/outputs/editor" / uuid.uuid4().hex
        job.mkdir(parents=True)
        result = job / "result.json"
        try:
            with (job / "worker.log").open("wb") as log:
                proc = subprocess.Popen([str(root / "work/local-ai/venv/Scripts/python.exe"),
                    str(root / "tools/local_ai/reviewed_prop.py"), str(ref), self.task,
                    "--worker", self.worker, "--result-file", str(result)], cwd=root,
                    stdout=log, stderr=subprocess.STDOUT, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        except OSError as error:
            self.report({"ERROR"}, str(error))
            return {"CANCELLED"}
        scene = context.scene
        scene.ore_prop_status = "Modeling with " + self.worker
        scene.ore_prop_path = ""

        def update():
            if proc.poll() is None:
                return 2.0
            if result.exists():
                record = json.loads(result.read_text("utf-8"))
                scene.ore_prop_status = f"Geometry {record['geometry_score']:g}/10 · Texture {record['score']:g}/10"
                scene.ore_prop_path = record["model"]
            else:
                scene.ore_prop_status = "Modeling failed. See worker.log"
                scene.ore_prop_path = str(job / "worker.log")
            for window in bpy.context.window_manager.windows:
                for area in window.screen.areas:
                    area.tag_redraw()
            return None
        bpy.app.timers.register(update, first_interval=2.0)
        return {"FINISHED"}


class ORE_PT_model_editor(bpy.types.Panel):
    bl_idname = "ORE_PT_model_editor"
    bl_label = "Model Editor"
    bl_space_type = "VIEW_3D"
    bl_region_type = "UI"
    bl_category = "Ore Model"

    def draw(self, context):
        layout = self.layout
        editing = context.mode == "EDIT_MESH"
        obj = context.active_object
        has_mesh = obj is not None and obj.type == "MESH"
        if editing:
            layout.operator("ore_model.move_selected")
            layout.operator("ore_model.subdivide")
            layout.operator("ore_model.uv_workspace")
            layout.operator("ore_model.uv_transform")
            exit_edit = layout.operator("object.mode_set", text="Done Editing")
            exit_edit.mode = "OBJECT"
        else:
            layout.operator("ore_model.local_prop")
            if context.scene.ore_prop_status:
                layout.label(text=context.scene.ore_prop_status)
            if context.scene.ore_prop_path:
                layout.prop(context.scene, "ore_prop_path", text="Output")
            layout.operator("ore_model.import_model")
            layout.operator("ore_model.fork")
            if has_mesh:
                layout.operator("view3d.view_selected", text="Frame Selected")
                layout.separator()
                edit = layout.operator("object.mode_set", text="Edit Vertices")
                edit.mode = "EDIT"
                layout.operator("ore_model.uv_workspace")
                material = obj.active_material
                if material and material.node_tree:
                    nodes = material.node_tree.nodes
                    if sum(node.type == "TEX_IMAGE" for node in nodes) > 1:
                        layout.prop_search(context.scene, "ore_texture_node", material.node_tree, "nodes")
                layout.operator("ore_model.texture")
            layout.separator()
            layout.operator("ore_model.export_variant")


CLASSES = (ORE_OT_local_prop, ORE_OT_import_model, ORE_OT_fork, ORE_OT_move_selected, ORE_OT_subdivide,
           ORE_OT_uv_workspace, ORE_OT_uv_transform, ORE_OT_texture, ORE_OT_export, ORE_PT_model_editor)


def register():
    for cls in CLASSES:
        bpy.utils.register_class(cls)
    bpy.types.Scene.ore_prop_path = StringProperty(options={"SKIP_SAVE"})
    bpy.types.Scene.ore_prop_status = StringProperty(options={"SKIP_SAVE"})
    bpy.types.Scene.ore_texture_node = StringProperty(name="Image node")


def launch():
    files = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    if files and files[0] == "--empty":
        bpy.ops.wm.read_factory_settings(use_empty=True)
        files.pop(0)
    register()
    if files:
        load_model(files[0])
    for window in bpy.context.window_manager.windows:
        for area in window.screen.areas:
            if area.type == "VIEW_3D":
                area.spaces.active.show_region_ui = True


if __name__ == "__main__":
    launch()
