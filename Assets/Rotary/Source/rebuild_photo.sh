#!/usr/bin/env bash
# Extract original Gemini photo pixels. No generated horns, drum or optical-flow frames.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
out=$(cd "$here/.." && pwd)
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/raw" "$tmp/horn" "$tmp/drum"
magick "$here/Gemini_Rotary_Original.gif" -coalesce -strip "$tmp/raw/frame-%02d.png"
test "$(find "$tmp/raw" -name '*.png' | wc -l)" -eq 30
# Anti-aliased silhouette: remove only the surrounding backdrop, preserving the original cabinet.
magick -size 1080x1920 xc:black -fill white -draw 'scale 3,3 polygon 7,85 38,82 59,89 137,88 278,76 281,71 309,70 359,107 359,523 335,545 316,556 314,575 283,576 280,559 44,551 40,563 13,561 12,546 6,542 7,520 15,516 15,102 7,101' -resize 360x640 "$tmp/cab-mask.png"
magick "$tmp/raw/frame-00.png" "$tmp/cab-mask.png" -alpha off -compose CopyOpacity -composite -crop 360x524+0+62 +repage -strip PNG32:"$out/gemini_photo_base.png"
# Feather only the margins of two disjoint regions. The actual visible motors are
# copied from the GIF at full opacity; no painted or reconstructed objects.
magick -size 238x158 xc:black -fill white -draw 'rectangle 5,5 232,152' -blur 0x2 "$tmp/horn-mask.png"
magick -size 235x158 xc:black -fill white -draw 'rectangle 5,5 229,152' -blur 0x2 "$tmp/drum-mask.png"
for i in $(seq -w 0 29); do
  magick "$tmp/raw/frame-$i.png" -crop 238x158+49+106 +repage "$tmp/horn-mask.png" -alpha off -compose CopyOpacity -composite -strip PNG32:"$tmp/horn/frame-$i.png"
  magick "$tmp/raw/frame-$i.png" -crop 235x158+54+334 +repage "$tmp/drum-mask.png" -alpha off -compose CopyOpacity -composite -strip PNG32:"$tmp/drum/frame-$i.png"
done
magick montage "$tmp/horn"/frame-*.png -tile 6x5 -geometry 238x158+0+0 -background none -strip PNG32:"$out/gemini_photo_horn.png"
magick montage "$tmp/drum"/frame-*.png -tile 6x5 -geometry 235x158+0+0 -background none -strip PNG32:"$out/gemini_photo_drum.png"
