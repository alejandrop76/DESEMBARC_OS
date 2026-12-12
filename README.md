# DESEMBARC OS

Primer prototipo arrancable de DESEMBARC OS: un kernel freestanding x86 de 32 bits que arranca mediante GRUB/Multiboot2 y muestra una pantalla de bienvenida.

## Obtener la ISO

1. Abre la pestaña **Actions** de este repositorio.
2. Entra en **Build DESEMBARC OS ISO**.
3. Espera a que termine el trabajo con marca verde.
4. En la parte inferior de la ejecución, descarga el artefacto **DESEMBARC_OS-ISO**.
5. Dentro encontrarás `DESEMBARC_OS.iso`.

También se genera automáticamente al hacer push a la rama `main`.

## Probar

Puedes arrancar la ISO en QEMU o en una máquina virtual. Es un prototipo inicial: todavía no incluye escritorio, controladores, red, sonido ni sistema de archivos propio. No lo instales sobre un disco con datos importantes.
