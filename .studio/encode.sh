#!/usr/bin/env bash
set -euo pipefail
for mode in "$@"; do
 fps=48
 if [[ $mode = saver ]]; then fps=24; fi
 ./film "$mode" < mask.raw | ffmpeg -v error -y -f rawvideo -pix_fmt bgra -s 3840x2160 -r "$fps" -i - -an -filter_threads 5 -vf 'scale=1920:1080:flags=lanczos+accurate_rnd:out_color_matrix=bt709,format=yuv420p' -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:v libx264 -threads 8 -preset fast -crf 14 -movflags +faststart "$mode.mp4"
 echo "$mode complete"
done
