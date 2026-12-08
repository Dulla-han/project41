import sys
import os
import numpy as np
import torch
import imageio.v2 as imageio

from models.IFRNet import Model
from utils import read


if len(sys.argv) != 3:
    print("Usage: python demo_4x.py img0.png img1.png")
    sys.exit(1)

img0_path = sys.argv[1]
img1_path = sys.argv[2]

device = torch.device("cuda" if torch.cuda.is_available() else "cpu")

print("Device:", device)

if device.type == "cuda":
    print("GPU:", torch.cuda.get_device_name(0))


# Load IFRNet
model = Model().to(device).eval()

checkpoint_path = "./checkpoints/IFRNet/IFRNet_GoPro.pth"

model.load_state_dict(
    torch.load(checkpoint_path, map_location=device)
)

print("Loaded:", checkpoint_path)


# Read images
img0_np = read(img0_path)
img1_np = read(img1_path)

# Remove alpha channel if present
if img0_np.shape[2] == 4:
    img0_np = img0_np[:, :, :3]

if img1_np.shape[2] == 4:
    img1_np = img1_np[:, :, :3]

img0 = (
    torch.tensor(img0_np.transpose(2, 0, 1))
    .float()
    .div(255.0)
    .unsqueeze(0)
    .to(device)
)

img1 = (
    torch.tensor(img1_np.transpose(2, 0, 1))
    .float()
    .div(255.0)
    .unsqueeze(0)
    .to(device)
)


# Generate 25%, 50%, 75%
embt = torch.tensor(
    [0.25, 0.50, 0.75],
    dtype=torch.float32,
    device=device
).view(3, 1, 1, 1)

img0_batch = img0.repeat(3, 1, 1, 1)
img1_batch = img1.repeat(3, 1, 1, 1)


with torch.inference_mode():

    interpolated = model.inference(
        img0_batch,
        img1_batch,
        embt
    )


os.makedirs("output_4x", exist_ok=True)


# Save originals
imageio.imwrite(
    "output_4x/img0.png",
    img0_np
)

imageio.imwrite(
    "output_4x/img4.png",
    img1_np
)


# Save generated frames
for i in range(3):

    frame = interpolated[i]

    frame = (
        frame
        .permute(1, 2, 0)
        .cpu()
        .numpy()
    )

    frame = np.clip(
        frame * 255.0,
        0,
        255
    ).astype(np.uint8)

    imageio.imwrite(
        f"output_4x/img{i + 1}.png",
        frame
    )


print("Finished.")
print("Results are in output_4x/")
