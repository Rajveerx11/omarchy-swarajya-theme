# Rebuild the artwork

Installation uses pre-rendered files. Only contributors need the build tools.

Run from the repository root on Linux with Bash, a C++17 compiler, pkg-config, Cairo, Pango, Fontconfig, and FFmpeg with libx264. The full build also needs Python 3, NumPy and SciPy. Set `PYTHON` to use a virtual environment.

```bash
bash .studio/build.sh still
bash .studio/build.sh full
```

Both commands write to `.studio/out/`. They leave tracked files and your desktop alone. The first produces both wallpaper stills. The full build adds the intro, loop and silent night video. It can take several minutes.

| To change | Edit |
| --- | --- |
| Landscape and encounter | [Sahyadri-source.png](Sahyadri-source.png) and [Encounter.png](Encounter.png) |
| Flag placement and folds | [fabric.h](fabric.h) |
| Mist, birds and embers | [landscape.h](landscape.h) |
| Seal, lettering, light and transitions | [film.cpp](film.cpp) |
| Percussion, timing and ambience | [score.py](score.py) |

The landscape and encounter source illustrations measure 1672 × 941. Cairo renders the landscape composition and effects at 3840 × 2160 before downsampling. The encounter stays static. The historical seal comes from [plate.png](plate.png), a grayscale coverage mask. Keep the font license with the font.

Review the files in `.studio/out/backgrounds/`. When ready, copy your chosen files to the corresponding paths in [backgrounds](../backgrounds). The optional night loop lives at `.extras/night/saver.mp4`. Run `omarchy agent look theme "$PWD"` to check contrast and image dimensions. Test a fork with a distinct theme name to avoid replacing your current installation. The optional audio helper checks for the slug `swarajya`, so update that check if you rename your fork.
