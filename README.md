# Swarajya · स्वराज्य

A dark [Omarchy](https://omarchy.org/) theme inspired by Chhatrapati Shivaji Maharaj and the Sahyadri mountains. The saffron flag above Pratapgad moves in the wind. The Rajmudra settles into the center of the desktop above **जगदंब**.

[![Swarajya running on Omarchy with the Pratapgad wallpaper, sunset, fort and Rajmudra](preview.png)](preview.png)

[Watch the 21-second showcase](https://github.com/Rajveerx11/omarchy-swarajya-theme/releases/download/v1.0.0/Swarajya.mp4) · [Download the 4K still](https://github.com/Rajveerx11/omarchy-swarajya-theme/releases/download/v1.0.0/Pratapgad-4K.png) · [Customize the artwork](.studio/README.md)

## Install

Tested on Omarchy 4.6.1 with Hyprland. Back up local edits if you already have a theme named `swarajya`. Omarchy replaces that folder during installation.

```bash
omarchy theme install https://github.com/Rajveerx11/omarchy-swarajya-theme.git
```

The installer applies Swarajya. You get the palette, gold window borders, shell styling, and two wallpapers. Omarchy generates the terminal colors from the palette. Installation leaves your bar layout, keybindings, services and idle timers alone.

For smaller alerts, enable [compact notifications](.extras/README.md#compact-notifications). The theme sets spacing and borders. The optional Omarchy plugin limits the stack to 34% of the available height and lets you scroll through a burst on hover.

- **Pratapgad** opens with a nine-second tribute, then plays a silent twelve-second loop at 1080p and 48 fps. The encounter with Afzal Khan is a still painting. Omarchy plays the intro muted by default.
- **Sahyadri** is a still landscape without the seal or lettering. Select it in **Appearance → Background** or run `omarchy theme bg next`.

If you see a still instead of the intro, select Pratapgad, check that animations are enabled and run `omarchy theme bg intro enable`. The loop needs Omarchy's video wallpaper renderer. The still works without it.

## Screenshots

These are captures from a running Omarchy desktop at 1920 × 1080. Select any image to see it at full size.

| Sahyadri wallpaper | Appearance menu |
| --- | --- |
| [![Unobstructed fort and sunset over the mountains](.github/screenshots/landscape.webp)](.github/screenshots/landscape.webp) | [![Gold selection and dark glass in the Omarchy Appearance menu](.github/screenshots/appearance.webp)](.github/screenshots/appearance.webp) |

### Optional details

The Ghostty watermark, custom session lock view and animated screensaver below are **opt-in**. [See setup and removal instructions](.extras/README.md) for these, the saffron menu button and synchronized login drums.

[![Ghostty with the Swarajya color palette, gold window border and optional Rajmudra watermark](.github/screenshots/ghostty.webp)](.github/screenshots/ghostty.webp)

| Session lock preview | Night screensaver |
| --- | --- |
| [![Omarchy lock preview with the gold seal and a Devanagari clock](.github/screenshots/lock.webp)](.github/screenshots/lock.webp) | [![The Rajmudra and जगदंब on a dark field of embers](.github/screenshots/saver.webp)](.github/screenshots/saver.webp) |

## Make it yours

Fork the repo and edit [colors.toml](colors.toml) or the `shell.*.toml` files. The [rendering sources](.studio/README.md) include the landscape, painting, flag motion, wordmark and synthesized score. Keep the filenames of the intro, loop and poster in sync so Omarchy can pair them.

| Saffron | Gold | Bronze | Charcoal | Ivory |
| --- | --- | --- | --- | --- |
| `#FF7715` | `#D8B779` | `#A4814D` | `#101011` | `#F2D69B` |

## Update or remove

To update just this theme, pull the latest version and reapply it. Reapplying an active theme can cycle to its next wallpaper.

```bash
git -C "$HOME/.config/omarchy/themes/swarajya" pull --ff-only
omarchy theme set Swarajya
```

To remove it, undo any [optional extras](.extras/README.md) first, switch to another installed theme, then remove Swarajya. This example uses Tokyo Night.

```bash
omarchy theme set "Tokyo Night"
omarchy theme remove Swarajya
```

## Credits and license

Created by [Rajveerx11](https://github.com/Rajveerx11). The theme builds on Kurogane and Omarchy. Original work is available under the [MIT License](LICENSE). Keep the copyright and permission notices with your copies. See [credits and third-party terms](.github/CREDITS.md) for the historical references, font and Omarchy components.
