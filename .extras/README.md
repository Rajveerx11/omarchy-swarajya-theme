# Optional desktop details

The standard theme works without these steps. Omarchy 4.6.1 keeps extra integrations separate from Git-installed theme colors. These examples assume the normal installation path. Run commands from a terminal in your graphical session. Review each file before enabling it.

## Compact notifications

On Omarchy 4.6.1, the notification service controls card size and stacking. With Swarajya active, run the [installer](notifications/install.sh) once from an unlocked session. It checks the [patch](notifications/compact.patch), clones the built-in service into your user plugins, validates it and restarts the shell. It leaves an existing clone alone. Finish any pending notification actions before restarting.

```bash
bash ~/.config/omarchy/themes/swarajya/.extras/notifications/install.sh
```

Short alerts fit their text. Longer ones show up to two title lines, two body lines and one row of actions. Hover to reveal more text and actions. Scroll over the stack or press **Super + Ctrl + comma** and use the arrow keys to reach older cards. A gold strip shows the scroll position. The stack uses up to 34% of the available height at rest and 55% while open. Normal timeouts, critical alerts and Do Not Disturb follow Omarchy's rules.

Switching themes turns off compact sizing. The local copy stays enabled and does not automatically receive Omarchy fixes. After an update, check compatibility with `node .extras/notifications/test.mjs` from the theme directory. To restore the packaged service, run the following while unlocked.

```bash
omarchy plugin enable omarchy.notifications
omarchy restart shell
```

To rebuild from an updated Omarchy version, first restore the packaged service. If you have no local edits to keep, remove the old copy with `omarchy plugin remove "$USER.notifications"` and run the installer again.

## Hear the login drums

To listen once with no setup, use mpv.

```bash
mpv --fs ~/.config/omarchy/themes/swarajya/backgrounds/intros/Pratapgad.mp4
```

For automatic audio at login, the [helper](audio/play-intro.py) needs Python 3, mpv, OWE and a systemd user session. It follows the muted intro on the Pratapgad wallpaper, plays once, and exits. Skip this if your renderer already plays sound or if you have a separate intro audio service.

```bash
cd ~/.config/omarchy/themes/swarajya/.extras/audio
install -Dm644 play-intro.py ~/.local/lib/swarajya/play-intro.py
install -Dm644 swarajya-intro.service ~/.config/systemd/user/swarajya-intro.service
systemctl --user daemon-reload
systemctl --user enable swarajya-intro.service
```

Remove the helper with the following commands.

```bash
systemctl --user disable --now swarajya-intro.service
rm -f ~/.config/systemd/user/swarajya-intro.service ~/.local/lib/swarajya/play-intro.py
systemctl --user daemon-reload
```

## Ghostty watermark

Add these lines to `~/.config/ghostty/config`, using the **absolute path** to [terminal.png](terminal.png) on your machine. Run `realpath ~/.config/omarchy/themes/swarajya/.extras/terminal.png` to get it. This manual override persists across themes. Remove the five lines to undo.

```ini
background-image = /absolute/path/to/terminal.png
background-image-position = bottom-right
background-image-fit = none
background-image-opacity = 0.115
background-image-repeat = false
```

## Night screensaver

Run this on demand with Quickshell and Qt Multimedia. Move the mouse or press a key to dismiss it. This visual overlay does not lock the session or change your idle settings. No removal step is needed.

```bash
qs --no-duplicate -p ~/.config/omarchy/themes/swarajya/.extras/night/screensaver.qml
```

## Saffron flag button

The [widget](swarajya.flag/) opens the menu on left-click and a terminal on right-click. Add it beside your existing menu button, then use the bar's context menu to remove the old button if desired.

```bash
mkdir -p ~/.config/omarchy/plugins
cp -rT --no-clobber ~/.config/omarchy/themes/swarajya/.extras/swarajya.flag ~/.config/omarchy/plugins/swarajya.flag
omarchy plugin validate ~/.config/omarchy/plugins/swarajya.flag
omarchy-shell shell rescanPlugins
omarchy bar put swarajya.flag left --index 0
```

These commands restore the original button and remove the flag.

```bash
omarchy bar put omarchy.menu left --index 0
omarchy plugin remove swarajya.flag
```

## Lock view for Omarchy 4.6.1

This is an advanced, version-specific customization. The standard install only changes the lock palette. The [view patch](lock/view.patch) adds a decorative layer to an Omarchy clone. It does not supply an authentication service, change PAM or touch disk unlock. A clone needs review after Omarchy updates.

Use an unlocked session. If you already have a custom lock plugin, review the patch manually instead of replacing your work. The following block checks compatibility before creating a fresh clone. It uses `patch` and Omarchy's plugin tools.

```bash
(
  set -eu
  cd ~/.config/omarchy/themes/swarajya
  target="$HOME/.config/omarchy/plugins/$USER.lock"
  test ! -e "$target" || { echo "Existing lock clone found"; exit 1; }
  test "$(omarchy-shell lock isLocked)" = false
  patch --dry-run --batch --forward --fuzz=0 "$OMARCHY_PATH/shell/plugins/lock/LockView.qml" < .extras/lock/view.patch
  omarchy plugin clone omarchy.lock
  trap 'omarchy plugin enable omarchy.lock' ERR
  cp .extras/lock/{Court.qml,crest.png,lock.png} .studio/fonts/{TiroDevanagariMarathi-Regular.ttf,OFL.txt} "$target/"
  patch --batch --forward --fuzz=0 "$target/LockView.qml" < .extras/lock/view.patch
  omarchy plugin validate "$target"
  omarchy restart shell
)
```

Preview with `omarchy-shell lock preview` and click to dismiss. To revert, run `omarchy plugin enable omarchy.lock` while unlocked. Remove your copy with `omarchy plugin remove "$USER.lock"` if you no longer need it.
