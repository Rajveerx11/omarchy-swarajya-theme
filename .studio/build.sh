#!/usr/bin/env bash
# Render into an ignored work directory. Never modify an installed theme.
set -euo pipefail
cd "$(dirname "$0")"
src=$PWD
case "${1:-still}" in still|full) ;; *) echo "Usage: bash .studio/build.sh [still|full]" >&2; exit 2;; esac
mkdir -p out/backgrounds/{intros,loops}
cd out
cp "$src/Sahyadri-source.png" .
mkdir -p fonts
cp "$src"/fonts/* fonts/
ffmpeg -v error -y -i "$src/plate.png" -pix_fmt gray -f rawvideo mask.raw
g++ -std=c++17 -O3 -Wall "$src/film.cpp" -o film $(pkg-config --cflags --libs pangocairo fontconfig)
for scene in still land; do
  ./film "$scene" < mask.raw
  dest=Pratapgad
  if [[ $scene = land ]]; then dest=Sahyadri; fi
  ffmpeg -v error -y -i "$scene-4K.png" -vf 'scale=1920:1080:flags=lanczos' -frames:v 1 "backgrounds/$dest.png"
done
echo "Posters are in $PWD/backgrounds"
if [[ ${1:-still} == still ]]; then exit 0; fi
"${PYTHON:-python3}" "$src/score.py"
ffmpeg -v error -y -loop 1 -framerate 48 -i "$src/Encounter.png" -frames:v 168 -tune stillimage \
  -filter_threads 4 -vf "scale=1920:1080:flags=lanczos+accurate_rnd:out_color_matrix=bt709,format=yuv420p,setsar=1" \
  -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:v libx264 -threads 6 -preset fast -crf 13 -movflags +faststart encounter.mp4
bash "$src/encode.sh" loop &
loop_pid=$!
trap 'kill "$loop_pid" 2>/dev/null || true' EXIT
bash "$src/encode.sh" fort seal saver
wait "$loop_pid"
trap - EXIT
printf "file 'fort.mp4'\nfile 'encounter.mp4'\nfile 'seal.mp4'\n" > intro.txt
ffmpeg -v error -y -f concat -safe 0 -i intro.txt -i drums.wav -map 0:v -map 1:a \
  -c:v copy -c:a aac -b:a 256k -movflags +faststart backgrounds/intros/Pratapgad.mp4
cp loop.mp4 backgrounds/loops/Pratapgad.mp4
echo "Rendered the login video, loop and saver in $PWD"
