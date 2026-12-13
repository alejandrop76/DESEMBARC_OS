# DESEMBARC AI Tools

Integración opcional de ChatGPT, Claude Code y OpenAI Codex en DESEMBARC OS 2.0.

## Compatibilidad y alcance

- **ChatGPT:** acceso real a https://chatgpt.com mediante Firefox. La aplicación de escritorio Linux de OpenAI está en vista previa para Debian 13, Ubuntu 24.04/26.04 y Fedora 43/44; DESEMBARC OS 2.0 usa Debian 12 Bookworm, por lo que este paquete no fuerza una instalación no soportada.
- **Claude Code:** CLI oficial para Linux, instalada en el perfil del usuario con el instalador nativo oficial de Anthropic.
- **Codex:** CLI oficial de OpenAI, instalada mediante npm en `~/.local/npm`.

## Instalación

Desde una sesión gráfica de DESEMBARC OS, descarga este repositorio y ejecuta:

```bash
bash install-ai-tools.sh
```

O descarga el script directamente y ejecútalo desde Firefox. No requiere sudo para las instalaciones de usuario.

Los accesos aparecen en el menú de aplicaciones y en `~/Desktop`.

## Primer inicio

- ChatGPT abre Firefox en el sitio oficial.
- Claude Code y Codex solicitan autenticación la primera vez que se usan.
- No incluyas claves API en scripts, accesos directos ni archivos del repositorio.

## Nota sobre Live

En una sesión Live sin almacenamiento persistente, el software instalado en el directorio del usuario desaparece al apagar. El script no modifica la ISO ni instala paquetes de sistema.

## Fuentes oficiales

- Claude Code: https://code.claude.com/docs/en/overview
- Codex CLI: https://developers.openai.com/cookbook/examples/codex/using_goals_in_codex
- ChatGPT Linux: https://help.openai.com/en/articles/6825453-chatgpt-release-notes
