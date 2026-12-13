# Aplicaciones DESEMBARC GAMES en DESEMBARC OS 2.0

## Aplicaciones propias incluidas en la imagen

- DESEMBARC ENGINE 0.2.2
- DESEMBARC MODELER 0.1.0

El workflow extrae el kit de portabilidad Electron, incorpora los recursos en /opt/desembarc y prepara el runtime Electron para Linux durante la compilación. Los paquetes originales proporcionados eran aplicaciones Electron empaquetadas para Windows; por tanto, la integración Linux es experimental y no equivale a una versión Linux nativa certificada.

## Verificación pendiente en máquina arrancada

La compilación #48 confirmó que ambos directorios, sus dependencias Electron y los accesos directos se integran en el sistema de archivos de la ISO. Eso no demuestra por sí solo que las interfaces y todas sus funciones trabajen correctamente.

Pruebas necesarias:
1. Arrancar la ISO en una máquina virtual con aceleración gráfica cuando esté disponible.
2. Iniciar ENGINE y MODELER desde el menú de aplicaciones.
3. Comprobar diálogos de archivos, rutas Linux y permisos.
4. Crear, guardar y volver a abrir un proyecto y un modelo de prueba.
5. Comprobar WebGL, renderizado, exportación GLB y comunicación entre aplicaciones.
6. Revisar la salida de terminal si alguna dependencia o recurso falla.

## Herramientas de creación complementarias

DESEMBARC MODELER es la aplicación propia de modelado. La imagen añade FreeCAD, OpenSCAD y MeshLab para CAD, diseño paramétrico y tratamiento de mallas; no se instala Blender.

DESEMBARC ENGINE es la herramienta propia para creación de videojuegos. La imagen incluye bibliotecas y SDK de SDL2, OpenGL, Vulkan, Assimp, Bullet, OpenAL y SFML para desarrollo y pruebas de software gráfico.

No se debe declarar una aplicación funcional hasta completar las pruebas en una sesión real de DESEMBARC OS.
