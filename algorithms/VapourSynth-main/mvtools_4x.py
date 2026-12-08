import os
import sys

import numpy as np
from PIL import Image

import vapoursynth as vs


if len(sys.argv) != 3:
    print("Usage: python mvtools_4x.py img1.png img2.png")
    sys.exit(1)


path0 = sys.argv[1]
path1 = sys.argv[2]

core = vs.core


# ---------------------------------------------------------
# Load the two input images
# ---------------------------------------------------------

img0 = np.asarray(
    Image.open(path0).convert("RGB"),
    dtype=np.uint8
)

img1 = np.asarray(
    Image.open(path1).convert("RGB"),
    dtype=np.uint8
)


if img0.shape != img1.shape:
    raise RuntimeError(
        f"Images must have identical dimensions. "
        f"Got {img0.shape} and {img1.shape}"
    )


height, width, _ = img0.shape

images = [img0, img1]


print(f"Input resolution: {width}x{height}")


# ---------------------------------------------------------
# Create a two-frame VapourSynth RGB clip
# ---------------------------------------------------------

blank = core.std.BlankClip(
    width=width,
    height=height,
    format=vs.RGB24,
    length=2,
    fpsnum=1,
    fpsden=1
)


def insert_image(n, f):

    out = f.copy()

    image = images[n]

    for plane in range(3):

        dst = np.asarray(out[plane])

        dst[:, :] = image[:, :, plane]

    return out


rgb_clip = core.std.ModifyFrame(
    clip=blank,
    clips=blank,
    selector=insert_image
)


# ---------------------------------------------------------
# Convert RGB -> YUV
#
# MVTools works on planar video formats.
# Use YUV444 so we don't throw away chroma resolution.
# ---------------------------------------------------------

clip = core.resize.Bicubic(
    rgb_clip,
    format=vs.YUV444P8,
    matrix_s="709"
)


# ---------------------------------------------------------
# MVTools motion estimation
# ---------------------------------------------------------

super_clip = core.mv.Super(
    clip,
    pel=2
)


# Forward motion vectors
mvfw = core.mv.Analyse(
    super_clip,
    isb=False,
    delta=1,
    truemotion=True
)


# Backward motion vectors
mvbw = core.mv.Analyse(
    super_clip,
    isb=True,
    delta=1,
    truemotion=True
)


# ---------------------------------------------------------
# Generate the three intermediate frames
#
# FlowInter's time is expressed as percentage:
#
# 25 = quarter
# 50 = midpoint
# 75 = three quarters
# ---------------------------------------------------------

frame25 = core.mv.FlowInter(
    clip,
    super_clip,
    mvbw=mvbw,
    mvfw=mvfw,
    time=25.0
)[:1]


frame50 = core.mv.FlowInter(
    clip,
    super_clip,
    mvbw=mvbw,
    mvfw=mvfw,
    time=50.0
)[:1]


frame75 = core.mv.FlowInter(
    clip,
    super_clip,
    mvbw=mvbw,
    mvfw=mvfw,
    time=75.0
)[:1]


# ---------------------------------------------------------
# Construct:
#
# original0
# 25%
# 50%
# 75%
# original1
# ---------------------------------------------------------

output = core.std.Splice(
    [
        clip[:1],
        frame25,
        frame50,
        frame75,
        clip[1:2]
    ]
)


# ---------------------------------------------------------
# Convert back to RGB
# ---------------------------------------------------------

output_rgb = core.resize.Bicubic(
    output,
    format=vs.RGB24,
    matrix_in_s="709"
)


# ---------------------------------------------------------
# Save PNGs
# ---------------------------------------------------------

os.makedirs("output_4x", exist_ok=True)


for i in range(output_rgb.num_frames):

    with output_rgb.get_frame(i) as frame:

        r = np.array(frame[0])
        g = np.array(frame[1])
        b = np.array(frame[2])

        image = np.dstack(
            (r, g, b)
        ).astype(np.uint8)

        Image.fromarray(
            image,
            "RGB"
        ).save(
            f"output_4x/img{i}.png"
        )


print()
print("Finished.")
print()
print("output_4x/img0.png = original first image")
print("output_4x/img1.png = 25%")
print("output_4x/img2.png = 50%")
print("output_4x/img3.png = 75%")
print("output_4x/img4.png = original second image")