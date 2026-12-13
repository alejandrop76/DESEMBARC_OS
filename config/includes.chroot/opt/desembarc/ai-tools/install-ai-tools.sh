#!/usr/bin/env bash
set -Eeuo pipefail

APP_DIR="$HOME/.local/share/desembarc-ai"
BIN_DIR="$HOME/.local/bin"
APP_LAUNCHERS="$HOME/.local/share/applications"
DESKTOP_DIR="$HOME/Desktop"
NPM_PREFIX="$HOME/.local/npm"

mkdir -p "$APP_DIR" "$BIN_DIR" "$APP_LAUNCHERS" "$DESKTOP_DIR" "$NPM_PREFIX"
export PATH="$BIN_DIR:$NPM_PREFIX/bin:$PATH"

say() { printf '\n[DESEMBARC AI] %s\n' "$*"; }
have() { command -v "$1" >/dev/null 2>&1; }

if ! have curl; then
  say "Falta curl. No puedo instalar las herramientas sin él."
  exit 1
fi

if ! have npm; then
  say "No encuentro npm. Instala Node.js y npm desde los paquetes de Debian y vuelve a ejecutar este instalador."
  exit 1
fi

say "Instalando Claude Code en el usuario actual (sin sudo)..."
curl -fsSL https://claude.ai/install.sh -o "$APP_DIR/install-claude.sh"
bash "$APP_DIR/install-claude.sh"
rm -f "$APP_DIR/install-claude.sh"

if [ -t 0 ]; then
  printf '\\n'
  read -r -p "¿Instalar también Claude Desktop beta (requiere sudo y descarga adicional)? [s/N] " install_claude_desktop
  case "$install_claude_desktop" in
    s|S|si|SI|sí|Sí)
      if ! have sudo; then
        say "No hay sudo disponible; se mantiene Claude Code CLI."
      else
        say "Preparando el repositorio oficial de Claude Desktop..."
        sudo apt-get update
        sudo apt-get install -y curl gnupg
        sudo install -d -m 0755 /usr/share/keyrings
        sudo curl -fsSLo /usr/share/keyrings/claude-desktop-archive-keyring.asc https://downloads.claude.ai/claude-desktop/key.asc
        fingerprint="$(gpg --show-keys --with-colons /usr/share/keyrings/claude-desktop-archive-keyring.asc | awk -F: '$1=="fpr" {print $10; exit}')"
        if [ "$fingerprint" != "31DDDE24DDFAB679F42D7BD2BAA929FF1A7ECACE" ]; then
          say "La huella de la clave no coincide. Se cancela la instalación de Claude Desktop."
          exit 1
        fi
        echo "deb [arch=amd64,arm64 signed-by=/usr/share/keyrings/claude-desktop-archive-keyring.asc] https://downloads.claude.ai/claude-desktop/apt/stable stable main" | sudo tee /etc/apt/sources.list.d/claude-desktop.list >/dev/null
        sudo apt-get update
        sudo apt-get install -y claude-desktop
      fi
      ;;
    *)
      say "Se omite Claude Desktop; Claude Code CLI sí queda instalado."
      ;;
  esac
fi

say "Instalando Codex CLI en el espacio npm del usuario..."
npm config set prefix "$NPM_PREFIX"
npm install --global @openai/codex@latest

cat > "$BIN_DIR/desembarc-chatgpt" <<'LAUNCH'
#!/usr/bin/env bash
if command -v firefox-esr >/dev/null 2>&1; then
  exec firefox-esr --new-window https://chatgpt.com
elif command -v firefox >/dev/null 2>&1; then
  exec firefox --new-window https://chatgpt.com
else
  exec xdg-open https://chatgpt.com
fi
LAUNCH

cat > "$BIN_DIR/desembarc-claude-code" <<'LAUNCH'
#!/usr/bin/env bash
export PATH="$HOME/.local/bin:$HOME/.local/npm/bin:$PATH"
cd "$HOME"
exec claude
LAUNCH

cat > "$BIN_DIR/desembarc-codex" <<'LAUNCH'
#!/usr/bin/env bash
export PATH="$HOME/.local/bin:$HOME/.local/npm/bin:$PATH"
cd "$HOME"
exec codex
LAUNCH

chmod 0755 "$BIN_DIR/desembarc-chatgpt" "$BIN_DIR/desembarc-claude-code" "$BIN_DIR/desembarc-codex"

make_entry() {
  local id="$1" name="$2" comment="$3" command_path="$4" terminal="$5" icon="$6"
  cat > "$APP_LAUNCHERS/$id.desktop" <<EOF
[Desktop Entry]
Version=1.0
Type=Application
Name=$name
Comment=$comment
Exec=$command_path
Icon=$icon
Terminal=$terminal
Categories=Development;Utility;
StartupNotify=true
EOF
  chmod 0755 "$APP_LAUNCHERS/$id.desktop"
  cp "$APP_LAUNCHERS/$id.desktop" "$DESKTOP_DIR/$id.desktop"
  chmod 0755 "$DESKTOP_DIR/$id.desktop"
}

make_entry "desembarc-chatgpt" "ChatGPT" "Abrir ChatGPT en Firefox" "$BIN_DIR/desembarc-chatgpt" "false" "web-browser"
make_entry "desembarc-claude-code" "Claude Code" "Agente de programación de Anthropic" "xfce4-terminal --title=Claude\ Code --command=$BIN_DIR/desembarc-claude-code" "false" "utilities-terminal"
make_entry "desembarc-codex" "OpenAI Codex" "Agente de programación de OpenAI" "xfce4-terminal --title=OpenAI\ Codex --command=$BIN_DIR/desembarc-codex" "false" "utilities-terminal"

say "Comprobando instalaciones..."
if command -v claude >/dev/null 2>&1; then claude --version || true; else say "Claude Code no aparece en PATH; abre una terminal nueva y revisa ~/.local/bin."; fi
if command -v codex >/dev/null 2>&1; then codex --version || true; else say "Codex no aparece en PATH; abre una terminal nueva y revisa ~/.local/npm/bin."; fi

cat <<'EOF'

DESEMBARC AI: accesos creados en el menú y en el Escritorio.

- ChatGPT abre la web oficial en Firefox.
- Claude Code y Codex abren sus agentes de terminal.
- La primera vez, cada herramienta puede pedir iniciar sesión.

IMPORTANTE:
- Este instalador no guarda contraseñas ni claves API.
- No instala una app ChatGPT Linux nativa: la vista previa oficial requiere Debian 13;
  DESEMBARC OS 2.0 está basado en Debian 12 Bookworm.
- En una sesión Live sin persistencia, las instalaciones se pierden al apagar.
- Las descargas de las herramientas se hacen ahora, no se añaden a la ISO de 10 GB.

Para verificar después:
  claude --version
  codex --version
EOF
