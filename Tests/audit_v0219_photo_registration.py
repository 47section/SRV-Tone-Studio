#!/usr/bin/env python3
"""Read-only alpha coverage verification using the actual C++ layout.
Usage: python Tests/audit_v0219_photo_registration.py path/to/srv_v0219_tests
Requires Pillow. No assets are altered.
"""
import sys
import subprocess
from pathlib import Path
from math import ceil, floor
from PIL import Image
root = Path(__file__).resolve().parents[1]
source = root / "Assets/Pedals/Historical"
images = {p.stem: Image.open(p).getchannel("A") for p in source.glob("*.png") }
output = subprocess.check_output([str(Path(sys.argv[1]).resolve()), "--rectangles"], text=True)
worst = {}
for line in set(output.splitlines()):
    asset, device, variant, part, *nums = line.split()
    if asset == "generic":  # generic shells are bounded by the explicit safe face
        continue
    W, H, x, y, w, h = map(int, nums)
    if asset == "rack":
        # Model-specific artwork uses identical three-slice registration:
        # preserved 58 px full endcaps and a stretched central metal face.
        for model in range(5):
            alpha = images[f"rack_{model}"]
            iw, ih = alpha.size
            edge = max(1, iw*8//100)
            map_x = lambda u: edge+(u-58)*(iw-2*edge)/(W-116)
            q = alpha.crop((ceil(map_x(x+1)), ceil((y+1)*ih/H), floor(map_x(x+w-1)), floor((y+h-1)*ih/H)))
            hist = q.histogram()
            assert sum(hist[240:])/max(1,sum(hist)) >= .995, (model, part)
        continue
    alpha = images[asset]
    iw, ih = alpha.size
    # One logical pixel inward allows for rounding in integer mapRect;
    # every visible control itself is inset from its registered region.
    q = alpha.crop((ceil((x+1)*iw/W), ceil((y+1)*ih/H), floor((x+w-1)*iw/W), floor((y+h-1)*ih/H)))
    hist = q.histogram()
    coverage = sum(hist[240:]) / max(1, sum(hist))
    k = (asset, part)
    worst[k] = min(coverage, worst.get(k, 1.0))
for k, v in sorted(worst.items()):
    assert v >= .995, (k, v)
print(f"{len(worst)} distinct historical image/control registrations: >=99.5% opaque source-pixel coverage at minimum window size; all five rack faces also passed.")
