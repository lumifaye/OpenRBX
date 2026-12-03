#!/bin/bash
# builds the web client: every translation unit becomes an object, then the
# objects link into a site under $OUT/site with the html shell beside them.
# pass -l/--link to skip straight to linking from existing objects.
cd "$(dirname "$0")" || exit 1

export PATH=/usr/local/emsdk/upstream/emscripten:/usr/local/emsdk/node/22.16.0_64bit/bin:$PATH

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

  # one appdraw file, visuals themselves are out of scope for now
  printf '%s\n' \
    Client/Rendering/AppDraw/Draw.cpp \
    Client/Rendering/AppDraw/DrawAdornWeb.cpp > "$LISTS/appdraw.txt"

  ls Client/Rendering/g3d/g3dcpp/*.cpp > "$LISTS/g3dall.txt"
  ls Client/App/lua-5.1.1/src/*.c > "$LISTS/lua.txt"

  bf() {
    local src=$1 extra=$2 name dir=/usr/local/build/openrbx-wasm/obj
    name=$(echo "$src" | sed 's|/|_|g'); name=${name%.*}
    if ! emcc -c -DNDEBUG -D_LIB -DG3D_DEBUG_NOGUI -DNO_SSE -UEMMAIN -sUSE_ZLIB=1 \
        -std=c++20 -O1 -w \
        -IClient/App/include -IClient/Network/include -IClient/RbxView/include -IClient/RbxViewBase \
        -IClient/Rendering/RenderLib/include -IClient/Rendering/AppDraw/include -IClient/RbxGraphics/include \
        -IClient/Rendering/OgreWasm -IClient/Rendering/OgreWasm/include -IClient/Rendering/OgreWasm/g3d \
        -IClient/Rendering/RenderLibNew -IClient/Rendering/RenderLibNew/include \
        -IClient/Network/raknet30/Source -IClient/Rendering/g3d/include -IClient/App/lua-5.1.1/src -I3rdparty/stb \
        $extra "$src" -o "$dir/$name.o" > "$dir/$name.log" 2>&1; then
      echo "FAIL $src"
    fi
  }
  export -f bf

  rm -f "$OBJ"/*.o "$OBJ"/*.log

  for list in app renderlib appdraw renderlibnew ogrewasm g3dall net; do
    xargs -a "$LISTS/$list.txt" -d '\n' -P 12 -I{} bash -c 'bf "$@"' _ {} ""
  done
  xargs -a "$LISTS/lua.txt" -d '\n' -P 12 -I{} bash -c 'bf "$@"' _ {} "-x c++"

  echo "objects: $(ls "$OBJ"/*.o 2>/dev/null | wc -l)"
  echo "failed:  $(grep -l 'rror' "$OBJ"/*.log 2>/dev/null | wc -l)"
fi

# objects recorded with the source suffix would shadow the fresh ones at link
rm -f "$OBJ"/*.c.o "$OBJ"/*.cpp.o

rm -f "$OBJ"/Client_RbxView_web_*.o
for web in WebInput WebPlay WebScene WebMain; do
  emcc -c -DNDEBUG -D_LIB -DG3D_DEBUG_NOGUI -DNO_SSE -UEMMAIN -sUSE_ZLIB=1 \
    -std=c++20 -O1 -w \
    -IClient/App/include -IClient/Network/include -IClient/RbxView/include -IClient/RbxViewBase \
    -IClient/Rendering/RenderLib/include -IClient/Rendering/AppDraw/include -IClient/RbxGraphics/include \
    -IClient/Rendering/OgreWasm -IClient/Rendering/OgreWasm/include -IClient/Rendering/OgreWasm/g3d \
    -IClient/Rendering/RenderLibNew -IClient/Rendering/RenderLibNew/include \
    -IClient/Network/raknet30/Source -IClient/Rendering/g3d/include -IClient/App/lua-5.1.1/src -I3rdparty/stb \
    "Client/RbxView/web/$web.cpp" -o "$OBJ/Client_RbxView_web_$web.o" || exit 1
done

em++ "$OBJ"/*.o -o "$SITE/openrbx.js" \
  -sASYNCIFY=1 -sALLOW_MEMORY_GROWTH=1 -sUSE_ZLIB=1 -sDISABLE_EXCEPTION_CATCHING=0 \
  -sEXPORTED_FUNCTIONS=_rbx_play_start,_rbx_step,_rbx_scene,_rbx_shutdown,_rbx_input_attach,_rbx_viewport,_rbx_key,_rbx_pointer_move,_rbx_pointer_button,_rbx_wheel,_malloc,_free \
  -sEXPORTED_RUNTIME_METHODS=ccall,stringToUTF8,HEAPU8 \
  -Wl,--allow-multiple-definition -w || exit 1

# stamp the page with a fingerprint of the engine files so browsers cannot
# keep serving an old openrbx.js against a new page
STAMP=$(cat "$SITE/openrbx.js" "$SITE/openrbx.wasm" | md5sum | cut -c1-12)
sed "s/__BUILD__/$STAMP/g" Client/RbxView/web/index.html > "$SITE/index.html"
cp Client/RbxView/web/sample.xml "$SITE/sample.xml"

echo "site: $SITE"
ls -la "$SITE" | tail -4
