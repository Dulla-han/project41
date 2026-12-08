import sys
import cv2
import torch
import numpy as np
import torch.nn.functional as F

from models.IFRNet import Model


if len(sys.argv) != 3:
    print("Usage:")
    print("python video_4x.py input.mp4 output.mp4")
    sys.exit(1)


input_path = sys.argv[1]
output_path = sys.argv[2]


# ------------------------------------------------------------
# Device
# ------------------------------------------------------------

device = torch.device("cuda" if torch.cuda.is_available() else "cpu")

print("Device:", device)

if device.type == "cuda":
    print("GPU:", torch.cuda.get_device_name(0))


# ------------------------------------------------------------
# Load IFRNet
# ------------------------------------------------------------

model = Model().to(device).eval()

checkpoint_path = "./checkpoints/IFRNet/IFRNet_GoPro.pth"

checkpoint = torch.load(
    checkpoint_path,
    map_location=device
)

model.load_state_dict(checkpoint)

print("Loaded checkpoint:", checkpoint_path)


# ------------------------------------------------------------
# Open input video
# ------------------------------------------------------------

cap = cv2.VideoCapture(input_path)

if not cap.isOpened():
    raise RuntimeError(f"Could not open video: {input_path}")


fps = cap.get(cv2.CAP_PROP_FPS)

width = int(cap.get(cv2.CAP_PROP_FRAME_WIDTH))
height = int(cap.get(cv2.CAP_PROP_FRAME_HEIGHT))

frame_count = int(cap.get(cv2.CAP_PROP_FRAME_COUNT))


output_fps = fps * 4


print()
print("Input:")
print(f"  Resolution: {width}x{height}")
print(f"  FPS:        {fps}")
print(f"  Frames:     {frame_count}")

print()
print("Output:")
print(f"  FPS:        {output_fps}")
print("  Interpolation: 4x")
print()


# ------------------------------------------------------------
# Video writer
# ------------------------------------------------------------

fourcc = cv2.VideoWriter_fourcc(*"mp4v")

writer = cv2.VideoWriter(
    output_path,
    fourcc,
    output_fps,
    (width, height)
)

if not writer.isOpened():
    raise RuntimeError("Could not create output video.")


# ------------------------------------------------------------
# Helpers
# ------------------------------------------------------------

def frame_to_tensor(frame):
    """
    OpenCV BGR uint8
           ↓
    RGB PyTorch tensor [1, 3, H, W], range 0..1
    """

    frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)

    tensor = torch.from_numpy(frame)
    tensor = tensor.permute(2, 0, 1)
    tensor = tensor.float() / 255.0

    return tensor.unsqueeze(0).to(device)


def pad_tensor(tensor):
    """
    IFRNet downsamples four times, so dimensions should be
    divisible by 16.
    """

    h, w = tensor.shape[-2:]

    pad_h = (16 - h % 16) % 16
    pad_w = (16 - w % 16) % 16

    tensor = F.pad(
        tensor,
        (0, pad_w, 0, pad_h)
    )

    return tensor


def tensor_to_frame(tensor):
    """
    IFRNet tensor
          ↓
    OpenCV BGR uint8
    """

    # Remove padding
    tensor = tensor[:, :, :height, :width]

    tensor = tensor[0]
    tensor = tensor.permute(1, 2, 0)

    tensor = tensor.clamp(0.0, 1.0)

    frame = (
        tensor.detach().cpu().numpy() * 255.0
    ).astype(np.uint8)

    frame = cv2.cvtColor(
        frame,
        cv2.COLOR_RGB2BGR
    )

    return frame


# ------------------------------------------------------------
# Temporal positions
#
# A ---- 0.25 ---- 0.50 ---- 0.75 ---- B
# ------------------------------------------------------------

embt = torch.tensor(
    [0.25, 0.50, 0.75],
    dtype=torch.float32,
    device=device
).view(3, 1, 1, 1)


# ------------------------------------------------------------
# Read first frame
# ------------------------------------------------------------

success, previous_frame = cap.read()

if not success:
    raise RuntimeError("Input video contains no frames.")


processed_pairs = 0


# ------------------------------------------------------------
# Interpolation
# ------------------------------------------------------------

with torch.inference_mode():

    while True:

        success, current_frame = cap.read()

        if not success:
            break


        # Write original frame A
        writer.write(previous_frame)


        # Convert both original frames to tensors
        img0 = pad_tensor(
            frame_to_tensor(previous_frame)
        )

        img1 = pad_tensor(
            frame_to_tensor(current_frame)
        )


        # We want 3 outputs from the same pair:
        #
        # t = 0.25
        # t = 0.50
        # t = 0.75
        #
        # Batch the original frames 3 times.

        img0_batch = img0.repeat(3, 1, 1, 1)
        img1_batch = img1.repeat(3, 1, 1, 1)


        # One IFRNet inference call produces all three.
        interpolated = model.inference(
            img0_batch,
            img1_batch,
            embt
        )


        # Write t = 0.25
        writer.write(
            tensor_to_frame(
                interpolated[0:1]
            )
        )


        # Write t = 0.50
        writer.write(
            tensor_to_frame(
                interpolated[1:2]
            )
        )


        # Write t = 0.75
        writer.write(
            tensor_to_frame(
                interpolated[2:3]
            )
        )


        previous_frame = current_frame

        processed_pairs += 1


        if processed_pairs % 10 == 0:

            percentage = (
                processed_pairs
                / max(frame_count - 1, 1)
                * 100
            )

            print(
                f"\rProcessed "
                f"{processed_pairs}/{frame_count - 1} "
                f"({percentage:.1f}%)",
                end=""
            )


# Write final original frame
writer.write(previous_frame)


# ------------------------------------------------------------
# Cleanup
# ------------------------------------------------------------

cap.release()
writer.release()


print()
print()
print("Finished!")
print("Output:", output_path)