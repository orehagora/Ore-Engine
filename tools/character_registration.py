"""Read-only checks for orthographic character planning witnesses."""
import math


VIEWS = ("front", "side", "top")
REGISTER_KEYS = ("front", "side_from_actor_left", "top")
STATION_TOLERANCE_M = .002
BARYCENTRIC_ROUNDOFF = 1e-12


def compare(actual, expected, label, tolerance=1e-7):
    """Compare labelled arrays in order, rejecting coerced or nonfinite values."""
    if isinstance(expected, dict) and isinstance(actual, dict) and actual.keys() == expected.keys():
        for key, value in expected.items():
            compare(actual[key], value, f"{label}.{key}", tolerance)
        return
    if isinstance(expected, (list, tuple)) and isinstance(actual, list) and len(actual) == len(expected):
        for i, value in enumerate(expected):
            compare(actual[i], value, f"{label}[{i}]", tolerance)
        return
    if type(expected) in (int, float):
        if (type(actual) in (int, float) and math.isfinite(actual)
                and math.isclose(actual, expected, rel_tol=0, abs_tol=tolerance)):
            return
    elif isinstance(expected, str) and actual == expected:
        return
    raise ValueError(f"Invalid registered {label}")


def station_data(register, numerical):
    neutral = numerical["neutral"]
    scale = neutral["front_source_px_per_m"]
    u0, v0 = neutral["root_front_px"]
    loops = {
        part: [[((u0-u)/scale, (v0-v)/scale, n) for u, v in item["pixel_trace"]]
               for n in item["depth_n_m"]]
        for part, item in register["neutral_stations"].items()
    }
    axis = numerical["rig"]["neutral_axis_tyn"]
    landmarks = register["landmarks"]
    bores = {}
    for side in ("+T", "-T"):
        lip = landmarks[f"{side}_lip"]["tyn_m"]
        rear = landmarks[f"{side}_rear_bore"]["tyn_m"]
        bores[side] = {}
        for label, center, radius in (
            ("Outer rim R68", lip, .068),
            ("Rear bore station, 155 mm", rear, .068),
            ("Open R43 bore", lip, .043),
        ):
            t, y, n = center
            angles = [i*math.pi/16 for i in range(32)]
            bores[side][label] = [
                (t+radius*math.cos(a), y+axis[2]*radius*math.sin(a), n-axis[1]*radius*math.sin(a))
                for a in angles
            ]
    bounds = {
        "Bounded pack volume": [neutral["static_armour_bounds_tyn_m"]["rear_pack"]],
        "Separate sole footprint": neutral["sole_contact_bounds_tyn_m"],
    }
    return loops, bores, bounds


def validate_vectors(records, register, numerical):
    loops, bores, bounds = station_data(register, numerical)
    frame = register["cameras"]["front"]["frame_px"]
    scale = register["cameras"]["front"]["px_per_m"]
    if (len(frame) != 2 or any(type(v) is not int or v < 128 for v in frame)
            or type(scale) not in (int, float) or not math.isfinite(scale) or scale <= 0):
        raise ValueError("Invalid registered panel dimensions or scale")
    w, h = frame
    # These bases preserve screen-right after the T-to-X reflection.
    orientations = ((2, 1), (0, -1), (1, 1))
    for index, (view, key, record, (axis, sign)) in enumerate(
            zip(VIEWS, REGISTER_KEYS, records, orientations)):
        camera = register["cameras"][key]
        compare(record["camera"], camera, f"{view} camera")
        compare(camera["frame_px"], frame, f"{view} frame", 0)
        compare(camera["px_per_m"], scale, f"{view} scale", 0)
        compare(camera["projection"], "orthographic", f"{view} projection")
        compare(camera["roll_degrees"], 0, f"{view} roll")
        compare(camera["up"], [0, 0, -1] if view == "top" else [0, 1, 0], f"{view} up")
        eye, target = camera["eye"], camera["target"]
        if (len(eye) != 3 or len(target) != 3
                or any(type(v) not in (int, float) or not math.isfinite(v) for v in (*eye, *target))):
            raise ValueError(f"Invalid registered {view} eye or target")
        offset = [a-b for a, b in zip(eye, target)]
        direction = [0, 0, 0]
        direction[axis] = sign
        distance = math.hypot(*offset)
        if distance <= 0:
            raise ValueError(f"Invalid registered {view} camera distance")
        compare([v/distance for v in offset], direction, f"{view} orientation")

        def project(point):
            t, y, n = (a-b for a, b in zip(point, target))
            right, down = ((-t, -y), (-n, -y), (-t, n))[index]
            u, v = w/2+scale*right, h/2+scale*down
            if not (0 <= u < w and 0 <= v < h):
                raise ValueError(f"Registered {view} projection leaves its panel")
            return u, v

        compare(record["units"], "registered pixels, upper left", f"{view} units")
        compare(record["depth_station_loops_max_n_then_min_n"],
                {part: [[project(p) for p in loop] for loop in reversed(pair)]
                 for part, pair in loops.items()}, f"{view} station loops")
        compare(record["bore_profiles"],
                {side: {label: [project(p) for p in ring] for label, ring in profiles.items()}
                 for side, profiles in bores.items()}, f"{view} bore profiles")
        compare(record["separate_bounds_corners_max_n_then_min_n"],
                {label: [[project((t, y, n)) for n in (n1, n0)
                          for t, y in ((t0,y0),(t1,y0),(t1,y1),(t0,y1))]
                         for (t0,t1),(y0,y1),(n0,n1) in boxes]
                 for label, boxes in bounds.items()}, f"{view} bounds")
        for label, item in register["landmarks"].items():
            compare(item[f"{view}_uv"], project(item["tyn_m"]), f"{view} landmark {label}")
    return w, h

def project(point, camera, view):
    t, y, n = (a-b for a, b in zip(point, camera["target"]))
    right, down = {"front": (-t, -y), "side": (-n, -y), "top": (-t, n)}[view]
    w, h = camera["frame_px"]
    scale = camera["px_per_m"]
    return [w/2 + scale*right, h/2 + scale*down]


def corrected_stations(loops, records, cameras, overlay, projections):
    """Reconcile the preserved +T deck-datum records by physical N."""
    foot = loops["image_left_foot"]
    if len(overlay["changed"]) != 4:
        raise ValueError("Sole overlay requires four distinct measured controls")
    corrected = [list(ring) for ring in foot]
    seen = set()
    for change in overlay["changed"]:
        before, after = change["before_tyn_m"], change["after_tyn_m"]
        index = change["index"]
        station, = [s for s, ring in enumerate(foot) if abs(ring[0][2]-before[2]) < 1e-8]
        if change["station"] != station or index not in (6, 7) or (station, index) in seen:
            raise ValueError("Incorrect physical N station in sole overlay")
        seen.add((station, index))
        compare(before, foot[station][index], "measured sole control")
        compare(after, [before[0], 0, before[2]], "corrected sole control")
        corrected[station][index] = after
        for view, camera, record, projected in zip(VIEWS, cameras, records, projections, strict=True):
            compare(projected["view"], view if view != "side" else "side_from_actor_left", "overlay view")
            compare(projected["frame_px"], camera["frame_px"], "overlay frame")
            compare(projected["px_per_m"], camera["px_per_m"], "overlay scale")
            if len(projected["changes"]) != 4:
                raise ValueError("Invalid projected sole correction count")
            saved, = [p for p in projected["changes"] if (p["station"], p["index"]) == (station,index)]
            original = record["depth_station_loops_max_n_then_min_n"]["image_left_foot"]
            measured_station, = [i for i,n in enumerate(sorted((ring[0][2] for ring in foot), reverse=True))
                                 if abs(n-before[2]) < 1e-8]
            compare(saved["before_px"], original[measured_station][index], "measured sole pixels")
            compare(saved["after_px"], project(after, camera, view), "corrected sole pixels")
    compare(overlay["proposed_station_loops_tyn_m"], corrected, "corrected sole loops")
    return dict(loops, image_left_foot=corrected)


def indexed(items, index, label):
    if type(index) is not int or not 0 <= index < len(items):
        raise ValueError("Invalid registered "+label+" index")
    return items[index]


def normalized_weights(weights):
    """Clamp floating-point boundary noise before reconstructing the point."""
    epsilon = BARYCENTRIC_ROUNDOFF
    if (len(weights) != 3 or any(type(w) not in (int, float)
                                  or not -epsilon <= w <= 1 + epsilon for w in weights)
            or abs(sum(weights) - 1) > 1e-8):
        raise ValueError("Invalid registered component support weights")
    clamped = [min(1., max(0., w)) for w in weights]
    total = sum(clamped)
    return [w / total for w in clamped]


def support_point(ref, component, vertices, faces, owners):
    face = ref["face"]
    triangle = indexed(faces, face, "support face")
    if owners[face] != component:
        raise ValueError("Invalid registered component support ownership")
    weights = normalized_weights(ref["weights"])
    return [math.fsum(indexed(vertices, j, "vertex")[axis] * w
                      for j, w in zip(triangle, weights, strict=True)) for axis in range(3)]


def station_controls(stations, loops, vertices, faces, owners, *, sentinel=False):
    if not isinstance(stations, dict) or set(stations) != set(loops):
        raise ValueError("Assembly must account for all registered stations")
    sentinel_owners = {"visor": "helmet", "housing-plus": "plus/housing-0",
                       "housing-minus": "minus/housing-0"}
    for section, pair in loops.items():
        entry = stations[section]
        component = entry["component"]
        if sentinel and component != sentinel_owners.get(section, section):
            raise ValueError("Wrong registered station owner for " + section)
        for ring_index, (ring, submitted) in enumerate(zip(pair, entry["stations"], strict=True)):
            compare(submitted["n_m"], ring[0][2], "assembly physical N station")
            for index, (pos, ref) in enumerate(zip(ring, submitted["supports"], strict=True)):
                target = list(pos)
                foot_return = index in {"image_left_foot": (6, 7),
                                        "image_right_foot": (5, 6)}.get(section, ())
                if foot_return:
                    target[1] = ref["return_y_m"]
                    if not .029 <= target[1] <= .033:
                        raise ValueError("Invalid tread transition height")
                point = support_point(ref, component, vertices, faces, owners)
                yield section, ring_index, index, ref["face"], target, point, foot_return


def validate_material_donor(surface, patch, owner, hidden_surfaces, continuations):
    donor = patch["id"]
    destination = patch["destination_surface"]
    hidden = hidden_surfaces.get(surface)
    if surface == destination or (hidden and hidden[0] == donor):
        return
    if continuations.get(surface) != dict(component=owner, patch=donor, destination=destination):
        raise ValueError("Unregistered Sentinel material donor")


def supplementary_patches(base, combined):
    """Accept an append-only map. The signed prefix keeps its original path origin."""
    if (not isinstance(combined, dict) or set(combined) != set(base)
            or any(combined[k] != base[k] for k in base if k != "patches")
            or not isinstance(combined["patches"], list)
            or combined["patches"][:len(base["patches"])] != base["patches"]):
        raise ValueError("Supplementary map must retain the complete signed map prefix")
    additions = combined["patches"][len(base["patches"]):]
    ids = {p["id"] for p in base["patches"]}
    signed_exclusions = {p["id"] for p in base["patches"]
                         if p["kind"] in ("aperture", "aperture witness only")}
    width, height = base["source_dimensions_px"]
    for patch in additions:
        if (not isinstance(patch, dict) or any(not isinstance(patch.get(k), str) or not patch[k].strip()
                for k in ("id", "source", "receipt", "indexed_owner", "destination_surface", "source_view"))
                or patch["id"] in ids or patch.get("kind") not in ("surface", "emission")
                or "distinct_eligible_skin_patch" in patch):
            raise ValueError("Invalid supplementary patch identity, owner or destination")
        polygon = patch.get("source_polygon_px")
        cuts = patch.get("subtract_source_polygons")
        if (not isinstance(polygon, list) or len(polygon) < 3
                or any(not isinstance(p, list) or len(p) != 2 or
                       any(type(v) is not int or not 0 <= v < limit
                           for v, limit in zip(p, (width, height))) for p in polygon)
                or len({tuple(p) for p in polygon}) != len(polygon)
                or not isinstance(cuts, list) or any(not isinstance(c, str) or c not in signed_exclusions
                                                     for c in cuts)
                or len(set(cuts)) != len(cuts)
                or type(patch.get("padding_px")) is not int or patch["padding_px"] < 4):
            raise ValueError("Invalid supplementary source polygon, exclusions or padding")
        ids.add(patch["id"])
    if not additions:
        raise ValueError("Supplementary map has no successor patches")
    return additions


def validate_supplementary_faces(geometry, patches, records):
    """Check reviewed per-face registrations against the final indexed geometry."""
    if not isinstance(records, list):
        raise ValueError("Supplementary face registration must be a list")
    by_patch = {p["id"]: p for p in patches}
    owners = {i: name for name, faces in geometry["components"].items() for i in faces}
    assigned = {i for i, paint in enumerate(geometry["paint"]) if paint["patch"] in by_patch}
    used = set()
    seen = set()
    for record in records:
        if not isinstance(record, dict):
            raise ValueError("Invalid supplementary face record")
        i = record.get("face")
        if type(i) is not int or i not in assigned or i in seen:
            raise ValueError("Unexpected or duplicate supplementary face")
        paint = geometry["paint"][i]
        patch = by_patch[paint["patch"]]
        face = geometry["faces"][i]
        ancestry = record.get("ancestry")
        parent = ancestry.get("parent_id") if isinstance(ancestry, dict) else None
        if (record.get("component") != owners.get(i) or owners.get(i) != patch["indexed_owner"]
                or record.get("surface") != geometry["surfaces"][i]
                or record.get("destination") != patch["destination_surface"]
                or set(paint) != {"patch", "pixels"} or record.get("paint") != paint
                or record.get("destination_vertex_ids") != face
                or not ((type(parent) is int and parent >= 0)
                        or (isinstance(parent, str) and parent.strip()))
                or not isinstance(geometry.get("face_ancestry"), list)
                or len(geometry["face_ancestry"]) != len(geometry["faces"])
                or ancestry != geometry["face_ancestry"][i]):
            raise ValueError("Inapplicable supplementary owner, destination, paint or face ancestry")
        points = [indexed(geometry["vertices"], j, "vertex") for j in face]
        compare(record.get("destination_anchors_tyn_m"), [[-x, y, z] for x, y, z in points],
                "fitted supplementary destination anchors", 1e-7)
        seen.add(i)
        used.add(patch["id"])
    if seen != assigned or used != by_patch.keys():
        raise ValueError("Supplementary registration must cover exactly the assigned faces and patches")


def validate_assembly(spec, geometry, surface_map, panels, register, numerical, records, revision, bound,
                      *, continuations=None, supplementary=()):
    """Check the reviewed assembly independently of the immutable projection witnesses."""
    from PIL import Image, ImageChops, ImageDraw, ImageFilter

    inputs, mapping = revision["inputs"], revision["mapping"]
    for name in ("geometry", "sheet", "surface_map"):
        compare(spec[name], inputs[mapping[name]], "assembly "+name)
    cameras = [register["cameras"][key] for key in REGISTER_KEYS]
    if spec["panel_order"] != list(VIEWS) or spec["cameras"] != cameras:
        raise ValueError("Assembly comparison requires registered panel order and cameras")
    if spec["interfaces"] != geometry["interfaces"] or spec["channels"] != geometry.get("channels",{}):
        raise ValueError("Assembly interfaces and clearance volumes differ from reviewed evidence")
    vertices = []
    for point in geometry["vertices"]:
        if (not isinstance(point,list) or len(point)!=3
                or any(type(v) not in (int,float) or not math.isfinite(v) for v in point)):
            raise ValueError("Invalid registered assembly vertex")
        vertices.append((-point[0],point[1],point[2]))
    faces = geometry["faces"]
    allocation = geometry["components"]
    if (not isinstance(allocation,dict) or not all(isinstance(k,str) and k and v for k,v in allocation.items())
            or sorted(i for members in allocation.values() for i in members) != list(range(len(faces)))):
        raise ValueError("Assembly requires exact, exclusive component ownership")
    owners = {i: part for part,members in allocation.items() for i in members}
    patches = {p["id"]:p for p in surface_map["patches"]}
    surfaces = geometry["surfaces"]
    if len(surfaces) != len(faces):
        raise ValueError("Assembly requires a destination for every face")
    sentinel = (revision["title"],revision["name"]) == ("doomer shooter","sentinel")
    loops, bores, _ = station_data(register,numerical)
    if sentinel:
        correction = spec["sole_overlay"]
        overlay = bound(correction["tyn"])
        compare(overlay["contact_bounds_tyn_m"], numerical["neutral"]["sole_contact_bounds_tyn_m"][0],
                "sole overlay contact bounds")
        loops = corrected_stations(loops, records, cameras, overlay, [bound(p) for p in correction["projections"]])
    permitted = spec["surfaces"]
    continuations = continuations or {}
    registered_surfaces = [patches[paint["patch"]]["destination_surface"] if paint["patch"] in supplementary
                           else surface for paint, surface in zip(geometry["paint"], surfaces, strict=True)]
    if set(permitted) != set(registered_surfaces):
        raise ValueError("Assembly surface authority must cover exactly the submitted surfaces")
    for i, surface in enumerate(surfaces):
        patch = patches[geometry["paint"][i]["patch"]]
        rule = permitted[registered_surfaces[i]]
        if rule["component"] != owners[i] or rule["patch"] != patch["id"] or patch["kind"] == "aperture":
            raise ValueError("Incorrect registered surface or component ownership")
        if sentinel and patch["id"] not in supplementary:
            validate_material_donor(surface, patch, owners[i], surface_map["hidden_surfaces"], continuations)
        for j in faces[i]:
            point = indexed(vertices,j,"vertex")
            if any(not lo-1e-7 <= value <= hi+1e-7 for value,(lo,hi) in zip(point,rule["bounds_tyn"],strict=True)):
                raise ValueError("Surface leaves its reviewed physical bounds")

    def supported(ref, expected, component, tolerance=1e-5):
        point = support_point(ref, component, vertices, faces, owners)
        compare(point, expected, "physical assembly support", tolerance)
        return surfaces[ref["face"]]

    failures = []
    for section, ring, index, _, target, point, _ in station_controls(
            spec.get("stations"), loops, vertices, faces, owners, sentinel=sentinel):
        if any(abs(a-b) > STATION_TOLERANCE_M for a, b in zip(point, target, strict=True)):
            failures.append(f"{section}[{ring}][{index}]")
    if failures:
        raise ValueError(f"Physical assembly support outside 2 mm at {len(failures)} controls: "
                         + ", ".join(failures))

    compare(spec["root_tyn"], register["landmarks"]["root"]["tyn_m"], "assembly root")
    expected_bounds = spec["bounds_tyn"]
    if sentinel:
        dimensions = [1.7048218029350104, 1.9, 1.1810131556174965]
        compare(expected_bounds,[[-dimensions[0]/2,dimensions[0]/2],[0,dimensions[1]],
                                 [-.59,dimensions[2]-.59]],"Sentinel absolute bounds",1e-6)
    compare([[min(col),max(col)] for col in zip(*vertices)], expected_bounds, "absolute mesh placement",1e-5)
    expected_landmarks = set(register["landmarks"])-{"root"}
    if set(spec["landmarks"]) != expected_landmarks:
        raise ValueError("Missing physical landmark supports")
    for name,entry in spec["landmarks"].items():
        point = register["landmarks"][name]["tyn_m"]
        if name.endswith(("_lip","_rear_bore")):
            # These controls locate open axes. The ring, not its empty centre, supports them.
            continue
        surface = supported(entry,point,entry["component"])
        if sentinel and name in ("crown","visible_lens"):
            compare(surface,{"crown":"helmet-roof-back","visible_lens":"lens-emission"}[name],
                    name+" surface")
    if sentinel:
        validate_sentinel_features(spec,geometry,vertices,faces,surfaces,owners,bores,numerical,supported)
    background = spec["background_rgba"]
    if (not isinstance(background,list) or len(background)!=4
            or any(type(c) is not int or not 0<=c<=255 for c in background)):
        raise ValueError("Invalid assembly comparison background")
    for view,camera,panel in zip(VIEWS,cameras,panels,strict=True):
        mask = Image.new("L",panel.size)
        draw = ImageDraw.Draw(mask)
        projected = [tuple(project(point,camera,view)) for point in vertices]
        for face in faces:
            polygon = [indexed(projected,i,"face vertex") for i in face]
            if any(not (0 <= u < panel.width and 0 <= v < panel.height) for u,v in polygon):
                raise ValueError("Assembly leaves registered comparison frame")
            draw.polygon(polygon,fill=255)
        foreground = Image.new("L",panel.size)
        foreground.putdata([255 if color != tuple(background) else 0 for color in panel.getdata()])
        if (ImageChops.subtract(foreground,mask.filter(ImageFilter.MaxFilter(5))).getbbox()
                or ImageChops.subtract(mask,foreground.filter(ImageFilter.MaxFilter(5))).getbbox()):
            raise ValueError("Registered comparison raster disagrees with "+view+" assembly projection")


def validate_sentinel_features(spec, geometry, vertices, faces, surfaces, owners, bores, numerical, supported):
    soles = numerical["neutral"]["sole_contact_bounds_tyn_m"]
    deck_faces = {i for i, face in enumerate(faces) if all(abs(vertices[j][1]) < 1e-6 for j in face)}
    used_deck = set()
    for side, bounds in zip(("plus","minus"), soles):
        label = side+"-sole-tread"
        contact = {i for i in deck_faces if surfaces[i] == label}
        if not contact:
            raise ValueError("Missing physical tread contact for "+side)
        used_deck.update(contact)
        t,y,n = bounds
        area = 0.
        for i in contact:
            a,b,c = (vertices[j] for j in faces[i])
            area += ((b[0]-a[0])*(c[2]-a[2])-(b[2]-a[2])*(c[0]-a[0]))/2
        # T/Y/N is reflected relative to the outward render-space winding.
        if abs(abs(area)-(t[1]-t[0])*(n[1]-n[0])) > 1e-7:
            raise ValueError("Incomplete or excessive tread footprint")
        for i,label_at_face in enumerate(surfaces):
            if label_at_face == label:
                for j in faces[i]:
                    x,h,z = vertices[j]
                    if not (t[0]-1e-7 <= x <= t[1]+1e-7 and n[0]-1e-7 <= z <= n[1]+1e-7
                            and -1e-7 <= h <= .029+1e-7):
                        raise ValueError("Tread leaves its signed footprint or 29 mm layer")
        if not any(abs(vertices[j][1]-.029)<1e-6 for i,label_at_face in enumerate(surfaces)
                   if label_at_face==label for j in faces[i]):
            raise ValueError("Missing tread upper boundary")
    if used_deck != deck_faces or any(abs(y)<1e-6 and j not in {k for i in used_deck for k in faces[i]}
                                      for j,(_,y,_) in enumerate(vertices)):
        raise ValueError("Unowned deck contact")
    for label, depth in (("visor-rebate",.402),("visor-glass",.430),("lens-emission",.470)):
        optical = spec["landmarks"]["visible_lens"]["component"]
        if not any(abs(vertices[j][2]-depth)<1e-6 for i,surface in enumerate(surfaces)
                   if surface==label and owners[i]==optical for j in faces[i]):
            raise ValueError("Missing registered optical seat depth")
    if set(geometry["channels"]) != set(bores):
        raise ValueError("Assembly must retain both registered bore channels")
    for side, profiles in bores.items():
        channel = spec["bores"][side]
        for label, ring in profiles.items():
            for ref, point in zip(channel["rings"][label],ring,strict=True):
                supported(ref,point,channel["component"])
        lip = profiles["Open R43 bore"]
        centre = [sum(p[d] for p in lip)/len(lip) for d in range(3)]
        axis = numerical["rig"]["neutral_axis_tyn"]
        expected = dict(start=[a-.155*b for a,b in zip(centre,axis)],end=centre,radius=.042)
        compare(geometry["channels"][side],expected,"registered through-bore clearance")
