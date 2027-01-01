# Windows 10 style for Qt / KDE

A real `QStyle` plugin (`windows10`, with a dark variant `windows10dark`) that draws Qt Widgets
the way Windows 10 draws classic Win32 controls: flat 1px-bordered buttons with blue hover and
pressed states, 13px check boxes and radio buttons, 17px scroll bars with a grey thumb,
accent-blue sliders, white menu bar and grey popup menus, flat tabs, Explorer-style tree arrows
and list selection, white-body / grey-strip message boxes, 75x23 default button size, Windows
button order, mnemonics hidden until Alt, and dotted focus rectangles only after keyboard
navigation.

Builds against **Qt 6** (Plasma 6) and **Qt 5.15** (Plasma 5). Prebuilt binaries are available for
Qt 6.

![Windows 10 style settings window with a dark preview](docs/screenshots/settings-app.png)

## Install (prebuilt, no build tools needed)

Install with:

```sh
curl -fsSL https://raw.githubusercontent.com/butter-fly04/win10style/main/install.sh | sh
```

Prebuilt x86_64 binaries are published in
[GitHub Releases](https://github.com/butter-fly04/win10style/releases/latest) for:

| Distribution | Target |
| --- | --- |
| Fedora 44 | `fedora44` |
| Debian 13 (Trixie) | `debian13` |
| Ubuntu 26.04 LTS | `ubuntu2604` |
| Arch Linux | `arch` |
| openSUSE Tumbleweed | `opensuse-tumbleweed` |



The installer:

- detects the distribution and the installed Qt 6 minor version;
- downloads the matching archive from the latest release, falling back to the target's generic
  build if no archive matches the Qt minor version, and verifies it against the release
  `SHA256SUMS`;
- asks for administrator rights via `sudo` (or `pkexec`) and installs the plugin, settings app,
  desktop entry and colour schemes under `/usr`.

To install a specific release:

```sh
curl -fsSL https://raw.githubusercontent.com/butter-fly04/win10style/main/install.sh | WIN10STYLE_VERSION=v0.2.0 sh
```

To uninstall later:

```sh
curl -fsSL https://raw.githubusercontent.com/butter-fly04/win10style/main/install.sh | sh -s -- --uninstall
```

Your `~/.config/win10style/win10style.conf` is left in place.

Restart applications (or log out and back in) after installing or changing the style.

## Use it

- **KDE Plasma:** System Settings -> Appearance -> Application Style -> **Windows10** (light) or
  **Windows10dark** (dark), then Colors -> **Windows 10** or **Windows 10 Dark**. The installed
  colour schemes match the style's palette.
- **One application:** `myapp -style windows10` or `QT_STYLE_OVERRIDE=windows10 myapp`
  (use `windows10dark` for the dark variant).
- **Settings app:** run `win10style-settings` from your application menu or terminal for a live
  preview of padding and font options.
- **Font:** the desktop's font and size are used by default; change them in KDE System Settings as
  usual. To force the Windows look instead, set `mode=win10` under `[Font]` in the config file
  (Segoe UI if installed, otherwise Selawik / Open Sans / Noto Sans / DejaVu Sans, at `size`
  points).

## Colours

On KDE the style follows your colour scheme and accent colour. With the **Windows 10** or
**Windows 10 Dark** scheme you get the original Windows colours, and changing the accent in
System Settings recolours the widgets. To override, in `win10style.conf`:

    [Colors]
    accent="#8764B8"    ; this style only
    source=windows      ; ignore KDE colours

## Settings, presets and config

Run `win10style-settings` to edit options with a live preview, or edit
`~/.config/win10style/win10style.conf` by hand. `$WIN10STYLE_CONFIG` overrides the path; see
[`docs/win10style.conf.example`](docs/win10style.conf.example) for every key and its default.
Applications read the config when they start, so restart them after saving.

The settings tool includes two built-in presets:

- **Windows 10** - the stock defaults, also used by **Reset to defaults**;
- **Comfortable** - larger, roomier controls with extra spacing.

Selecting a preset fills the fields and updates the preview; click **Save** to write it. If the
current values match neither preset, the dropdown shows a read-only **Custom** entry.

Padding values are logical pixels per side and scale with display scaling:

- `[Padding] all` - extra pixels added to every control padding at once
- buttons, check/radio, edit, combo, spin, tabs, menus, menu bar, headers, list rows, tool buttons
- `[Layout]` window margin and spacing between controls

## "It looks small" at 125-150% scaling

Control sizes are logical pixels, so they scale together with Qt's scale factor, and text uses
your system font. If you want bigger controls without changing the scale, raise `[Padding] all` or
the individual values.

If everything is still too small, Qt may be rounding 130% down to 100%: start the app with
`QT_SCALE_FACTOR_ROUNDING_POLICY=PassThrough` (put it in
`~/.config/plasma-workspace/env/*.sh` to make it permanent).

## Build from source

Install the build dependencies for your distribution:

- **Fedora:** `sudo dnf install git cmake ninja-build gcc-c++ qt6-qtbase-devel`
- **Debian / Ubuntu:** `sudo apt install git cmake ninja-build g++ qt6-base-dev qt6-qpa-plugins`
- **Arch Linux:** `sudo pacman -S git cmake ninja gcc qt6-base`
- **openSUSE Tumbleweed:** `sudo zypper install git cmake ninja gcc-c++ qt6-base-devel`

Build, test and install Qt 6:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
QT_QPA_PLATFORM=offscreen ./build/behavior
sudo cmake --install build
```

For Qt 5.15, configure with `-DUSE_QT5=ON` (and install `qtbase5-dev` or your distribution's Qt 5
development package):

```sh
cmake -S . -B build5 -G Ninja -DUSE_QT5=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build5
sudo cmake --install build5
```

To install without root, copy the plugin and add the local plugin directory to your session
environment:

```sh
install -Dm755 build/styles/windows10.so ~/.local/lib/qt6/plugins/styles/windows10.so
export QT_PLUGIN_PATH="$HOME/.local/lib/qt6/plugins${QT_PLUGIN_PATH:+:$QT_PLUGIN_PATH}"
```

## Releases and prebuilt builds

The [release workflow](.github/workflows/release.yml) builds and tests the plugin in containers
for each supported distribution on every `v*` tag. Each build publishes:

- `win10style-<target>-qt<major>.<minor>.tar.gz` - the exact distro/Qt build;
- `win10style-<target>.tar.gz` - a generic per-distro copy used as a fallback when a rolling
  distribution has moved to a newer Qt minor version;
- `SHA256SUMS` - checksums for all release archives.

The archives contain a staged `usr/` tree and can also be unpacked manually with
`sudo tar -xzf <archive> -C /`.

## Tests

```sh
QT_QPA_PLATFORM=offscreen ./build/behavior     # 98 checks: states, geometry, events, DPI, plugin load
QT_QPA_PLATFORM=offscreen QT_SCALE_FACTOR=1.25 ./build/gallery out/   # PNG gallery of every widget
```

`docs/screenshots/` holds rendered galleries at 100% and 200%, plus the settings app screenshot.

## Tuning to a real Windows 10 machine

All colours live in `src/win10common.h` (`Win10::Col`); all metrics live in
`Style::pixelMetric` / `sizeFromContents` / `subControlRect`. If you compare against a real
Windows 10 screenshot and spot a difference, it is a one-line change.

## Known limits

- **QML / Kirigami UI** (for example many System Settings pages) is drawn by Qt Quick Controls,
  not by a `QStyle`. Simple controls reuse the style, but drop-down popups and other controls
  drawn in QML by KDE's `org.kde.desktop` style cannot be restyled from here.
- Colours and metrics were reproduced from knowledge of the Windows 10 theme, not sampled from a
  live Windows install; a few values (scrollbar thumb colours, 17px scrollbar, dialog spacing)
  were verified against public sources. Expect small deviations.
- Window title bars and borders are drawn by KWin, not by the style. The plugin provides light and
  dark style keys plus matching colour schemes, but KDE window decorations are separate.
- No Windows 10 hover fade animations.
- Prebuilt binaries are x86_64 and Qt 6 only. Other architectures and Qt 5 need a source build.

## License

Copyright (C) 2026 win10style.

GPL-2.0-or-later. See [LICENSE](LICENSE).

This project is not affiliated with Microsoft or the KDE project.
