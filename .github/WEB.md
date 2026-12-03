# Web client CI notes

## What runs

`.github/workflows/web.yml` is the only workflow. It builds the wasm web client
on every push to `main`, every pull request, and on demand.

The `web` job:

1. restores `emsdk` 1.39.20 from the action cache (or installs it with
   `emsdk install/activate`)
2. restores `build/wasm/obj` and `build/wasm/stamp` from the object cache
3. runs `bash build-wasm.sh` with `OUT=$GITHUB_WORKSPACE/build/wasm`
4. checks that `openrbx.js`, `openrbx.wasm`, `index.html` and `sample.xml`
   all exist and are non-empty
5. uploads `build/wasm/site` as the `openrbx-web` artifact

On `main` only, the site is also published to GitHub Pages by the `deploy`
job (`actions/deploy-pages`). A pull request builds and checks the site but
never deploys. The published URL is `https://lumifaye.github.io/OpenRBX/`; feel
free to replace it if the repository moves.

## Toolchain

`build-wasm.sh` reads `EMSDK` (default `/usr/local/emsdk`) and derives the
node path from it, so it works both locally and on a runner. `emsdk_env.sh`
sets `EMSDK` itself, which is why the workflow sources it before building.

`JOBS` defaults to 12 but is capped by both the core count and available
memory (about 400 MB per clang job). This sandbox has 2 cores / ~2 GB, which
resolves to `-P 2`; a standard `ubuntu-24.04` runner (4 cores / 16 GB)
resolves to `-P 4`.

`build-wasm.sh` also keeps objects between runs: anything newer than its source
and newer than `$OUT/stamp` is skipped. The stamp is touched whenever a source,
header or the script itself changes, so a cached object directory carries most
of a rebuild. Pass `FORCE=1` to recompile everything regardless. A
no-change run is just the link step (about 20 s here).

## Local equivalence

The same two commands the workflow runs:

```bash
export EMSDK=/usr/local/emsdk
export OUT=/usr/local/build/openrbx-wasm
bash build-wasm.sh          # full build
bash build-wasm.sh -l       # link only, from existing objects
```

## Known requirements

- emcc 1.39.20 rejects the string form of `-sEXPORTED_FUNCTIONS` and
  `-sEXPORTED_RUNTIME_METHODS`; both use JSON arrays.
- wasm-ld has no `--allow-multiple-definition`. Duplicate `main` came from the
  standalone Lua interpreters (`lua.c`, `luac.c`), which are excluded from
  `lua.txt`; only the library sources are built.
- `HEAPU8` is always present on `Module` and must not be listed in
  `EXPORTED_RUNTIME_METHODS`.
