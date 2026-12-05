# -*- coding: utf-8 -*-
"""Kingdom: port/depth, the depth of the title and of the trees at the ends of the land for the 3D slider (flashporter tools/relief.py).

  python port/make_depth.py      (needs iw3; pictures and depth maps in build/depth: delete it to make them again)"""
import sys
from pathlib import Path

import numpy as np
from PIL import Image

GAME = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(GAME.parent / "flashporter/tools"))
import relief  # noqa: E402


def art(name):
    return Image.open(next((GAME / "original/assets/gfx").glob(name))).convert("RGBA")


tree, sky = art("treeline.png"), Image.new("RGBA", (96, 160), (110, 130, 150, 255))
scene = Image.alpha_composite(sky, tree)
flip = Image.Transpose.FLIP_LEFT_RIGHT
pictures = {"title": art("title.png"), "treeline": (tree, scene), "treelineLeft": (tree.transpose(flip), scene.transpose(flip))}
earth = np.zeros((160, 288), bool)
earth[106:] = True  # (there is writing on it)
relief.picture_depths(GAME / "build/depth", pictures, GAME / "port/depth", {"title": [earth]}, near=330)  # (the nearest quarter is on the screen: the earth)
