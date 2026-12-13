#!/usr/bin/env bash
set -euo pipefail

# DESEMBARC OS AURA 2.1 — live XFCE appearance pack
# Safe to run as the logged-in desktop user; no ISO rebuild or root access required.

ROOT="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
WALLPAPER="/usr/share/backgrounds/desembarc/wallpaper.svg"
CONFIG="$HOME/.config"
DESKTOP="$HOME/Desktop"

mkdir -p "$CONFIG/gtk-3.0" "$DESKTOP" "$CONFIG/DESEMBARC"

# Keep a reversible copy of the user's current GTK stylesheet.
if [[ -f "$CONFIG/gtk-3.0/gtk.css" && ! -f "$CONFIG/DESEMBARC/gtk.css.before-aura" ]]; then
  cp "$CONFIG/gtk-3.0/gtk.css" "$CONFIG/DESEMBARC/gtk.css.before-aura"
fi
cp "$ROOT/gtk.css" "$CONFIG/gtk-3.0/gtk.css"

# Apply the DESEMBARC wallpaper to every currently configured XFCE backdrop.
if command -v xfconf-query >/dev/null 2>&1 && [[ -f "$WALLPAPER" ]]; then
  while IFS= read -r property; do
    [[ "$property" == */last-image ]] || continue
    xfconf-query -c xfce4-desktop -p "$property" -s "$WALLPAPER" 2>/dev/null || true
  done < <(xfconf-query -c xfce4-desktop -l 2>/dev/null || true)
fi

# Give the existing XFCE panel a clean, full-width bottom dock.
if command -v xfconf-query >/dev/null 2>&1; then
  panels="$(xfconf-query -c xfce4-panel -p /panels 2>/dev/null || true)"
  panel_id="$(printf '%s\n' "$panels" | grep -oE '[0-9]+' | head -n1 || true)"
  if [[ -n "$panel_id" ]]; then
    xfconf-query -c xfce4-panel -p "/panels/panel-$panel_id/position" -s "p=8" 2>/dev/null || true
    xfconf-query -c xfce4-panel -p "/panels/panel-$panel_id/size" -n -t int -s 44 2>/dev/null || xfconf-query -c xfce4-panel -p "/panels/panel-$panel_id/size" -s 44 2>/dev/null || true
    xfconf-query -c xfce4-panel -p "/panels/panel-$panel_id/length" -n -t int -s 100 2>/dev/null || xfconf-query -c xfce4-panel -p "/panels/panel-$panel_id/length" -s 100 2>/dev/null || true
    xfconf-query -c xfce4-panel -p "/panels/panel-$panel_id/length-adjust" -n -t bool -s false 2>/dev/null || true
    xfconf-query -c xfce4-panel -p "/panels/panel-$panel_id/background-style" -n -t int -s 1 2>/dev/null || true
    xfconf-query -c xfce4-panel -p "/panels/panel-$panel_id/background-rgba" -n -t double -t double -t double -t double -s 0.025 -s 0.055 -s 0.10 -s 0.94 2>/dev/null || true
  fi
fi

# Add launchers for the two DESEMBARC applications when their .desktop files exist.
for app in desembarc-engine desembarc-modeler; do
  for source in "/usr/share/applications/$app.desktop" "$HOME/.local/share/applications/$app.desktop"; do
    if [[ -f "$source" ]]; then
      cp -f "$source" "$DESKTOP/"
      chmod +x "$DESKTOP/$app.desktop" || true
      break
    fi
  done
done

# Refresh XFCE components without logging out.
if command -v xfce4-panel >/dev/null 2>&1; then
  xfce4-panel -r >/dev/null 2>&1 || true
fi
if command -v xfdesktop >/dev/null 2>&1; then
  xfdesktop --reload >/dev/null 2>&1 || true
fi

printf '\nDESEMBARC AURA 2.1 aplicado.\n'
printf 'Si el panel o el tema no cambian al instante, cierra y vuelve a abrir la sesión XFCE.\n'
printf 'Los cambios de una sesión Live pueden perderse al apagar.\n'
