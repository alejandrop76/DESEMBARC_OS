# DESEMBARC OS

**DESEMBARC OS 1.0** is a Debian-based, 64-bit desktop live system. It uses the Linux kernel and the XFCE desktop environment to provide real mouse and keyboard support, movable windows, a file manager, removable-drive access, networking, audio controls, a terminal and desktop applications.

This is a deliberate change from the earlier experimental 32-bit framebuffer kernel. Building a usable desktop operating system requires mature hardware drivers, memory management, filesystems and a graphical stack; DESEMBARC now packages those capabilities on a stable Linux foundation rather than presenting simulated controls as working features.

## Desktop features

- XFCE graphical desktop with real window management.
- Mouse, keyboard and standard PC input through Linux drivers.
- Thunar file manager, folders, file operations and removable-media support.
- Firefox ESR web browser.
- NetworkManager graphical network controls and Wi-Fi support (hardware/firmware dependent).
- Audio controls with PipeWire/WirePlumber and PulseAudio compatibility.
- Terminal, text editor, image viewer and archive manager.
- DESEMBARC branding, dark desktop settings and custom wallpaper.
- Debian Live boot environment; changes made in a normal live session are not guaranteed to persist after reboot.

## Build

The GitHub Actions workflow builds a Debian Live ISO for amd64. It installs the XFCE desktop and selected applications into the live image.

1. Open the **Actions** tab.
2. Select **Build DESEMBARC OS Desktop ISO**.
3. Wait for every build step to finish successfully.
4. Download the artifact **DESEMBARC_OS-1.0-amd64-ISO**.
5. Extract the ISO from the downloaded ZIP.

## Try it safely

Use a virtual machine first (VirtualBox or another x86-64 hypervisor). Allocate at least 4 GB RAM, 2 CPU cores and 25 GB virtual disk space. Enable EFI if the VM firmware requires it. Attach the ISO as a virtual optical disk and boot it.

The ISO is a live desktop image. The presence of the Debian Live installer option depends on the generated image and must be confirmed by testing the resulting ISO; do not assume an installation to disk is available until that test is complete.

## Important status

The earlier hand-written framebuffer kernel remains in the repository as an experimental learning prototype. It is not the kernel used by the Debian desktop ISO build.

The new target is a usable desktop distribution, not a new kernel. Hardware support depends on the Linux kernel and available firmware. Wi-Fi, graphics acceleration and audio can vary by machine. The ISO must pass its GitHub Actions build and then be boot-tested in a VM before calling the release verified.

Do not install an untested image over your main computer's disk. Back up important data and test in a virtual machine first.
