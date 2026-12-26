# Windows 10 (Win32 / comctl32 v6) application style for Qt / KDE

A real `QStyle` plugin (key: `windows10`) that draws Qt widgets the way Windows 10 draws
classic Win32 controls: flat 1px-bordered buttons with the blue hover/pressed states,
13px check boxes / radios, 17px scroll bars with grey thumb, accent-blue trackbar, white
menu bar + grey popup menus, flat tabs, Explorer-style tree arrows and list selection,
white-body / grey-strip message boxes, 75x23 default button size, Win layout button order,
mnemonics hidden until Alt, dotted focus rectangles only after keyboard navigation.

Builds against **Qt 6** (Plasma 6) and **Qt 5.15** (Plasma 5).

## Build & install

    # Qt 6
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build -j
    sudo cmake --install build            # -> <libdir>/qt6/plugins/styles/windows10.so
                                          #    + share/color-schemes/Windows10.colors
    # Qt 5
    cmake -S . -B build5 -DUSE_QT5=ON -DCMAKE_BUILD_TYPE=Release && cmake --build build5 -j
    sudo cmake --install build5

No root: copy `build/styles/windows10.so` to `~/.local/lib/qt6/plugins/styles/` and add
`export QT_PLUGIN_PATH=$HOME/.local/lib/qt6/plugins` to your session environment.

Build deps (Debian/Ubuntu): `cmake g++ qt6-base-dev` (or `qtbase5-dev`).

## Use it

* KDE: System Settings -> Appearance -> Application Style -> **Windows10** (light) or
  **Windows10dark**, then Colors -> **Windows 10** / **Windows 10 Dark** (installed colour schemes;
  the style also carries the same palette). One app: `-style windows10dark`.
* One app: `myapp -style windows10`  or  `QT_STYLE_OVERRIDE=windows10 myapp`
* Font: **the desktop's font and size are used by default** (change them in KDE System Settings as usual).
  To force the Windows look instead, set `mode=win10` under `[Font]` in the config file below (Segoe UI if
  installed, else Selawik / Open Sans / Noto Sans, at `size` points).

## Options: padding and font

Run `win10style-settings` (installed to your PATH and the application menu) for a live preview, or edit
`~/.config/win10style/win10style.conf` by hand (`$WIN10STYLE_CONFIG` overrides the path; see
`docs/win10style.conf.example` for every key and its default). Applications read it at start-up, so restart them.
The settings tool includes two built-in presets: **Windows 10** (the defaults used by Reset to defaults) and
**Comfortable**; choosing one loads its values, and Save writes them to the config.
Padding values are logical pixels per side, so they scale with your display scaling:

* `[Padding] all` - extra px added to every control padding at once
* buttons, check/radio, edit, combo, spin, tabs, menus, menu bar, headers, list rows, tool buttons
* `[Layout]` window margin and spacing between controls

## "It looks small" at 125-150% scaling

Control sizes are logical pixels, so they scale together with Qt's scale factor, and text uses your system
font. If you want bigger controls without changing the scale, raise `[Padding] all` or the individual values.
If everything is still too small, Qt is probably rounding your 130% down to
100% (the default in Qt 5): start the app with
`QT_SCALE_FACTOR_ROUNDING_POLICY=PassThrough` (put it in `~/.config/plasma-workspace/env/*.sh` to make it permanent).

## Tests

    QT_QPA_PLATFORM=offscreen ./build/behavior     # 80 checks: states, geometry, events, DPI, plugin load
    QT_QPA_PLATFORM=offscreen QT_SCALE_FACTOR=1.25 ./build/gallery out/   # PNG gallery of every widget

`docs/screenshots/` holds renders at 100% and 200%.

## Tuning to a real Windows 10 machine

All colours live in `src/win10common.h` (`Win10::Col`), all metrics in
`Style::pixelMetric` / `sizeFromContents` / `subControlRect`. If you compare against a
real Windows 10 screenshot and spot a difference, it is a one-line change.

## Known limits (see also the delivery notes)

* **QML / Kirigami UI** (e.g. many System Settings pages) is drawn by Qt Quick Controls, not by a `QStyle`.
  Its simple controls reuse the style, but things such as the drop-down *popup* are drawn in QML by KDE's
  `org.kde.desktop` style and cannot be restyled from here. Only a separate Qt Quick Controls style could.

* Colours/metrics were reproduced from knowledge of the Win10 theme, not sampled from a
  live Windows install; a few (scrollbar thumb colours, 17px scrollbar, dialog spacing)
  were verified against public sources. Expect small deviations.
* Window title bars/borders are drawn by KWin, not the style. No dark mode.
* No Win10 hover fade animations; QML/Kirigami controls only follow where they delegate to QStyle.
