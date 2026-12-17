"""Serialize the registered five-joint binding on a neutral indexed character."""
import json
import struct

import numpy as np
from scipy.spatial.transform import Rotation


NAMES = ("root", "carriage_left", "carriage_right", "barrel_left", "barrel_right")
PARENTS = dict(zip(NAMES, (None, "root", "root", "carriage_left", "carriage_right")))


def validated_binding(binding, vertex_count):
    names = binding["node_order"]
    if not isinstance(names, list) or tuple(names) != NAMES or binding["parents"] != PARENTS:
        raise ValueError("Invalid registered skin hierarchy")
    groups = []
    for field in ("local_rest_ore", "inverse_global_bind_ore"):
        values = binding[field]
        if not isinstance(values, dict) or set(values) != set(names):
            raise ValueError("Invalid registered skin matrix names")
        matrices = np.asarray([values[n] for n in names])
        if (matrices.dtype.kind not in "fiu" or matrices.shape != (len(names), 4, 4)
                or not np.isfinite(matrices).all()
                or not np.allclose(matrices[:, 3], [0, 0, 0, 1], rtol=0, atol=1e-8)):
            raise ValueError("Invalid registered skin matrices")
        groups.append(matrices)
    local, inverse = groups
    rotations = local[:, :3, :3]
    if (not np.allclose(rotations @ rotations.transpose(0, 2, 1), np.eye(3), atol=1e-7, rtol=0)
            or not np.allclose(np.linalg.det(rotations), 1, atol=1e-7, rtol=0)):
        raise ValueError("Registered joint matrices must be rigid and right-handed")
    rest = {}
    for i, name in enumerate(names):
        rest[name] = rest.get(PARENTS[name], np.eye(4)) @ local[i]
        if not np.allclose(rest[name] @ inverse[i], np.eye(4), rtol=0, atol=1e-6):
            raise ValueError("Registered skin inverse bind disagrees with global rest")
    weights = np.asarray(binding["vertex_weights"])
    if (weights.shape != (vertex_count, len(names)) or weights.dtype.kind not in "fiu"
            or not np.isfinite(weights).all() or np.any(weights < 0)
            or not np.allclose(weights.sum(axis=1), 1, rtol=0, atol=1e-7)
            or np.any(np.count_nonzero(weights, axis=1) > 4)):
        raise ValueError("Invalid registered per-vertex skin weights")
    return local, inverse, weights


def glb_chunks(raw):
    size, kind = struct.unpack_from("<I4s", raw, 12)
    length, binary = struct.unpack_from("<I4s", raw, 20 + size)
    if kind != b"JSON" or binary != b"BIN\0" or len(raw) != 28 + size + length:
        raise ValueError("Invalid registered GLB chunks")
    return json.loads(raw[20:20 + size]), raw[28 + size:]


def pack_skin(raw, binding, part_weights):
    local, inverse, _ = binding
    tree, payload = glb_chunks(raw)
    data = bytearray(payload)

    def accessor(values, component, kind):
        view = len(tree["bufferViews"])
        encoded = values.tobytes()
        tree["bufferViews"].append(dict(buffer=0, byteOffset=len(data), byteLength=len(encoded)))
        data.extend(encoded)
        index = len(tree["accessors"])
        tree["accessors"].append(dict(bufferView=view, componentType=component, type=kind, count=len(values)))
        return index

    nodes = tree["nodes"]
    indices = {name: len(nodes) + i for i, name in enumerate(NAMES)}
    if any(node.get("name") in indices for node in nodes):
        raise ValueError("Registered mesh node conflicts with the joint namespace")
    rotations = Rotation.from_matrix(local[:, :3, :3]).as_quat()
    translations = local[:, :3, 3]
    # Ore's importer reads TRS fields and omits node matrices.
    serialized = np.tile(np.eye(4), (len(NAMES), 1, 1))
    serialized[:, :3, :3] = Rotation.from_quat(rotations.astype("<f4")).as_matrix()
    serialized[:, :3, 3] = translations.astype("<f4")
    globals_at_rest = {}
    for name, matrix, bind in zip(NAMES, serialized, inverse.astype("<f4"), strict=True):
        globals_at_rest[name] = globals_at_rest.get(PARENTS[name], np.eye(4)) @ matrix
        if not np.allclose(globals_at_rest[name] @ bind, np.eye(4), atol=1e-6, rtol=0):
            raise ValueError("Serialized joint TRS and inverse bind disagree at rest")
    for name, translation, rotation in zip(NAMES, translations, rotations, strict=True):
        node = dict(name=name, translation=translation.tolist(), rotation=rotation.tolist())
        children = [indices[n] for n in NAMES if PARENTS[n] == name]
        if children:
            node["children"] = children
        nodes.append(node)
    tree["scenes"][tree.get("scene", 0)]["nodes"].append(indices["root"])
    skin = accessor(inverse.transpose(0, 2, 1).astype("<f4"), 5126, "MAT4")
    if not np.allclose(inverse, inverse.astype("<f4"), rtol=0, atol=1e-6):
        raise ValueError("Registered inverse bind loses precision on export")
    tree["skins"] = [dict(joints=list(indices.values()), skeleton=indices["root"], inverseBindMatrices=skin)]
    done = set()
    for node in nodes:
        if "mesh" not in node:
            continue
        weights = part_weights[node["name"]]
        done.add(node["name"])
        order = np.argsort(-weights, axis=1, kind="stable")[:, :4]
        slots = np.take_along_axis(weights, order, axis=1).astype("<f4")
        if np.any((np.take_along_axis(weights, order, axis=1) > 0) & (slots == 0)):
            raise ValueError("Registered skin influence disappears on export")
        if not np.allclose(slots.sum(axis=1), 1, rtol=0, atol=2e-7):
            raise ValueError("Exported weights are not normalized")
        node["skin"] = 0
        primitives = tree["meshes"][node["mesh"]]["primitives"]
        attributes, = [p["attributes"] for p in primitives]
        if len(weights) != tree["accessors"][attributes["POSITION"]]["count"]:
            raise ValueError("Registered skin does not match exported vertices")
        attributes["JOINTS_0"] = accessor(order.astype("<u2"), 5123, "VEC4")
        attributes["WEIGHTS_0"] = accessor(slots, 5126, "VEC4")
    if done != part_weights.keys():
        raise ValueError("Registered export lost skinned parts")
    tree["buffers"][0]["byteLength"] = len(data)
    header = json.dumps(tree, separators=(",", ":"), ensure_ascii=True, allow_nan=False).encode()
    header += b" " * (-len(header) % 4)
    return b"".join((struct.pack("<4sII", b"glTF", 2, 28 + len(header) + len(data)),
                     struct.pack("<I4s", len(header), b"JSON"), header,
                     struct.pack("<I4s", len(data), b"BIN\0"), data))
