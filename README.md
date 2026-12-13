# DESEMBARC OS 2.0 Workstation

DESEMBARC OS 2.0 is a 64-bit Debian Bookworm live workstation prepared for DESEMBARC GAMES software, game, creative and business workflows.

## Included platform

- Debian Bookworm amd64 with XFCE, GRUB BIOS/UEFI and Debian Live.
- Firefox ESR and Chromium.
- DESEMBARC ENGINE 0.2.2 and DESEMBARC MODELER 0.1.0 (experimental Electron/Linux packaging; see the app verification notes below).
- Development toolchains: C/C++, Python scientific and web packages, Node.js, Java, Go, Rust, debugging and build tools.
- Graphics/game development libraries: SDL2, OpenGL, Vulkan, Assimp, Bullet, OpenAL and SFML.
- Creative applications: GIMP, Inkscape, Krita, Kdenlive, Audacity, OBS Studio, Darktable, RawTherapee, Scribus, FreeCAD, OpenSCAD and MeshLab.
- Office and technical publishing: LibreOffice and TeX Live.
- Infrastructure: Docker, Podman, QEMU/KVM tooling, PostgreSQL, MariaDB, Redis, Apache, Nginx and PHP.
- Network, backup, remote access and system administration tools.

## Build

GitHub Actions builds the amd64 hybrid ISO from the release/2.0-workstation branch. Package lists are maintained in config/package-lists/. The build validates the ISO filesystem and boot metadata and uploads the ISO as an Actions artifact.

## Testing status

A successful ISO build proves that the image was assembled and passed the workflow's structural checks. It does not replace boot testing on virtual or physical hardware. DESEMBARC ENGINE and MODELER are experimental Electron repackagings of Windows application resources; their launch, rendering, file operations and project workflows must be tested in a live Linux session before they can be called verified.

## Size target

The long-term target is approximately 28 GB only if that size is justified by useful installed applications, SDKs, documentation and licensed creative resources. The project does not use padding files or dummy data to inflate the ISO. Actual ISO size is reported after each successful build.

## Safe testing

Test the ISO in a virtual machine first. Do not overwrite a primary computer's disk with an untested image. Back up important files before installing any operating system.
