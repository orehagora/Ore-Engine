"""Asset and reference selections for the 100-model Ore review."""

import json

from model_editor_batch_review import REFERENCE, ROOT


def grid(path, names, columns, rows):
    return [(name, path, (i % columns, i // columns, columns, rows))
            for i, name in enumerate(names.split()) if name != "-"]


def catalog():
    groups = [
        ("Buildings", "level", grid("buildings_ref", """
            - - b_tower b_castle_wall b_keep -
            b_hangar b_temple b_factory
        """, 3, 3) + [(n, "layout_ratchet_and_clank_view", crop) for n, crop in (
            ("b_hangar_walkin", (715, 10, 955, 115)), ("b_dome_tower", (150, 150, 480, 330)),
            ("b_hut_stepped", (150, 150, 480, 330)), ("b_hut_market", (20, 365, 270, 465)),
            ("b_pad_octagon", (55, 445, 250, 585)))]),
        ("Level kit", "level", grid("level_kit_ref", """
            kit_floor_stone kit_wall_stone kit_corridor_stone kit_ramp_stone kit_platform_stone kit_track_asphalt
            kit_floor_metal kit_wall_metal kit_corridor_metal kit_ramp_metal kit_platform_metal -
            kit_floor_wood kit_wall_wood kit_corridor_wood kit_ramp_wood kit_platform_wood -
            kit_floor_snow kit_wall_snow kit_corridor_snow kit_ramp_snow kit_platform_snow -
        """, 6, 4)),
        ("Signs", "level", grid("signs_ref", """
            sg_signpost sg_flag sg_banner sg_arch sg_ring sg_pad sg_startline -
        """, 4, 2)),
        ("Hazards", "level", grid("hazards_ref", """
            hz_spikes hz_saw hz_mine hz_firepot hz_bumper - hz_pendulum hz_pit
        """, 4, 2)),
        ("Vehicles", "props", grid("vehicles_ref", """
            v_car - v_truck v_van v_motorbike car_buggy - -
        """, 4, 2) + [("v_shuttle_small", "layout_ratchet_and_clank_view", (55, 445, 250, 585))]),
        ("Effects", "effects", grid("effects_ref", """
            fx_puff fx_spark fx_splash fx_ring fx_smoke fx_flash
        """, 3, 2)),
        ("Pickups", "pickups", grid("pickups_ref", """
            pk_coin pk_gem pk_key pk_star pk_orb pk_potion pk_token pk_badge
        """, 4, 2)),
        ("Terrain props", "level", [(name, "terrain_ref", REFERENCE["terrain"][name]) for name in (
            "na_rock_large", "na_rock_flat", "na_flowers", "na_cliff", "na_island", "na_planet",
        )]),
        ("Creatures", "enemies", [("dragon_red", "", None), ("woolly", "woolly_ref", None)]),
    ]
    for family, reference, words in (
        ("Cliffs", "seta_cliffs", """
            oa_cliff_straight_8 oa_cliff_straight_8_b oa_cliff_straight_8_c oa_cliff_straight_8_d
            oa_cliff_inner_8 oa_cliff_outer_8 oa_cliff_diag_inner_8 oa_cliff_diag_outer_8
            oa_cliff_lip oa_cliff_lip_inner oa_cliff_lip_outer oa_cliff_lip_diag_inner oa_cliff_lip_diag_outer
        """),
        ("Ground", "seta_ground", """
            oa_ground_2 oa_ground_4 oa_ground_8 oa_ground_8_b
            oa_path_straight oa_path_bend oa_path_widen
        """),
        ("Water", "seta_water", """
            oa_water_2 oa_water_4 oa_water_edge_straight oa_water_edge_inner
        """),
        ("Landmarks", "seta_arch", "oa_rock_arch oa_boulder_m"),
    ):
        groups.append((family, "level", [(name, reference, None) for name in words.split()]))

    rows = []
    for family, folder, entries in groups:
        for name, reference, crop in entries:
            path = ROOT / "assets" / folder / name / f"{name}.json"
            metadata = json.loads(path.read_text(encoding="utf-8-sig"))
            assert path.with_suffix(".glb").is_file() and 0 <= metadata["score"] < 80
            rows.append(dict(name=name, family=family, folder=folder, metadata=metadata,
                             reference=reference, crop=crop))
    assert len(rows) == len({item["name"] for item in rows}) == 100, len(rows)
    return rows
