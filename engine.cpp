name: Build WASM
on: [push]
jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Setup Emscripten
        run: |
          git clone https://github.com/emscripten-core/emsdk.git
          cd emsdk
          ./emsdk install latest
          ./emsdk activate latest
          source ./emsdk_env.sh
          echo "PATH=$PATH" >> $GITHUB_ENV
      - name: Compile
        run: |
          source ./emsdk/emsdk_env.sh
          emcc engine.cpp -O3 -s WASM=1 -s EXPORTED_FUNCTIONS="['_engine_init', '_engine_set_fen', '_engine_search']" -s EXPORTED_RUNTIME_METHODS="['ccall']" -o engine.js
      - uses: actions/upload-pages-artifact@v3
        with:
          path: .
