# DESEMBARC AI Tools

Integración opcional de ChatGPT, Claude Code y OpenAI Codex en DESEMBARC OS 2.0.

## Compatibilidad y alcance

- **ChatGPT:** acceso real a https://chatgpt.com mediante Firefox. La aplicación de escritorio Linux de OpenAI está en vista previa para Ubuntu 24.04/26.04, Debian 13 y Fedora 43/44; DESEMBARC OS 2.0 usa Debian 12 Bookworm, por lo que este paquete no fuerza una instalación no soportada.
- **Claude Code:** CLI oficial para Linux, instalada en el perfil del usuario con el instalador nativo oficial de Anthropic.
- **Claude Desktop:** el instalador ofrece instalar opcionalmente la aplicación oficial beta para Linux desde el repositorio apt de Anthropic. Es compatible con Debian 12 o posterior en amd64/arm64. Requiere sudo y descarga adicional. La opción comprueba la huella de la clave del repositorio antes de añadirlo.
- **Codex:** CLI oficial de OpenAI, instalada mediante npm en `~/.local/npm`.

## Instalación

Desde una sesión gráfica de DESEMBARC OS, ejecuta:

```bash
bash /opt/desembarc/ai-tools/install-ai-tools.sh
```

O descarga el script directamente desde el repositorio y ejecútalo con Bash. No requiere sudo para Claude Code CLI ni Codex CLI. Claude Desktop es opcional y sí requiere permisos de administrador.

Los accesos aparecen en el menú de aplicaciones y en `~/Desktop`.

## Primer inicio

- ChatGPT abre Firefox en el sitio oficial.
- Claude Code CLI y Codex solicitan autenticación la primera vez que se usan.
- Claude Desktop solicita iniciar sesión con una cuenta Anthropic.
- No incluyas claves API en scripts, accesos directos ni archivos del repositorio.

## Nota sobre Live

En una sesión Live sin almacenamiento persistente, el software instalado en el directorio del usuario y los paquetes añadidos durante la sesión desaparecen al apagar. El script no modifica la ISO ni instala herramientas de IA durante la compilación.

## Fuentes oficiales

- Claude Code: https://code.claude.com/docs/en/overview
- Claude Desktop para Linux: https://code.claude.com/docs/en/desktop-linux.md
- Codex CLI: https://developers.openai.com/cookbook/examples/codex/using_goals_in_codex
- ChatGPT Linux: https://help.openai.com/en/articles/6825453-chatgpt-release-notes
