# DESEMBARC OS

**DESEMBARC OS 0.5** es un prototipo arrancable de sistema operativo independiente para x86 de 32 bits. Arranca mediante GRUB/Multiboot2 y dibuja una interfaz gráfica directamente en el framebuffer, sin Linux ni Windows debajo.

## Novedades de 0.4

- Escritorio gráfico dividido en navegación y área de trabajo.
- Cinco secciones navegables desde el teclado.
- Controlador PS/2 de ratón en modo sondeo: cursor gráfico y clic en la barra lateral para cambiar de sección.
- Consola local con comandos de demostración.
- Información de arranque, vídeo y entrada.
- Comprobaciones de compilación más estrictas: el kernel debe compilar sin warnings.
- Verificación de que la ISO contiene los ficheros de arranque.

## Controles

- Teclas **1–5**: Overview, Applications, Files, Settings y Terminal.
- **Esc**: volver a Overview.
- Ratón PS/2: mueve el cursor y haz clic en las secciones de la barra lateral.
- En Terminal: escribe un comando y pulsa Enter.
- Comandos disponibles: `HELP`, `ABOUT`, `VERSION`, `STATUS` y `CLEAR`.

## Obtener la ISO

1. Abre la pestaña **Actions** de este repositorio.
2. Entra en la ejecución más reciente de **Build DESEMBARC OS ISO**.
3. Espera a que el trabajo termine en verde.
4. Descarga el artefacto **DESEMBARC_OS-ISO**.
5. Extrae `DESEMBARC_OS.iso` del ZIP.

## Probar en una máquina virtual

Crea una máquina virtual x86 de 32 bits, asigna al menos 128 MB de RAM y arranca desde la ISO. Usa un adaptador gráfico estándar y habilita la captura del teclado dentro de la ventana de la VM.

## Estado real del proyecto

Esto sigue siendo un **prototipo experimental**, no un reemplazo de Windows todavía. La navegación por teclado y ratón y la consola son funcionales; el apartado de archivos es un mapa ilustrativo del repositorio, y los paneles de aplicaciones son marcadores de funciones futuras. Todavía faltan, entre otras cosas:

- Sistema de archivos real y almacenamiento persistente (el panel Files aún es demostrativo).
- Gestor de memoria y procesos.
- Controladores completos, ratón, USB, audio y red.
- Ventanas, compositor, aplicaciones instalables y seguridad.
- Gestión de energía y compatibilidad amplia con hardware.

No lo instales en un disco físico ni lo uses con datos importantes. Pruébalo primero en una máquina virtual y conserva instantáneas.
