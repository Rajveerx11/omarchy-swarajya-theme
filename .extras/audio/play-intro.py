#!/usr/bin/python
"""Play one soundtrack at login, following the muted OWE renderer."""
import json
import re
from pathlib import Path
import subprocess
import time

home = Path.home()
theme_dir = home / ".local/state/omarchy/current"
theme_name = theme_dir / "theme.name"
base = theme_dir / "theme/backgrounds"
poster = base / "Pratapgad.png"
clip = base / "intros/Pratapgad.mp4"
current = home / ".local/state/omarchy/current/background"

def renderer():
    try:
        data = subprocess.run(["/usr/bin/owe", "render-status"], capture_output=True, timeout=.4)
        if data.returncode:
            return {}
        return json.loads(data.stdout)
    except (ValueError, OSError, subprocess.TimeoutExpired):
        return {}

def ours(s):
    if not s.get("intro") or s.get("eof") or current.resolve() != poster:
        return False
    # The preloaded login clip can have a /proc/PID/fd/N path.
    path = Path(s.get("path", ""))
    # OWE closes its preload descriptor as soon as the first frame appears.
    # The renderer keeps the old name. Pair that case with the selected poster
    # and the matching sibling clip, even after the descriptor disappears.
    if re.fullmatch(r"/proc/[0-9]+/fd/[0-9]+", str(path)):
        return clip.is_file()
    try:
        return path.samefile(clip)
    except OSError:
        return False

def play():
    if not theme_name.is_file() or theme_name.read_text().strip() != "swarajya":
        return
    if not clip.is_file() or not poster.is_file():
        return
    deadline = time.monotonic() + 12
    while time.monotonic() < deadline:
        if current.resolve() == poster:
            s = renderer()
            pos = s.get("time_pos", -1)
            if ours(s) and not s.get("paused") and s.get("ready") and 0 <= pos < 4:
                break
        time.sleep(.05)
    else:
        return
    print(f"Following Pratapgad intro at {pos:.3f}s", flush=True)
    player = subprocess.Popen(["/usr/bin/mpv", "--no-config", "--no-terminal", "--no-video",
        "--no-resume-playback", "--audio-display=no", "--volume=82",
        f"--start={pos+.065:.3f}", str(clip)])
    try:
        misses = 0
        while player.poll() is None:
            time.sleep(.18)
            state = renderer()
            misses = 0 if ours(state) and not state.get("paused") else misses+1
            if misses >= 2:
                break
    finally:
        if player.poll() is None:
            player.terminate()
        player.wait(timeout=2)
    print(f"Soundtrack stopped with player status {player.returncode}", flush=True)

if __name__ == "__main__":
    play()
