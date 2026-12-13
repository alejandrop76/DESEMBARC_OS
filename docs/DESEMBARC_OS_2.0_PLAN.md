# DESEMBARC OS 2.0 — Ultimate Workstation

## Product goal

Turn DESEMBARC OS into the practical workstation for DESEMBARC GAMES: game creation, software development, art/audio/video production, collaboration, and AI-assisted work.

## 2.0 workstation baseline

The `workstation.list.chroot` package list adds a broad Debian Bookworm toolchain alongside the existing XFCE desktop:

- Browsers: Chromium and Firefox ESR.
- Development: Git LFS, compiler/build tools, C/C++, Python, Node.js, Java, Go, Rust, debuggers and diagnostics.
- Game and creative work: Blender, GIMP, Inkscape, Krita, Kdenlive, Audacity, OBS Studio and FFmpeg.
- Flatpak support for applications distributed outside the Debian archive.

## AI services and browser apps

ChatGPT and Claude should be available as web apps through Chromium/Firefox, with optional installable browser app shortcuts. Do not claim that official native Linux desktop apps are bundled unless the vendors publish and support them for Linux. Keep credentials and API keys out of the ISO.

Google Chrome is a separate proprietary browser and requires its official vendor repository/package and signing-key handling. Chromium is the reproducible open-source browser included in the initial 2.0 baseline.

## Release engineering

- Keep the 1.0 release on `main`; build 2.0 on `release/2.0-workstation`.
- Build a bootable amd64 Debian Live image and validate the ISO structure in CI.
- Record package inventory and ISO checksum as release artifacts.
- Boot-test in a VM before calling the release hardware-verified.

## Size target

28 GB is a stretch target, not a quality metric. Package size depends on architectures, dependencies, caches and bundled assets. Prefer useful tools and optional downloadable bundles over padding the ISO. The initial workstation package set will establish a real baseline; expand it after measuring the resulting image and available CI disk space.

## Not promised until tested

- Universal compatibility with every Windows/macOS application.
- Hardware support for every GPU, Wi-Fi adapter or audio device.
- Official native ChatGPT/Claude Linux desktop clients.
- A complete Unreal/Unity engine installation; those require separate vendor downloads, licensing and substantial storage.
