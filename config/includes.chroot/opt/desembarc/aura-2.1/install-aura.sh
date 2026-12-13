#!/usr/bin/env bash
set -euo pipefail

# DESEMBARC OS AURA 2.1 — self-contained XFCE appearance installer
WALLPAPER="/usr/share/backgrounds/desembarc/wallpaper.svg"
CONFIG="$HOME/.config"
DESKTOP="$HOME/Desktop"
mkdir -p "$CONFIG/gtk-3.0" "$CONFIG/DESEMBARC" "$DESKTOP"

if [[ -f "$CONFIG/gtk-3.0/gtk.css" && ! -f "$CONFIG/DESEMBARC/gtk.css.before-aura" ]]; then
  cp "$CONFIG/gtk-3.0/gtk.css" "$CONFIG/DESEMBARC/gtk.css.before-aura"
fi
cat > "$CONFIG/gtk-3.0/gtk.css" <<'DESEMBARC_AURA_CSS'
@define-color desembarc_bg #081426;
@define-color desembarc_surface #0d2038;
@define-color desembarc_cyan #24d9f2;
@define-color desembarc_text #e8f4ff;
* { -gtk-secondary-caret-color: @desembarc_cyan; outline-color: alpha(@desembarc_cyan, 0.55); }
window, .background { background-color: @desembarc_bg; color: @desembarc_text; }
headerbar, .titlebar { background-image: linear-gradient(to bottom, #102641, #0b1c31); color: @desembarc_text; border-color: #1c3c5a; box-shadow: none; }
button { background-image: linear-gradient(to bottom, #183653, #102943); color: @desembarc_text; border: 1px solid #285273; border-radius: 8px; padding: 6px 12px; }
button:hover { background-image: none; background-color: #17405b; border-color: @desembarc_cyan; }
button:checked, button:active { background-image: none; background-color: #12516a; border-color: @desembarc_cyan; }
entry, textview, spinbutton, combobox, .view { background-color: #071321; color: @desembarc_text; border: 1px solid #24415d; border-radius: 7px; caret-color: @desembarc_cyan; }
selection { background-color: alpha(@desembarc_cyan, 0.35); color: #ffffff; }
menu, .menu, .context-menu, popover { background-color: @desembarc_surface; color: @desembarc_text; border: 1px solid #285273; }
menuitem:hover { background-color: #16415d; color: #ffffff; }
tooltip { background-color: #102943; color: @desembarc_text; border: 1px solid @desembarc_cyan; }
#xfce4-panel, .xfce4-panel { background-color: rgba(6, 16, 30, 0.96); color: @desembarc_text; border-top: 1px solid alpha(@desembarc_cyan, 0.55); }
#xfce4-panel button { background: transparent; border: 0; border-radius: 7px; color: @desembarc_text; }
#xfce4-panel button:hover { background-color: alpha(@desembarc_cyan, 0.16); color: @desembarc_cyan; }
DESEMBARC_AURA_CSS

if command -v xfconf-query >/dev/null 2>&1 && [[ -f "$WALLPAPER" ]]; then
  while IFS= read -r property; do
    [[ "$property" == */last-image ]] || continue
    xfconf-query -c xfce4-desktop -p "$property" -s "$WALLPAPER" 2>/dev/null || true
  done < <(xfconf-query -c xfce4-desktop -l 2>/dev/null || true)
fi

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

for app in desembarc-engine desembarc-modeler; do
  for source in "/usr/share/applications/$app.desktop" "$HOME/.local/share/applications/$app.desktop"; do
    if [[ -f "$source" ]]; then
      cp -f "$source" "$DESKTOP/"
      chmod +x "$DESKTOP/$app.desktop" || true
      break
    fi
  done
done

xfce4-panel -r >/dev/null 2>&1 || true
xfdesktop --reload >/dev/null 2>&1 || true
printf '\nDESEMBARC AURA 2.1 aplicado. Los cambios de una sesión Live pueden perderse al apagar.\n'
