#!/bin/bash
# builds the web client: every translation unit becomes an object, then the
# objects link into a site under $OUT/site with the html shell beside them.
# pass -l/--link to skip straight to linking from existing objects.
cd "$(dirname "$0")" || exit 1

# the toolchain can live anywhere; locally it is under /usr/local, on a runner
# under the checkout. emsdk_env.sh sets EMSDK itself when it is sourced.
EMSDK=${EMSDK:-/usr/local/emsdk}
NODE_BIN=$(echo "$EMSDK"/node/*_64bit/bin)
export PATH=$EMSDK/upstream/emscripten:$NODE_BIN:$PATH

# each clang job wants roughly 400 MB, so keep the fan-out inside memory as
# well as cores; the smallest runners cannot take a dozen at once.
JOBS=${JOBS:-12}
if command -v nproc >/dev/null 2>&1; then
  JOBS=$(( $(nproc) < JOBS ? $(nproc) : JOBS ))
fi
if [ -r /proc/meminfo ]; then
  MEM_GB=$(( $(awk '/MemTotal/ {print $2}' /proc/meminfo) / 1024 / 1024 ))
  MEM_JOBS=$(( MEM_GB * 1024 / 400 ))
  [ "$MEM_JOBS" -lt 1 ] && MEM_JOBS=1
  [ "$MEM_JOBS" -lt "$JOBS" ] && JOBS=$MEM_JOBS
fi

OUT=${OUT:-/usr/local/build/openrbx-wasm}
OBJ=$OUT/obj
LISTS=$OUT/lists
SITE=$OUT/site
mkdir -p "$OBJ" "$LISTS" "$SITE"

if [ "$1" != "-l" ] && [ "$1" != "--link" ]; then
  sed -n '/^set(OPENRBX_APP_SOURCES/,/^)/p' CMakeLists.txt |
    grep -o 'Client/[^ )]*\.cpp' > "$LISTS/app.txt"
  echo Client/App/v8xml/SerializerV2.cpp >> "$LISTS/app.txt"

  # network, enough for the datamodel and part math
  sed -n '/^set(OPENRBX_NETWORK_SOURCES/,/^)/p' CMakeLists.txt |
    grep -o 'Client/[^ )]*\.cpp' > "$LISTS/net.txt"
  sed -n '/^set(OPENRBX_RAKNET_SOURCES/,/^)/p' CMakeLists.txt |
    grep -o 'Client/[^ )]*\.cpp' >> "$LISTS/net.txt"
  # the strcasecmp shims raknet expects every non windows build to provide
  echo Client/Network/raknet30/Source/LinuxStrings.cpp >> "$LISTS/net.txt"
  # crash reporting is windows only
  grep -v 'CrashReporter' "$LISTS/net.txt" > "$LISTS/net.tmp" && mv "$LISTS/net.tmp" "$LISTS/net.txt"

  # the rest of renderlib pulls in GLG3D, which needs a real GL context
  printf '%s\n' \
    Client/Rendering/RenderLib/Profiler.cpp \
    Client/Rendering/RenderLib/RenderStats.cpp \
    Client/Rendering/RenderLib/TextureProxy.cpp > "$LISTS/renderlib.txt"

  # the real renderer: RenderLibNew plus the wasm facade that stands in for
  # ogre and re hosts appdraw on top of the page's webgl2 context
  printf '%s\n' \
    Client/Rendering/RenderLibNew/AggregatingSceneManager.cpp \
    Client/Rendering/RenderLibNew/BevelMesh.cpp \
    Client/Rendering/RenderLibNew/BrickMesh.cpp \
    Client/Rendering/RenderLibNew/Chunk.cpp \
    Client/Rendering/RenderLibNew/Clusterer.cpp \
    Client/Rendering/RenderLibNew/CylinderMesh.cpp \
    Client/Rendering/RenderLibNew/EffectSettings.cpp \
    Client/Rendering/RenderLibNew/FileMesh.cpp \
    Client/Rendering/RenderLibNew/HeadMesh.cpp \
    Client/Rendering/RenderLibNew/Material.cpp \
    Client/Rendering/RenderLibNew/MaterialFactory.cpp \
    Client/Rendering/RenderLibNew/Mesh.cpp \
    Client/Rendering/RenderLibNew/PBBMesh.cpp \
    Client/Rendering/RenderLibNew/Part.cpp \
    Client/Rendering/RenderLibNew/QuadVolume.cpp \
    Client/Rendering/RenderLibNew/RenderScene.cpp \
    Client/Rendering/RenderLibNew/SphereMesh.cpp \
    Client/Rendering/RenderLibNew/TextureProxy.cpp \
    Client/Rendering/RenderLibNew/TorsoMesh.cpp \
    Client/Rendering/RenderLibNew/View.cpp \
    Client/Rendering/RenderLibNew/WedgeMesh.cpp > "$LISTS/renderlibnew.txt"
  ls Client/Rendering/OgreWasm/src/*.cpp > "$LISTS/ogrewasm.txt"
  ls Client/Rendering/OgreWasm/g3d/GLG3D/*.cpp >> "$LISTS/ogrewasm.txt"
  ls Client/Rendering/OgreWasm/appdraw/*.cpp >> "$LISTS/ogrewasm.txt"

  # one appdraw file, visuals themselves are out of scope for now
  printf '%s\n' \
    Client/Rendering/AppDraw/Draw.cpp \
    Client/Rendering/AppDraw/DrawAdornWeb.cpp > "$LISTS/appdraw.txt"

  ls Client/Rendering/g3d/g3dcpp/*.cpp > "$LISTS/g3dall.txt"

  # GImage decodes png and jpeg, so both codec trees build beside it
  ls Client/Rendering/g3d/png/*.c > "$LISTS/g3dc.txt"
  ls Client/Rendering/g3d/IJG/*.c >> "$LISTS/g3dc.txt"
  # the library only: lua.c and luac.c are the standalone interpreters and both
  # define main, which the page already provides through emscripten
  ls Client/App/lua-5.1.1/src/*.c | grep -vE '/(lua|luac)\.c$' > "$LISTS/lua.txt"

  # a stamp that changes whenever the sources or headers do, so the per object
  # check below is a plain -nt comparison against one file
  STAMP=$OUT/stamp
  NEWEST=$(find Client 3rdparty build-wasm.sh -type f \( -name '*.h' -o -name '*.hpp' -o -name '*.cpp' -o \
    -name '*.c' -o -name '*.sh' \) -newer "$STAMP" -print -quit 2>/dev/null)
  if [ ! -e "$STAMP" ] || [ -n "$NEWEST" ]; then
    touch "$STAMP"
  fi

  # every include root the compile uses, so a header edit is visible to bf
  INCS="Client/Rendering/OgreWasm Client/Rendering/OgreWasm/include Client/Rendering/OgreWasm/g3d \
Client/App/include Client/Network/include Client/RbxView/include Client/RbxViewBase \
Client/Rendering/RenderLib/include Client/Rendering/AppDraw/include Client/RbxGraphics/include \
Client/Rendering/RenderLibNew Client/Rendering/RenderLibNew/include \
Client/Network/raknet30/Source Client/Rendering/g3d/include Client/App/lua-5.1.1/src 3rdparty/stb"

  bf() {
    local src=$1 extra=$2 name dir=$OBJ
    name=$(echo "$src" | sed 's|/|_|g'); name=${name%.*}

    # already built from this source against every header it reads: nothing to
    # do. mtime against the stamp alone is not enough, because a header edit
    # would leave objects built earlier in the same run stale
    if [ -z "$FORCE" ] && [ -f "$dir/$name.o" ] && [ "$dir/$name.o" -nt "$src" ] &&
       [ "$dir/$name.o" -nt "$STAMP" ] && [ -f "$dir/$name.hdr" ] &&
       [ -z "$(find $INCS -name '*.h' -newer "$dir/$name.hdr" -print -quit 2>/dev/null)" ]; then
      return 0
    fi

    local std=-std=c++20
    case "$src" in
      *.c)
        case "$src" in
          */lua-5.1.1/*) std="-x c++ -std=c++20" ;;
          *) std= ;;
        esac
        ;;
    esac

    if emcc -c -DNDEBUG -D_LIB -DG3D_DEBUG_NOGUI -DNO_SSE -UEMMAIN -sUSE_ZLIB=1 \
        -fexceptions $std -O1 -w \
        -IClient/Rendering/OgreWasm -IClient/Rendering/OgreWasm/include -IClient/Rendering/OgreWasm/g3d \
        -IClient/App/include -IClient/Network/include -IClient/RbxView/include -IClient/RbxViewBase \
        -IClient/Rendering/RenderLib/include -IClient/Rendering/AppDraw/include -IClient/RbxGraphics/include \
        -IClient/Rendering/RenderLibNew -IClient/Rendering/RenderLibNew/include \
        -IClient/Network/raknet30/Source -IClient/Rendering/g3d/include -IClient/App/lua-5.1.1/src -I3rdparty/stb \
        $extra "$src" -o "$dir/$name.o.tmp" > "$dir/$name.log" 2>&1; then
      mv "$dir/$name.o.tmp" "$dir/$name.o"
      touch "$dir/$name.hdr"
    else
      rm -f "$dir/$name.o.tmp" "$dir/$name.o"
      echo "FAIL $src"
    fi
  }
  export -f bf
  export OBJ
  export INCS

  for list in app renderlib appdraw renderlibnew ogrewasm g3dall net; do
    xargs -a "$LISTS/$list.txt" -d '\n' -P "$JOBS" -I{} bash -c 'bf "$@"' _ {} ""
  done
  xargs -a "$LISTS/lua.txt" -d '\n' -P "$JOBS" -I{} bash -c 'bf "$@"' _ {} ""
  xargs -a "$LISTS/g3dc.txt" -d '\n' -P "$JOBS" -I{} bash -c 'bf "$@"' _ {} ""

  echo "objects: $(ls "$OBJ"/*.o 2>/dev/null | wc -l)"
  echo "failed:  $(ls "$OBJ"/*.log 2>/dev/null | xargs -r grep -l '^.*error:' 2>/dev/null | wc -l)"
fi

# objects recorded with the source suffix would shadow the fresh ones at link
rm -f "$OBJ"/*.c.o "$OBJ"/*.cpp.o

rm -f "$OBJ"/Client_RbxView_web_*.o
for web in WebInput WebPlay WebScene WebRender WebMain; do
  emcc -c -DNDEBUG -D_LIB -DG3D_DEBUG_NOGUI -DNO_SSE -UEMMAIN -sUSE_ZLIB=1 \
    -fexceptions -std=c++20 -O1 -w \
    -IClient/Rendering/OgreWasm -IClient/Rendering/OgreWasm/include -IClient/Rendering/OgreWasm/g3d \
    -IClient/App/include -IClient/Network/include -IClient/RbxView/include -IClient/RbxViewBase \
    -IClient/Rendering/RenderLib/include -IClient/Rendering/AppDraw/include -IClient/RbxGraphics/include \
    -IClient/Rendering/RenderLibNew -IClient/Rendering/RenderLibNew/include \
    -IClient/Network/raknet30/Source -IClient/Rendering/g3d/include -IClient/App/lua-5.1.1/src -I3rdparty/stb \
    "Client/RbxView/web/$web.cpp" -o "$OBJ/Client_RbxView_web_$web.o" || exit 1
done

em++ "$OBJ"/*.o -o "$SITE/openrbx.js" \
  -sASYNCIFY=1 -sALLOW_MEMORY_GROWTH=1 -sUSE_ZLIB=1 -sDISABLE_EXCEPTION_CATCHING=0 \
  -sEXPORTED_FUNCTIONS='["_rbx_load_place","_rbx_play_start","_rbx_play_step","_rbx_play_resize","_rbx_play_stop","_malloc","_free"]' \
  -sEXPORTED_RUNTIME_METHODS='["ccall","stringToUTF8"]' \
  -w || exit 1

# stamp the page with a fingerprint of the engine files so browsers cannot
# keep serving an old openrbx.js against a new page
STAMP=$(cat "$SITE/openrbx.js" "$SITE/openrbx.wasm" | md5sum | cut -c1-12)
sed "s/__BUILD__/$STAMP/g" Client/RbxView/web/index.html > "$SITE/index.html"
cp Client/RbxView/web/sample.xml "$SITE/sample.xml"

echo "site: $SITE"
ls -la "$SITE" | tail -4
