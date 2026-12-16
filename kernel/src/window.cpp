#include <cstdint>
#include <cstddef>
#include <limine.h>
#include "link.h"

void draw_window(limine_framebuffer* fb, uint64_t x, uint64_t y, uint64_t x_ir, uint64_t y_ir, uint64_t red, uint64_t green, uint64_t blue, const char *name) {
    draw_rect(fb, x, y + 50, x_ir, y_ir, red, green, blue);
    draw_rect(fb, x, y, x_ir, 50, 48, 48, 48);
    draw_text_location(fb,name, 3, x, y);
}

uint64_t convert_cord_x(uint64_t window_x, uint64_t window_x_ir, uint64_t x) {
    if (window_x + x > window_x_ir) {
        return window_x;
    }
    else {
        return window_x + x;
    }
}

uint64_t convert_cord_y(uint64_t window_y, uint64_t window_y_ir, uint64_t y) {
    if (window_y + 50 + y > window_y_ir) {
        return window_y;
    }
    else {
        return window_y + 50 + y;
    }
}