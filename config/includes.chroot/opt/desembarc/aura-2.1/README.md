# DESEMBARC OS AURA 2.1

Paquete ligero de apariencia para el escritorio XFCE de DESEMBARC OS 2.0 Workstation.

## Aplicación en la sesión Live

1. Descarga este repositorio (o estos dos archivos) dentro de la sesión DESEMBARC OS.
2. Abre una terminal en la carpeta donde estén `install-aura.sh` y `gtk.css`.
3. Ejecuta:

```bash
chmod +x install-aura.sh
./install-aura.sh
```

No necesita sudo, no instala paquetes, no modifica la ISO y no descarga gigabytes.
El script guarda una copia del GTK CSS anterior en `~/.config/DESEMBARC/gtk.css.before-aura`.
Reinicia el panel XFCE y aplica el wallpaper existente si está disponible.

## Alcance

- Tema visual oscuro navy/cian para aplicaciones GTK3 y panel XFCE.
- Panel XFCE existente desplazado a la parte inferior y ampliado.
- Conserva las aplicaciones instaladas y crea accesos directos de ENGINE/MODELER si encuentra sus lanzadores.
- No instala ni simula ChatGPT, Codex o Claude Code. Su disponibilidad depende de paquetes compatibles reales.

## Importante: modo Live

Los cambios se aplican al usuario de la sesión actual. En un Live sin persistencia pueden desaparecer al apagar.
