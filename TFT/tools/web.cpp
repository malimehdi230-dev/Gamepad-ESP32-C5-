#include "Arcade.h"
using namespace px;
Console machine;
C pixels[320 * 240];
extern "C" {
void *memcpy(void *dst, const void *src, unsigned n) {
  for (unsigned i = 0; i < n; ++i)
    ((char *)dst)[i] = ((const char *)src)[i];
  return dst;
}
void *memset(void *dst, int c, unsigned n) {
  for (unsigned i = 0; i < n; ++i)
    ((char *)dst)[i] = c;
  return dst;
}
__attribute__((export_name("step"))) C *step(int x, int y, int keys) {
  machine.update({x, y, keys});
  if (machine.padExit) {
    machine.padExit = false;
    machine.go(Shelf);
  }
  machine.render({pixels, 0, 240});
  return pixels;
}
__attribute__((export_name("effect"))) int effect() { return machine.sfx * 8 + machine.save.sound; }
}
