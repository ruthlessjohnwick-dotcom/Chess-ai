#include <emscripten.h>
#include <cstdint>
#include <cstring>
#include <cstdlib>

extern "C" {
  EMSCRIPTEN_KEEPALIVE void engine_init() {}
  EMSCRIPTEN_KEEPALIVE int engine_search(int d, int ms) { return 42; }
}
