"""Reference measurements and review for new webcam presets."""
import json
from pathlib import Path
from PIL import Image

from local_ai.prop_review import consult


def brief(area, title, reference, fixes):
    with Image.open(reference) as image:
        width, height = image.size
    if area == "streamer":
        parts = ("head (entire face), torso, neck, hips, uparm_L, forearm_L, hand_L, thigh_L, shin_L, foot_L, "
                 "uparm_R, forearm_R, hand_R, thigh_R, shin_R, foot_R. L is viewer RIGHT. For hidden parts "
                 "sample matching visible cloth, shoes or skin. Add distinct visible features as extra parts "
                 "(hair, hat, beard, collar, etc), setting parent to head or torso. Avoid background.")
    else:
        parts = ("wall (unobstructed material sample), floor, left_wall, right_wall, chair, seat, desk (clean "
                 "surface sample), keyboard, mouse, microphone, boom. Add individual visible landmarks and "
                 "furniture as extra parts with their full bounds. Avoid baking furniture into wall samples.")
    prompt = f"""As Judge assign Local Modeller a new {area} based on this {width}x{height} image.
Subject data: {json.dumps(title)}. Trace the material boundaries in image pixels from top left.
Return only JSON {{"parts":{{"name":{{"box":[left,top,right,bottom],"material":"short description",
"parent":"head"}}}}}}. Include these exact names: {parts} Use 20 parts maximum.
For visible subjects give tight full bounds. Parent is only used for extra streamer features.
For keyboard the box must run from chair edge to camera edge. No stock assets.
Corrections from previous review: {json.dumps(fixes)}"""
    result = consult(prompt, [("Actual reference", reference)])
    answer = result["result"]
    data = json.loads(answer[answer.index("{"):answer.rindex("}") + 1])
    return dict(area=area, title=title, route=result["route"], parts=data["parts"], corrections=fixes)
