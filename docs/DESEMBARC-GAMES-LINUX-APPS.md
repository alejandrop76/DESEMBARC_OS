# Aplicaciones DESEMBARC GAMES en Linux

Objetivo de DESEMBARC OS 2.0:
- DESEMBARC ENGINE 0.2.2
- DESEMBARC MODELER 0.1.0

## Estado real

Los paquetes Windows entregados contienen los recursos de las aplicaciones Electron (HTML, CSS, JavaScript y assets), pero no contienen un paquete Linux listo para ejecutar. Se ha preparado el runtime de Debian (Electron, Node.js, npm y bibliotecas gráficas) en la imagen.

**Las aplicaciones todavía no están incluidas ni verificadas dentro de la ISO.** No se crean accesos directos ficticios.

## Próxima integración

Colocar los directorios de aplicación extraídos y revisados en:
- /opt/desembarc/engine/
- /opt/desembarc/modeler/

Cada directorio debe contener package.json, main.js, preload.js y los recursos web. Después se crearán los lanzadores .desktop y se comprobarán las funciones en una sesión XFCE real.

## Pruebas necesarias

1. Inicio de ambas aplicaciones con Electron para Linux.
2. Apertura y guardado de proyectos/modelos.
3. Diálogos de archivos y rutas Linux.
4. Renderizado WebGL y aceleración gráfica.
5. Exportación GLB y comunicación entre Engine y Modeler.

La compatibilidad no se considera confirmada hasta superar esas pruebas. Mantener copias de seguridad de los proyectos durante las pruebas.
