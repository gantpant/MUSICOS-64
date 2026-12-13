#include <cstdint>
#include <cstddef>
#include <limine.h>
#include "link.h"

void draw_empty_rect(limine_framebuffer* fb, uint64_t x, uint64_t y, uint64_t width, uint64_t height, uint8_t red, uint8_t green, uint8_t blue, uint64_t scale) {
    draw_rect(fb, x, y, width, scale, red, green, blue);
    draw_rect(fb, x, y, scale, height, red, green, blue);
    draw_rect(fb, x + width, y, scale, height, red, green, blue);
    draw_rect(fb, x, y + height, width, scale, red, green, blue );
}
