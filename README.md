<div align="center">
  <img src="https://github.com/user-attachments/assets/44d0875e-d46f-40eb-88ea-ea89875f2f99" width="100px" alt="OpenRBX logo">

  [Play in your browser] | [Discord] | [Contributing]
</div>

[Play in your browser]: https://lumifaye.github.io/OpenRBX/
[Discord]: https://discord.gg/2JcBQFxVPv
[Contributing]: CONTRIBUTING.md

# OpenRBX

OpenRBX is a source port of Roblox as it was released in December 2007. It is built from the code recovered by [RBXDecomp](https://github.com/OpenRBX-org/RBXDecomp), and the goal is a modern, cross-platform codebase.

The same engine sources build two ways: a native desktop client for Windows and Linux, and a **web client that runs in the browser** through emscripten and WebGL 2. The web build is published on every push to `main`, so there is nothing to install to try it.

<img width="1919" height="1031" alt="OpenRBX web client" src="https://github.com/user-attachments/assets/fed54e9f-48b7-46ef-9bc2-5b1b7d0a3137" />

## Play in the browser

**<https://lumifaye.github.io/OpenRBX/>**

Drop in a `.rbxlx` place file, or press **load sample** to open the bundled 2007 place. The engine parses the document into a live datamodel, runs the place's scripts, and prints the instance tree as it builds it.

The web build compiles and links on every push. `main` deploys to GitHub Pages automatically; pull requests build the site and check it but never deploy.

## Getting OpenRBX

### Compiling from source

The client, the RBXGS web service and the web client all build from this repo. The desktop targets support Windows and Linux; other platforms including macOS are planned.

| Platform | Toolchain | Notes |
|----------|-----------|-------|
| Windows (x64) | Visual Studio 2022 or later | Builds the client and the RBXGS web service. |
| Linux (x64) | GCC 14 or later | Builds the client and the RBXGS web service. |
| Web (wasm32) | Emscripten 1.39.20 | Builds the browser client. |

#### Prerequisites (Windows)

* [Git](https://git-scm.com/downloads)
* [Visual Studio](https://visualstudio.microsoft.com/) 2022 or later with the Desktop development with C++ workload
* [Strawberry Perl](https://strawberryperl.com/), used to build OpenSSL
* [Python](https://www.python.org/) with `pip install meson mako packaging pyyaml` and [WinFlexBison](https://github.com/lexxmark/winflexbison) on the `PATH`, used to build Mesa

#### Building (Windows)

Open an x64 Native Tools Command Prompt from the Visual Studio start menu folder, then:

```bat
:: Clone the repo
git clone https://github.com/lumifaye/OpenRBX.git
cd OpenRBX

:: Configure and build
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build
```

Once the build completes, the client (`Roblox.exe`) and the RBXGS web service (`WebService.exe`) are in the `build` folder.

#### Building (Linux)

Install Git, CMake, Ninja, Make, Perl, GCC 14 or later and the X11, EGL, GTK 3, WebKitGTK, PipeWire, PulseAudio and ALSA development packages. On Ubuntu 24.04:

```sh
sudo apt install git cmake ninja-build make perl g++-14 libgl-dev libx11-dev libxext-dev libxrandr-dev \
  libxcursor-dev libxi-dev libxfixes-dev libxss-dev libxtst-dev libxt-dev libxaw7-dev libxxf86vm-dev \
  libx11-xcb-dev libxcb1-dev libxcb-cursor-dev libxcb-glx0-dev libxcb-icccm4-dev libxcb-image0-dev \
  libxcb-keysyms1-dev libxcb-randr0-dev libxcb-render-util0-dev libxcb-shape0-dev libxcb-shm0-dev \
  libxcb-sync-dev libxcb-util-dev libxcb-xfixes0-dev libxcb-xkb-dev libxkbcommon-dev libxkbcommon-x11-dev \
  libfontconfig1-dev libfreetype-dev libglib2.0-dev libgtk-3-dev libwebkit2gtk-4.1-dev libcups2-dev \
  libpipewire-0.3-dev libpulse-dev libasound2-dev libegl-dev libopengl-dev
```

Then:

```sh
git clone https://github.com/lumifaye/OpenRBX.git
cd OpenRBX
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build
```

Once the build completes, the client (`Roblox`) and the RBXGS web service (`WebService`) are in the `build` folder with the libraries they load.

#### Building (web)

You need [emscripten](https://emscripten.org/) 1.39.20. `build-wasm.sh` reads `EMSDK` (default `/usr/local/emsdk`) and derives the node path from it, so the toolchain can live anywhere:

```sh
export EMSDK=/usr/local/emsdk
source "$EMSDK/emsdk_env.sh"

./build-wasm.sh          # compile every object, then link
./build-wasm.sh -l       # link only, reusing the objects already built
FORCE=1 ./build-wasm.sh  # recompile everything
```

The site is written to `$OUT/site` (`OUT` defaults to `/usr/local/build/openrbx-wasm`), with the objects, lists and per file compiler logs alongside it. Serve it over http — `python3 -m http.server` is enough — and open `index.html`. Objects are kept between runs and skipped when unchanged, so a rebuild after a small edit is usually just the link step.

#### What the web client is made of

* `Client/RbxView/web/` — the page shell and the C entry points the page calls into
* `Client/Rendering/RenderLibNew/` — the engine's own view and scene code, built unmodified
* `Client/Rendering/OgreWasm/` — a focused facade standing in for the parts of Ogre and G3D the 2007 renderer touches

`Client/Rendering/OgreWasm/g3d/GLG3D/` re-hosts the G3D draw interface (`RenderDevice`, `Texture`, `TextureManager`, `VAR`) on top of a WebGL 2 device in `OgreGLDevice`, which is where vertices are packed, programs bound and uniforms uploaded. The facade is not a general Ogre replacement; it covers exactly what this renderer calls.

Test content comes from MaximumADHD's [Roblox-2007-Client](https://github.com/MaximumADHD/Roblox-2007-Client) extraction.

Current limits: the datamodel, scripting and the page shell are solid, and the renderer compiles and links for wasm; wiring the draw path into the live session is in progress.

## Contributing

If you would like to contribute, please see the [contributing guide](CONTRIBUTING.md).

If you want to report bugs or request new features, see [issues](https://github.com/lumifaye/OpenRBX/issues).

## License

The OpenRBX source code is licensed under the [GNU General Public License v3.0](LICENSE).

This project includes third-party components that are separately licensed.
Those components are not covered by the license above and remain subject to their original licenses.
