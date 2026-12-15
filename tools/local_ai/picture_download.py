"""Download the three official Picture Maker files used by the local chat workflow."""
import os
from pathlib import Path

data = Path(__file__).resolve().parents[2] / "work/local-ai"
os.environ["HF_HUB_CACHE"] = str(data / "cache/hub")
os.environ["HF_XET_CACHE"] = str(data / "cache/xet")
from huggingface_hub import hf_hub_download

repo = "black-forest-labs/flux-3-image-klein-comfy"
for filename in (
    "diffusion_models/flux3-image-klein-int8-convrot.safetensors",
    "text_encoders/qwen3vl_4b_int8_convrot.safetensors",
    "vae/flux2-vae.safetensors",
):
    print(hf_hub_download(repo, filename, local_dir=data / "ComfyUI/models", token=True))
