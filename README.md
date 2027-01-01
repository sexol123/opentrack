[<img src="https://github.com/opentrack/opentrack/actions/workflows/cmake.yml/badge.svg">](https://github.com/opentrack/opentrack/actions/workflows/cmake.yml)

# opentrack (Linux / Wayland Custom Fork)

This is a cross-platform fork of [opentrack/opentrack](https://github.com/opentrack/opentrack) (`custom-linux` branch) with a primary focus on modern Linux desktops (KDE Plasma 6 / Wayland) and simulation games such as **Euro Truck Simulator 2** and **American Truck Simulator**, while retaining full Windows and macOS compatibility.

## What's Added in This Fork

- **Wayland Global Shortcuts (`evdev`, Linux-only)**: Passive `/dev/input/event*` listener when running on Wayland (`QGuiApplication::platformName() != "xcb"`), supporting single keys (e.g. `-`, `.`), modifiers, and held shortcuts across fullscreen/Steam/Proton games without stealing keystrokes. *(Requires membership in the `input` group; X11, Windows, and macOS shortcut backends are untouched.)*
- **Monochrome Tray Icon Options (Cross-platform)**: Choose between **Default**, **Monochrome (Light)**, and **Monochrome (Dark)** tray icons under **Options → Minimize to tray** to match dark or light desktop panels.
- **UI Language Switcher & Expanded European Locales (Cross-platform)**:
  - Replaced the localization toggle with a **Language (restart required)** selector in **Options** (`System default`, `English`, `Deutsch`, `Español`, `Français`, `Italiano`, `Nederlands`, `Polski`, `Português`, `Русский`, `Svenska`, `Українська`, `中文 (简体)`).
  - Added `es_ES`, `fr_FR`, `it_IT`, `pt_PT`, and `uk_UA` translations, completed core `ru_RU` translations, and made the preview labels (`TRACKING NOT STARTED` / `NO VIDEO`) translatable.
- **NeuralNet Low-Light Boost (Cross-platform)**: Optional **Low-light boost** selector (**Off**, **Auto**, **Always on**) in **NeuralNet** tracker settings applying gamma correction + local contrast (CLAHE) to both the face localizer and pose estimator for better tracking in dark rooms.
- **Ready-to-Use `ETS2_ATS2.ini` Preset**: Shipped in [`presets/ETS2_ATS2.ini`](presets/ETS2_ATS2.ini) (`neuralnet` + `accela` + `libevdev` + tray enabled; on Windows/macOS, switch Output to `freetrack` or your preferred protocol).

### Building & Installing on Linux

#### 1. Install build dependencies

- **Debian / Ubuntu / PikaOS**:
  ```bash
  sudo apt update && sudo apt install -y \
    git cmake g++ pkg-config \
    qt6-base-dev qt6-base-private-dev qt6-tools-dev qt6-tools-dev-tools \
    libopencv-dev libevdev-dev libproc2-dev libx11-dev libxcb1-dev
  ```
- **Fedora**:
  ```bash
  sudo dnf install -y \
    git cmake gcc-c++ pkgconf-pkg-config \
    qt6-qtbase-devel qt6-qtbase-private-devel qt6-qttools-devel \
    opencv-devel libevdev-devel procps-ng-devel libX11-devel libxcb-devel
  ```
- **Arch Linux**:
  ```bash
  sudo pacman -S --needed \
    git base-devel cmake pkgconf \
    qt6-base qt6-tools opencv libevdev procps-ng libx11 libxcb
  ```

#### 2. Clone, build, and install

```bash
git clone https://github.com/sexol123/opentrack.git
cd opentrack
cmake -B build -DCMAKE_BUILD_TYPE=RELEASE -DCMAKE_INSTALL_PREFIX="$HOME/Applications/OpenTrack"
cmake --build build --target install -j"$(nproc)"
```

*(Optionally, add a launcher in `~/.local/bin/opentrack`:)*
```bash
mkdir -p ~/.local/bin
printf '#!/bin/sh\nexec "$HOME/Applications/OpenTrack/bin/opentrack" "$@"\n' > ~/.local/bin/opentrack
chmod +x ~/.local/bin/opentrack
```

#### 3. Permissions for Wayland global shortcuts & `libevdev`

- **Wayland global shortcuts** (`/dev/input/event*`): add your user to the `input` group (re-login afterwards):
  ```bash
  sudo usermod -aG input "$USER"
  ```
- **`libevdev` virtual joystick** (`/dev/input/uinput`): if `/dev/input/uinput` is not writable by the `input` group, add a udev rule:
  ```bash
  echo 'KERNEL=="uinput", GROUP="input", MODE="0660"' | sudo tee /etc/udev/rules.d/99-uinput.rules
  sudo udevadm control --reload-rules && sudo udevadm trigger /dev/input/uinput
  ```

#### 4. First launch

1. Select **`ETS2_ATS2.ini`** in the **Profile** dropdown (pre-configured with `neuralnet`, `accela`, `libevdev`, tray enabled, and `-` / `.` hotkeys).
2. Open **Options → Output** to set **Language** and **Tray icon** (**Default**, **Monochrome (Light)**, or **Monochrome (Dark)**).

### Building on Windows & macOS

All fork UI features (tray icon options, language switcher, European locales, translatable preview labels) also build and work on Windows and macOS:
- **Windows**: build with MS Visual Studio 2017+ or mingw-w64 (see [Visual C++ build instructions](https://github.com/opentrack/opentrack/wiki/Building-under-MS-Visual-C---2017-and-later)).
- **macOS**: see [docs/macos-build.md](docs/macos-build.md).

### Repository Branches

- `custom-linux` *(default)* — integrated Linux build with all features, fixes, and `ETS2_ATS2.ini` preset.
- `master` — clean mirror of upstream `opentrack/opentrack`.
- `feat/*` & `fix/*` — isolated branches for upstream pull requests (`feat/tray-icon-style`, `feat/i18n-localization`, `fix/wayland-global-shortcuts`).

---

## Upstream Project

This fork is based on [opentrack/opentrack](https://github.com/opentrack/opentrack).  
If you are looking for the original upstream version, official Windows `.exe`/`.7z` releases, or the general user wiki, please visit the upstream repository:
- Upstream repo: <<https://github.com/opentrack/opentrack>>
- Official releases (Windows): <<https://github.com/opentrack/opentrack/releases>>
- Wiki & Quick Start Guide: <<https://github.com/opentrack/opentrack/wiki>>

### Alpha Spectrum filter tuning

For the Alpha Spectrum filter parameter guide, see [filter-alpha-spectrum/README.md](filter-alpha-spectrum/README.md).

## Tracking input

- PointTracker by Patrick Ruoff, FreeTrack-like light points
- Oculus Rift (Windows only)
- Paper [marker](https://github.com/opentrack/opentrack/wiki/Aruco-tracker) via the Aruco<sup>[[1](https://github.com/opentrack/aruco)]</sup> library
- Razer Hydra
- Relaying via UDP from a different computer
- Relaying UDP via the FreePIE<sup>[[1](https://andersmalmgren.github.io/FreePIE/)]</sup> Android [apps](https://github.com/opentrack/opentrack/tree/master/contrib/freepie-udp)
- Joystick analog axes (Windows)
- Windows Phone [tracker](https://github.com/ZanderAdam/OpenTrack.WindowsPhone/wiki) over opentrack UDP protocol
- Arduino with custom Hatire firmware
- Intel RealSense 3D camera (Windows)
- BBC micro:bit, LEGO, sensortag support via Smalltalk<sup>[(1)](https://en.wikipedia.org/wiki/Smalltalk)[(2)](https://en.wikipedia.org/wiki/Alan_Kay)</sup>
  [S2Bot](https://www.picaxe.com/Teaching/Other-Software/Scratch-Helper-Apps/)
- Wiimote (Windows)
- NeuralNet Tracker, AI-based head pose estimation with webcams.
- Eyeware Beam<sup>[[1](https://beam.eyeware.tech/)]</sup>
- Tobii eye tracker
- SmoothTrack Head Tracker (iOS/Android)<sup>[[1](https://smoothtrack.app/)]</sup>
- XReal One<sup>[[1](https://next.xreal.com/one/)]</sup> and probably XReal One Pro<sup>[[2](https://www.xreal.com/one-pro)]</sup>glasses, see details [here](https://gist.github.com/X-Stuff/0c21145b07a4baa3012fae8bffbe0577)
- Audeze Maxwell 2 ANC headset's built-in head tracker, over its USB dongle or cable (Windows)

## Output protocols

- SimConnect for newer Microsoft Flight Simulator (Windows)
- freetrack implementation (Windows)
- Relaying UDP to another computer
- Virtual joystick output (Windows, Linux, OSX)
- Wine freetrack glue protocol (Linux, OSX)
- X-Plane plugin (Linux; uses the Wine output option)
- Tablet-like mouse output (Windows)
- FlightGear
- FSUIPC for Microsoft Flight Simulator 2002/2004 (Windows)
- SteamVR through a bridge (Windows; see <<https://github.com/r57zone/OpenVR-OpenTrack>> by @r57zone)

## Credits, in chronological order

- Stanisław Halik (maintainer)
- Wim Vriend -- author of [FaceTrackNoIR](https://facetracknoir.sourceforge.net/) that served as the initial codebase for `opentrack`. While the  code was almost entirely rewritten, we still hold on to many of `FaceTrackNoIR`'s ideas.
- Chris Thompson (aka mm0zct, Rift and Razer Hydra author and maintainer)
- Patrick Ruoff (PT tracker author)
- Xavier Hallade (Intel RealSense tracker author and maintainer)
- furax49 (hatire tracker author)
- Michael Welter (contributor)
- Alexander Orokhovatskiy (Russian translation; profile repository maintenance; providing hardware; translating reports from the Russian community)
- Attila Csipa (Micro:Bit author)
- Eike "e4z9" (OSX joystick output driver)
- Wei Shuai (Wiimote tracker)
- Stéphane Lenclud (Kinect Face Tracker, Easy Tracker)
- GO63-samara (Hamilton Filter, Pose-widget improvement)
- Davide Mameli (Eyeware Beam tracker)
- Khoa Nguyen (Tobii eye tracker)
- Adrian Lopez (PaperTracker tracker)
- Hitashl (Audeze Maxwell 2 ANC tracker)

## Thanks

- uglyDwarf (of [linuxtrack](https://github.com/uglyDwarf/linuxtrack/))
- Andrzej Czarnowski (FreePIE tracker and
  [Google Cardboard](https://github.com/opentrack/opentrack/wiki/VR-HMD-goggles-setup-----google-cardboard,-colorcross,-opendive)
  assistance, testing)
- Wim Vriend (original codebase author and maintainer)
- Ryan Spicer (OSX tester, contributor)
- Ries van Twisk (OSX tester, OSX Build Fixes, contributor)
- Donovan Baarda (filtering/control theory expert)
- Mathijs Groothuis (@MathijsG, dozens of bugs and other issues reported; NL translation)
- The Russian community from the [IL-2 Sturmovik forums](https://forum.il2sturmovik.ru/) (reporting bugs, requesting important features)
- OpenCV authors and maintainers <<https://github.com/opencv/opencv/>>.

## Contributing

See guides for writing new modules\[[1](https://github.com/opentrack/opentrack/blob/master/api/plugin-api.hpp)\]\[[2](https://github.com/opentrack/opentrack/blob/master/tracker-test/test.h)\], and for [working with core code](https://github.com/opentrack/opentrack/wiki/Hacking-opentrack).

To edit the wiki, send pull requests to the [opentrack/wiki](https://github.com/opentrack/wiki) repository. The [user-facing wiki](https://github.com/opentrack/opentrack/wiki) will automatically update itself once the commit is merged.

## License and warranty

Almost all code is licensed under the [ISC license](https://en.wikipedia.org/wiki/ISC_license). There are very few proprietary dependencies. There is no copyleft code. See individual files for licensing and authorship information.

See [WARRANTY.txt](WARRANTY.txt) for applying warranty terms (that is, disclaiming possible pre-existing warranty) that are in force unless the software author specifies their own warranty terms. In short, we disclaim all possible warranty and aren't responsible for any possible damage or losses.

The code is held to a high-quality standard and written with utmost care; consider this a promise without legal value. Despite doing the best we can not to injure users' equipment, software developers don't want to be dragged to courts for imagined or real issues. Disclaiming warranty is a standard practice in the field, even for expensive software like operating systems.

