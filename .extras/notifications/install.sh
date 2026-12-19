#!/usr/bin/env bash
# Run once in an Omarchy 4.6.1 desktop session, after applying Swarajya.
set -euo pipefail
cd "$(dirname "$0")"
id="${USER:-$(id -un)}.notifications"
target="$HOME/.config/omarchy/plugins/$id"
source_dir="${OMARCHY_PATH:?Run inside Omarchy}/shell/plugins/notifications"

if [[ -e $target || -L $target ]]; then
  echo "Keeping existing $target. Review compact.patch manually." >&2
  exit 1
fi
omarchy plugin list --json | jq -e '
  any(.[]; .id == "omarchy.notifications" and .enabled) and
  all(.[]; .clonedFrom != "omarchy.notifications" or (.enabled | not))
' >/dev/null || { echo "Enable the built-in notification service first." >&2; exit 1; }
[[ $(omarchy-shell lock isLocked) == false ]] || { echo "Run while unlocked." >&2; exit 1; }
patch --dry-run -d "$source_dir" -p0 --batch --forward --fuzz=0 < compact.patch
omarchy plugin clone omarchy.notifications
trap 'omarchy plugin enable omarchy.notifications' ERR
patch -d "$target" -p0 --batch --forward --fuzz=0 < compact.patch
omarchy plugin validate "$target"
# This service is kept alive across ordinary plugin reloads.
omarchy restart shell
omarchy-shell notifications probe | jq -e 'any(.surfaces[]; has("compact"))' >/dev/null
