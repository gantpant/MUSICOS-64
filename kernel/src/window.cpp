#include <cstdint>
#include <cstddef>
#include <limine.h>
#include "link.h"
#include "convertor/close_red.hpp"

namespace {
bool window_open = false;
uint64_t active_window_x = 0;
uint64_t active_window_y = 0;
uint64_t active_window_width = 0;
uint64_t active_window_height = 0;
}

void close_window(limine_framebuffer* fb, uint64_t x,uint64_t y,uint64_t x_ir,uint64_t y_ir) {
    window_open = false;
    background_blue = 0;
    background_green = 0;
    background_red = 0;
    text_processing = nullptr;
    current_action = nullptr;
    draw_rect(fb, x,y, x_ir,y_ir, 0,0,0);
}
void draw_window(limine_framebuffer* fb, uint64_t x, uint64_t y, uint64_t x_ir, uint64_t y_ir, uint64_t red, uint64_t green, uint64_t blue, const char *name) {
    window_open = true;
    active_window_x = x;
    active_window_y = y;
    active_window_width = x_ir;
    active_window_height = y_ir;
    draw_rect(fb, x, y + 50, x_ir, y_ir, red, green, blue);
    draw_rect(fb, x, y, x_ir, 50, 48, 48, 48);
    draw_text_location(fb,name, 3, x, y);
    draw_photo_new(fb, embedded_images::close_red_pixels, embedded_images::close_red_width, embedded_images::close_red_height, x + x_ir - 40, y);
}

void handle_window_click(limine_framebuffer* fb) {
    if (!window_open || !lkm_click) {
        return;
    }

    const uint64_t button_x = active_window_x + active_window_width - 40;
    if (cursor_mouse_x >= button_x && cursor_mouse_x < button_x + embedded_images::close_red_width &&
        cursor_mouse_y >= active_window_y && cursor_mouse_y < active_window_y + embedded_images::close_red_height) {
        close_window(fb, active_window_x, active_window_y, active_window_width, active_window_height);
    }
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