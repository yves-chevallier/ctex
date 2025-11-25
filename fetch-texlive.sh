#!/usr/bin/env bash
set -euo pipefail
#
# Fetch the TeX Live assets (TFM files, hyphenation, plain format sources)
# needed to run the translated TeX binary in this repo. Re-run after a
# package upgrade if paths change.

ROOT="$(cd "$(dirname "$0")" && pwd)"
TFM_CM_DIR="/usr/share/texlive/texmf-dist/fonts/tfm/public/cm"
TFM_MISC_DIR="/usr/share/texlive/texmf-dist/fonts/tfm/public/knuth-lib"
PLAIN_TEX="/usr/share/texlive/texmf-dist/tex/plain/base/plain.tex"
HYPHEN_TEX="/usr/share/texlive/texmf-dist/tex/generic/hyphen/hyphen.tex"

copy_if_exists() {
  local src=$1 dst=$2
  if [ -f "$src" ]; then
    cp -f "$src" "$dst"
    return 0
  fi
  echo "warn: missing $src" >&2
  return 1
}

echo "Copying Computer Modern TFM files..."
if [ -d "$TFM_CM_DIR" ]; then
  cp -f "$TFM_CM_DIR"/*.tfm "$ROOT"/
else
  echo "warn: $TFM_CM_DIR not found" >&2
fi

echo "Copying auxiliary TFM files..."
copy_if_exists "$TFM_MISC_DIR/manfnt.tfm" "$ROOT"/

echo "Copying plain.tex and hyphen.tex..."
copy_if_exists "$PLAIN_TEX" "$ROOT"/plain.tex
copy_if_exists "$HYPHEN_TEX" "$ROOT"/hyphen.tex

echo "Creating TeXfonts:... symlinks expected by this build..."
for tfm in "$ROOT"/*.tfm; do
  [ -f "$tfm" ] || continue
  link="$ROOT/TeXfonts:$(basename "$tfm")"
  # Avoid duplicate "TeXfonts:" prefix if someone already ran the script.
  case "$tfm" in
    */TeXfonts:*) continue ;;
  esac
  if [ -L "$link" ] || [ -f "$link" ]; then
    continue
  fi
  ln -s "$(basename "$tfm")" "$link"
done

echo "Done."
