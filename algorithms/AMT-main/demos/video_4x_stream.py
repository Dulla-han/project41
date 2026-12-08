import argparse
import cv2
import torch
from omegaconf import OmegaConf

import sys
sys.path.append(".")

from utils.build_utils import build_from_cfg
from utils.utils import img2tensor, tensor2img, InputPadder


parser = argparse.ArgumentParser()

parser.add_argument(
    "-c", "--config",
    default="cfgs/AMT-G.yaml"
)

parser.add_argument(
    "-p", "--ckpt",
    default="pretrained/amt-g.pth"
)

parser.add_argument(
    "-i", "--input",
    required=True
)

parser.add_argument(
    "-o", "--output",
    required=True
)

parser.add_argument(
    "--scale",
    type=float,
    default=1.0
)

args = parser.parse_args()


# --------------------------------------------------
# Device
# --------------------------------------------------

device = torch.device(
    "cuda" if torch.cuda.is_available() else "cpu"
)

print("Device:", device)

if device.type == "cuda":
    print("GPU:", torch.cuda.get_device_name(0))


# --------------------------------------------------
# Load AMT model
# --------------------------------------------------

network_cfg = OmegaConf.load(args.config).network

print(
    f"Loading [{network_cfg.name}] "
    f"from [{args.ckpt}]..."
)

model = build_from_cfg(network_cfg)

checkpoint = torch.load(
    args.ckpt,
    map_location=device
)

model.load_state_dict(
    checkpoint["state_dict"]
)

model = model.to(device)
model.eval()


# --------------------------------------------------
# Open input video
# --------------------------------------------------

cap = cv2.VideoCapture(args.input)

if not cap.isOpened():
    raise RuntimeError(
        f"Could not open {args.input}"
    )

fps = cap.get(cv2.CAP_PROP_FPS)

width = int(
    cap.get(cv2.CAP_PROP_FRAME_WIDTH)
)

height = int(
    cap.get(cv2.CAP_PROP_FRAME_HEIGHT)
)

frame_count = int(
    cap.get(cv2.CAP_PROP_FRAME_COUNT)
)

output_fps = fps * 4


print()
print(
    f"Input: {width}x{height}, "
    f"{fps:.3f} FPS, "
    f"{frame_count} frames"
)

print(
    f"Output: {output_fps:.3f} FPS"
)

print(
    f"Scale factor: {args.scale}"
)

print()


# --------------------------------------------------
# Padding
# --------------------------------------------------

padding = int(16 / args.scale)

padder = InputPadder(
    (height, width),
    padding
)


# --------------------------------------------------
# Output video
# --------------------------------------------------

fourcc = cv2.VideoWriter_fourcc(
    *"mp4v"
)

writer = cv2.VideoWriter(
    args.output,
    fourcc,
    output_fps,
    (width, height)
)

if not writer.isOpened():
    raise RuntimeError(
        "Could not create output video."
    )


# --------------------------------------------------
# Temporal position
#
# AMT-G is a fixed midpoint model.
# Every call predicts t = 0.5.
# --------------------------------------------------

embt = torch.tensor(
    0.5,
    dtype=torch.float32,
    device=device
).view(1, 1, 1, 1)


# --------------------------------------------------
# Helpers
# --------------------------------------------------

def frame_to_tensor(frame):
    """
    OpenCV BGR -> AMT RGB tensor
    """

    rgb = cv2.cvtColor(
        frame,
        cv2.COLOR_BGR2RGB
    )

    tensor = img2tensor(rgb).float()

    tensor = padder.pad(tensor)

    return tensor.to(device)


def tensor_to_frame(tensor):
    """
    AMT tensor -> OpenCV BGR
    """

    tensor = padder.unpad(tensor)

    rgb = tensor2img(tensor)

    return cv2.cvtColor(
        rgb,
        cv2.COLOR_RGB2BGR
    )


def interpolate(a, b):
    """
    Generate the temporal midpoint
    between tensors a and b.
    """

    result = model(
        a,
        b,
        embt,
        scale_factor=args.scale,
        eval=True
    )

    return result["imgt_pred"]


# --------------------------------------------------
# Read first frame
# --------------------------------------------------

ok, previous_frame = cap.read()

if not ok:
    raise RuntimeError(
        "Input video contains no frames."
    )


processed = 0


# --------------------------------------------------
# Streaming interpolation
# --------------------------------------------------

with torch.inference_mode():

    while True:

        ok, current_frame = cap.read()

        if not ok:
            break

        # Original frames
        frame0 = frame_to_tensor(
            previous_frame
        )

        frame1 = frame_to_tensor(
            current_frame
        )


        # ------------------------------------------
        # First level
        #
        # A -------- M -------- B
        # ------------------------------------------

        middle = interpolate(
            frame0,
            frame1
        )


        # ------------------------------------------
        # Second level
        #
        # A --- Q1 --- M --- Q3 --- B
        # ------------------------------------------

        quarter1 = interpolate(
            frame0,
            middle
        )

        quarter3 = interpolate(
            middle,
            frame1
        )


        # ------------------------------------------
        # Write immediately
        #
        # Nothing accumulates in RAM.
        # ------------------------------------------

        writer.write(
            previous_frame
        )

        writer.write(
            tensor_to_frame(quarter1)
        )

        writer.write(
            tensor_to_frame(middle)
        )

        writer.write(
            tensor_to_frame(quarter3)
        )


        # Next pair
        previous_frame = current_frame

        processed += 1


        if processed % 10 == 0:

            percentage = (
                processed
                / max(frame_count - 1, 1)
                * 100
            )

            print(
                f"\rProcessed "
                f"{processed}/{frame_count - 1} "
                f"({percentage:.1f}%)",
                end=""
            )


        # Explicitly release references to
        # the current GPU tensors.
        del frame0
        del frame1
        del middle
        del quarter1
        del quarter3


# Last original frame
writer.write(
    previous_frame
)


cap.release()
writer.release()


print()
print()
print("Finished.")
print("Output:", args.output)