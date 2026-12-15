"""Update the webcam presets and the walking and block-world mechanic fixtures.
The room follows library/refs/room_generic.png (the Worker reference picture).
Blender models from assets/ are used wherever they exist; a piece without a model yet falls back to boxes."""
import json, os, random

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
random.seed(5)
WOOD, DARK = "#6e4428", "#2a1a10"


def norm(p):
    return " ".join(p[:150].lower().split())


def box(p, s, c, **kw):
    return {"p": p, "s": s, "c": c, **kw}


def model(kind, name, p, yaw=0, c=None, scale=1, boxes=(), **kw):
    """The Blender model assets/<kind>/<name>/<name>.glb at p (centre of its footprint, on that height); else the boxes."""
    if not os.path.exists(os.path.join(ROOT, "assets", kind, name, name + ".glb")):
        return list(boxes)
    it = {"glb": "res://assets/%s/%s/%s.glb" % (kind, name, name), "p": p, "yaw": yaw, "scale": scale, **kw}
    if c:
        it["c"] = c
    return [it]


# ---------- room: the streamer sits at the origin facing +z, the webcam is on the desk ----------
room = [
    box([0, -.05, 0], [4.4, .1, 5.2], "#4a3a6e"), box([0, 2.65, 0], [4.4, .1, 5.2], "#6b5340"),
    box([0, 1.3, -2.45], [4.4, 2.6, .1], "#a8876a"), box([-2.25, 1.3, 0], [.1, 2.6, 5.2], "#9c7c60"),
    box([2.25, 1.3, 0], [.1, 2.6, 5.2], "#9c7c60"), box([0, 2.5, -2.38], [4.4, .08, .04], "#5a4030"),
    # posters are flat paint
    box([.75, 1.6, -2.39], [.8, 1.0, .02], "#5a3a78"), box([.6, 1.85, -2.375], [.3, .3, .02], "#e8dcc0"),
    box([.85, 1.4, -2.375], [.15, .5, .02], "#2a1a40"), box([.75, 1.17, -2.375], [.8, .14, .02], "#3a2450"),
    box([1.7, 1.6, -2.39], [.7, .95, .02], "#3a5a9a"), box([1.7, 1.5, -2.375], [.35, .5, .02], "#c8ccd8"),
    box([1.7, 1.86, -2.375], [.2, .18, .02], "#d8dce8"), box([1.7, 1.6, -2.37], [.12, .1, .02], "#c03a30"),
]
room += model("props", "window_frame", [-2.18, .9, -.6], yaw=90, boxes=[
    box([-2.18, 1.5, -.6], [.06, 1.3, 1.5], "#5a4030"), box([-2.14, 1.5, -.6], [.02, 1.15, 1.35], "#3a55c8", glow=1),
    box([-2.12, 1.5, -.6], [.03, 1.15, .05], "#5a4030"), box([-2.12, 1.5, -.6], [.03, .05, 1.35], "#5a4030")])
room += model("props", "bedside_table", [-1.75, 0, -2.05], boxes=[box([-1.75, .3, -2.05], [.6, .6, .5], WOOD)])
room += model("props", "table_lamp", [-1.75, .6, -2.05], boxes=[
    box([-1.75, .72, -2.05], [.1, .24, .1], "#8a5a30"), box([-1.75, .95, -2.05], [.34, .26, .34], "#ffb85a", glow=1)])
room += model("props", "bed", [1.55, 0, -1.25], boxes=[
    box([1.55, .25, -1.2], [1.2, .5, 2.3], WOOD), box([1.55, .6, -2.3], [1.2, .9, .1], WOOD),
    box([1.55, .55, -1.0], [1.15, .12, 1.9], "#4a5a9a"), box([1.55, .68, -2.0], [.8, .14, .4], "#d8d0c8")])
room += model("props", "gaming_chair", [0, 0, -.2], boxes=[
    box([0, 1.0, -.38], [.62, .8, .1], "#3a3a5e"), box([0, .5, -.1], [.6, .1, .55], "#3a3a5e")])
room += model("props", "desk", [0, 0, .9], boxes=[box([0, .72, .9], [2.6, .06, .9], "#8a4a28")])
room += model("props", "keyboard", [.16, .74, .56], yaw=180, boxes=[box([.16, .765, .52], [.42, .03, .14], "#2a2a30")])
room += model("props", "mouse_and_pad", [-.3, .74, .56], yaw=180, boxes=[box([-.3, .757, .5], [.22, .012, .2], "#3a3a5e")])
room += model("props", "potted_plant", [-1.9, 0, .5]) + model("props", "floor_lamp", [1.95, 0, -.1])
room += model("props", "rug", [0, .005, -1.0]) + model("props", "wall_clock", [-.1, 2.05, -2.39])
room += model("props", "guitar", [.95, 0, -2.25]) + model("props", "plush_toy", [1.55, .62, -1.9]) + model("props", "mug", [.52, .74, .62])
shelf = model("props", "bookshelf", [-.75, 0, -2.25])
if not shelf:
    shelf = [box([-.75, .9, -2.25], [1.1, 1.8, .3], WOOD), box([-1.0, 1.9, -2.25], [.35, .2, .25], "#b8a888")]
    for y in [1.5, 1.05, .6]:
        shelf.append(box([-.75, y, -2.09], [.98, .36, .02], DARK))
        x = -1.2
        while x < -.36:
            w, h = random.choice([.06, .08, .1]), random.choice([.24, .28, .3])
            shelf.append(box([x + w / 2, y - .18 + h / 2, -2.07], [w - .01, h, .04],
                             random.choice(["#8a2a2a", "#2a4a8a", "#3a6a3a", "#b8963a", "#5a3a6a", "#c8c0a8"])))
            x += w
room += shelf

# ---------- game: an endless world to wander (no goal: walking around IS the game) ----------
def prop(name, w=1, scale=(1, 1), c=None, kind="level", notable=None, use=None, water=0):
    """One kind of thing a biome places. notable = worth walking up to (the streamer names it);
    use = what happens when the player reaches it: a part that turns, or {"take": 1} to pick it up; water = only on ponds.
    The walking sim is calm: an enemy-kind model is refused (harmless wildlife is kind "critter")."""
    side = os.path.join(ROOT, "assets", kind, name, name + ".json")
    if os.path.exists(side) and json.load(open(side)).get("kind") == "enemy":
        raise ValueError("%s is an enemy: the walking sim has no enemies (use a critter or a calm thing)" % name)
    d = {"glb": "res://assets/%s/%s/%s.glb" % (kind, name, name), "w": w, "scale": list(scale)}
    for k, v in (("c", c), ("notable", notable), ("use", use), ("water", water)):
        if v:
            d[k] = v
    return d if os.path.exists(os.path.join(ROOT, "assets", kind, name, name + ".glb")) else None


def biome(name, ground, density, props, at=None, lift=0):
    """density = things per 4 x 4 m on average (clearings and thickets vary it); at = the biome's spot in the temperature/moisture noise fields (game/worldgen.gd); lift = metres it raises the ground."""
    b = {"name": name, "ground": ground, "density": density, "props": [p for p in props if p]}
    if at:
        b.update(at=list(at), lift=lift)
    return b


TAKE = {"take": 1, "sfx": "pickup_coin"}
# The template walking sim: one endless forest whose biomes are forest types, placed in (temperature, moisture)
# so cold snowy pines sit high, wet mushroom hollows low with ponds, and neighbours fade into each other.
WORLD = {"seed": 7, "chunk": 16, "radius": 3, "gate_every": 0, "biome_scale": 240, "trail": "#8a7650", "water": "#3a6a7a", "biomes": [
    biome("pine forest", "#4e5a30", 1.1, [
        prop("tree_pine", 4, (.9, 1.6)), prop("tree_pine", 3, (1.1, 1.7), c={"leaf": "#2a4e2a"}), prop("pine_tall", 2, (.9, 1.2)),
        prop("tree_stump", 1), prop("log", 1), prop("rock_small", 1.2), prop("bush", .8, c={"leaf": "#3a6a30"}), prop("grass_tuft", 1.5),
        prop("log_pile", .3, kind="props"), prop("campfire", .25, notable="campfire"), prop("tent_dome", .2, notable="tent"),
        prop("beehive", .15, kind="props", notable="beehive"), prop("lantern", .12, kind="pickups", notable="lantern", use=TAKE)],
        at=(-.22, -.36), lift=.8),
    biome("old pinewood", "#3e5a32", 1.2, [
        prop("pine_tall", 5, (1, 1.45)), prop("tree_snag", 1, (.9, 1.2)), prop("tree_pine", 1, (1.4, 1.9)), prop("log", 1.5, (1, 1.3)),
        prop("rock_large", .6), prop("mushroom_big", .5, (.6, .9)), prop("bush", .8, c={"leaf": "#2e5a2a"}), prop("tree_stump", .6, (1, 1.3)),
        prop("watchtower", .2, notable="watchtower"), prop("log_cabin", .15, notable="log cabin"),
        prop("signpost", .15, notable="old signpost")],
        at=(-.22, .38), lift=.3),
    biome("leafy wood", "#4f7d34", 1.1, [
        prop("tree_round", 6, (.9, 1.5)), prop("tree_round", 3, (1.1, 1.6), c={"leaf": "#2f7a3a"}), prop("bush", 2.5), prop("flower_clump", 2),
        prop("grass_tuft", 3), prop("rock_small", 1), prop("tree_stump", .5), prop("well", .2, notable="old well"),
        prop("cottage_round", .15, notable="round cottage"), prop("bench", .15, notable="bench"), prop("bird", .2, kind="enemies", notable="bird"),  # a critter
        prop("coin", .2, kind="pickups", notable="coin", use=TAKE)],
        at=(.08, .05), lift=0),
    biome("autumn wood", "#9a7c3c", 1.05, [
        prop("tree_round", 3, (.9, 1.4), c={"leaf": "#c8662a"}), prop("tree_round", 2.5, (1, 1.5), c={"leaf": "#d8a030"}),
        prop("tree_round", 1, (.9, 1.3), c={"leaf": "#a83a24"}), prop("bush", 1.5, c={"leaf": "#b8742a"}), prop("log", 1),
        prop("tree_stump", .8), prop("grass_tuft", 1.5, c={"blade": "#a08a3a"}), prop("rock_small", .8),
        prop("tent", .15, notable="tent"), prop("campfire_spit", .2, kind="props", notable="cooking fire"),
        prop("treasure_chest", .12, notable="treasure chest", use={"part": "lid", "rot": [-75, 0, 0], "sfx": "chest_open"}),
        prop("hay_bale", .12, kind="props", notable="hay bale")],
        at=(.3, -.4), lift=.2),
    biome("snowy pines", "#d4dbe2", .9, [
        prop("snowy_pine", 5, (.9, 1.6)), prop("snowy_pine", 2, (1.3, 1.9)), prop("rock_large", .8, c={"moss": "#e6ecf0", "grass": "#dce4ea"}),
        prop("log", .6, c={"bark": "#4a3a2e"}), prop("tree_snag", .4), prop("ice_spire", .15, notable="ice spire"),
        prop("log_cabin", .2, notable="log cabin"), prop("igloo", .12, notable="igloo"), prop("sled", .15, kind="props", notable="sled"),
        prop("snow_slider", .1, kind="enemies", notable="snow bird")],  # a critter
        at=(-.45, .05), lift=2.4),
    biome("dead wood", "#625a48", .9, [
        prop("tree_dead", 4, (.9, 1.5)), prop("tree_gnarled", 3, (.8, 1.2)), prop("tree_snag", 2), prop("rock_small", 1),
        prop("grass_tuft", 1, c={"blade": "#7a7450"}), prop("grave_stone", .3, notable="gravestone"),
        prop("grave_cross", .15, kind="props", notable="old grave"), prop("broken_pillar", .2, notable="ruin"),
        prop("altar", .08, kind="props", notable="stone altar"), prop("statue_plinth", .12, notable="old statue")],
        at=(.5, .0), lift=.4),
    biome("mushroom hollow", "#3a5a36", 1.0, [
        prop("mushroom_big", 3, (.9, 2.2)), prop("mushroom_big", 1.5, (.8, 1.8), c={"cap": "#7a3ab0"}), prop("tree_gnarled", 1.5, (.8, 1.1)),
        prop("tree_round", 1, (1, 1.4), c={"leaf": "#3e6e3a"}), prop("bush", 1, c={"leaf": "#2e5e34"}), prop("grass_tuft", 2), prop("log", .8),
        prop("lily_pad", 4, (.8, 1.3), water=1), prop("crystal", .12, notable="glowing crystal"),
        prop("bench", .12, notable="mossy bench"), prop("flower_clump", .12, (1.2, 1.5), notable="wildflowers")],
        at=(.3, .45), lift=-1.3),
]}
# The template block sandbox (genre "Block sandbox", game/sandbox.gd + game/voxel.gd): an endless block world to mine,
# craft and build in. Biomes sit in the same temperature/moisture fields as the forest; top/under are block names
# (game/sandbox/blocks.json), tree "broadleaf" | "pine" | "none", trees = chance per tree spot, lift in metres.
def sbiome(name, at, top, tree, trees, lift, under="dirt"):
    return {"name": name, "at": list(at), "top": top, "under": under, "tree": tree, "trees": trees, "lift": lift}


SANDBOX = {"seed": 11, "radius": 4, "biome_scale": 220, "water": 17, "snow": 34, "day": 600, "day_start": 0.08, "palette": {},
           "biomes": [sbiome("meadow", (.1, 0), "grass", "broadleaf", .15, 0), sbiome("broadleaf wood", (.25, .35), "grass", "broadleaf", .6, 1),
                      sbiome("pine wood", (-.25, .2), "grass", "pine", .55, 3), sbiome("snowfield", (-.45, -.1), "snow", "pine", .25, 7),
                      sbiome("dunes", (.5, -.4), "sand", "none", 0, -1, "sand"), sbiome("gravel hills", (-.1, -.45), "gravel", "none", 0, 5, "gravel")]}


def sandbox_record(prompt, title, seed, sky="#8ec0ec"):
    return {"prompt": prompt, "title": title, "genre": "Block sandbox",
            "tags": ["block", "blocks", "voxel", "cube", "cubes", "mine", "mining", "dig", "digging", "craft", "crafting", "build",
                     "building", "sandbox", "ore", "pickaxe", "survival"],
            "sky": sky, "ambient": "#c0ccd8", "sun": [-50, 30], "fog_range": [30, 58],
            "mover": {"speed": 4.3, "accel": 40, "gravity": 26, "jump": 1.25, "lock": ""}, "cam": {"offset": [0, 4, 6.5]},
            "player": "res://assets/actors/cadet/cadet.glb", "player_tints": {}, "font": "pixelify",
            "footstep": "footstep_grass", "music": "music_walk", "ambience": "ambience_garden",
            "start": [0, 0, 0], "sandbox": dict(SANDBOX, seed=seed), "items": []}


P_SANDBOX = "endless block world to mine, craft and build in"
P_STREAMER = "streamer with shoulder-length red hair, a headset, a green field jacket and a scarf"
P_ROOM = "cosy bedroom streaming setup with a bookshelf, posters, a bed and a warm lamp"
P_GAME = "endless walking simulator through meadows, forests and ruins"
lib = {
    "current": {"streamer": norm(P_STREAMER), "room": norm(P_ROOM), "game": norm(P_GAME)},
    "streamer": {norm(P_STREAMER): {"prompt": P_STREAMER, "actor": "res://assets/actors/t33_radio/t33_radio.glb", "tints": {},
                                    "persona": "cosy", "voice": [215, 1.2]}},
    "room": {norm(P_ROOM): {
        "prompt": P_ROOM, "tags": ["bedroom", "room", "desk", "setup", "cosy", "gamer"], "ref": "res://library/refs/room_generic.png",
        "sky": "#1a1420", "ambient": "#b09880", "sun": [-35, 25], "seat": [0, 0, 0], "keyboard": [.16, .8, .44], "mouse": [-.3, .8, .44],
        "look_screen": [0, 1.1, 2.0], "look_chat": [1.0, 1.25, 2.0],
        "cam": {"p": [0, 1.25, 1.3], "look": [0, .98, 0], "fov": 50}, "items": room}},
    "game": {norm(P_GAME): {
        "prompt": P_GAME, "title": "WANDERLANDS", "genre": "Walking sim",
        "tags": ["walk", "walking", "explore", "endless", "infinite", "open", "world", "wander", "sandbox", "simulator", "forest", "woods"],
        "sky": "#9cc4ea", "ambient": "#b8c8d8", "sun": [-50, 40], "fog_range": [22, 54],
        "mover": {"speed": 4, "accel": 30, "gravity": 22, "jump": 1.0, "lock": ""}, "cam": {"offset": [0, 4, 6.5]},
        "player": "res://assets/actors/cadet/cadet.glb", "player_tints": {},
        "footstep": "footstep_grass", "music": "music_walk", "ambience": "ambience_garden",
        "start": [0, .1, 0], "world": WORLD, "items": []},
        norm(P_SANDBOX): sandbox_record(P_SANDBOX, "BLOCKWORKS", 11)},
}
out = os.path.join(ROOT, "library", "prompts.json")
fixtures_path = os.path.join(ROOT, "library", "catalog", "mechanic_fixture_games.json")
with open(fixtures_path, encoding="utf-8") as file:
    fixtures = json.load(file)
fixtures.update(lib["game"])
with open(fixtures_path, "w", encoding="utf-8") as file:
    json.dump(fixtures, file, indent="\t", ensure_ascii=False)
    file.write("\n")

with open(out, encoding="utf-8") as file:
    saved = json.load(file)
for area in ("streamer", "room"):
    saved.setdefault(area, {}).update(lib[area])
with open(out, "w", encoding="utf-8") as file:
    json.dump(saved, file, indent="\t", ensure_ascii=False)
    file.write("\n")
print("wrote", out, "| room: %d models + %d boxes" % (sum("glb" in i for i in room), sum("glb" not in i for i in room)),
      "| things per biome:", {b["name"]: len(b["props"]) for b in WORLD["biomes"]})
