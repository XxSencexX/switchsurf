# SwitchSurf

SwitchSurf is a small open-source homebrew launcher for the Nintendo Switch's built-in web applet. It asks for an HTTP or HTTPS address, then hands that address to the system browser.

## Scope and compatibility

- Target: original Nintendo Switch running a compatible homebrew environment.
- Switch 2 is not supported by this project.
- The app does not install custom firmware, patch system software, defeat protections, or provide game content.
- The system web applet may require Application mode. Launching from the Homebrew Menu's applet mode may fail.
- Compatibility depends on the console's firmware and homebrew environment. libnx documents the applet interface; Atmosphère compatibility with the web applet can vary by firmware.

SwitchSurf delegates page rendering and navigation to Nintendo's system web applet. It is not a standalone browser engine and does not bundle a browser, certificates, or system files.

## Build

Install devkitPro with the Nintendo Switch development packages, including devkitA64, libnx, and switch-tools. Then run `make` in an MSYS2 or devkitPro shell. The resulting homebrew application is `switchsurf.nro`.

No console exploit or firmware image is included or required by the build.

## Install

Copy `switchsurf.nro` to the `switch/` folder on an SD card prepared for a compatible homebrew setup. Follow the setup documentation for that environment and use an application-mode launch when required by the system browser applet. SwitchSurf does not configure or alter the console.

## Controls

- **A**: Enter and open an address.
- **+**: Exit.

The web applet provides its own navigation controls. Addresses without a scheme are opened with HTTPS.

## License

MIT. See [LICENSE](LICENSE).

## References

- [libnx web applet API](https://switchbrew.github.io/libnx/web_8h.html)
- [devkitPro Nintendo Switch getting started](https://switchbrew.org/wiki/Setting_up_Development_Environment)

