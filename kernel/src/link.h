#pragma once
#include <cstdint>
#include <cstddef>
#include <limine.h>

void draw_dekstop(limine_framebuffer* fb);
void draw_photo_new(
    limine_framebuffer* fb,
    const uint32_t* photo,
    uint64_t photo_width,
    uint64_t photo_height,
    uint64_t screen_x,
    uint64_t screen_y
);
void draw_text(limine_framebuffer* fb, const char* text, uint64_t scale);
void draw_rect(limine_framebuffer* fb,
               uint64_t x, uint64_t y,
               uint64_t width, uint64_t height,
               uint8_t red, uint8_t green, uint8_t blue);

void draw_text_location(limine_framebuffer* fb, const char* text, uint64_t scale, uint64_t cursor_x, uint64_t cursor_y);
void draw_text_location_color(limine_framebuffer* fb, const char* text, uint64_t scale, uint64_t cursor_x, uint64_t cursor_y, uint64_t red, uint64_t green, uint64_t blue);
void draw_window(limine_framebuffer* fb, uint64_t x, uint64_t y, uint64_t x_ir, uint64_t y_ir, uint64_t red, uint64_t green, uint64_t blue, const char *name);
void draw_char_color(limine_framebuffer* fb, uint64_t x, uint64_t y, char symbol, uint64_t scale, uint64_t red, uint64_t green, uint64_t blue);
void draw_char(limine_framebuffer* fb, uint64_t x, uint64_t y, char symbol, uint64_t scale);
uint64_t convert_cord_x(uint64_t window_x, uint64_t window_x_ir, uint64_t x);
uint64_t convert_cord_y(uint64_t window_y, uint64_t window_y_ir, uint64_t y);
void draw_pixel(limine_framebuffer* fb,
                uint64_t x, uint64_t y,
                uint8_t red, uint8_t green, uint8_t blue);
void draw_empty_rect(limine_framebuffer* fb, uint64_t x, uint64_t y, uint64_t width, uint64_t height, uint8_t red, uint8_t green, uint8_t blue, uint64_t scale);
extern uint64_t cursor_x;
extern uint64_t cursor_y;
void init_terminal_program(limine_framebuffer* fb);
extern uint8_t text_red;
extern uint8_t text_green;
extern uint8_t text_blue;
extern uint64_t cursor_x_start_keyboard;
extern uint64_t max_cursor_x;
extern uint64_t max_cursor_y;
extern uint64_t cursor_y_start_keyboard;
extern void (*current_action)(limine_framebuffer *);
extern uint8_t background_red;
extern uint8_t background_green;
extern uint8_t background_blue;
extern void (*text_processing)(limine_framebuffer *);
void execute_command(limine_framebuffer* fb);
void handle_window_click(limine_framebuffer* fb);
extern uint64_t cursor_mouse_x;
extern uint64_t cursor_mouse_y;
extern bool lkm_click;
extern bool pkm_click;

template <typename Func, typename... Args>
void create_buton_lkm_image(limine_framebuffer* fb, const uint32_t* image, uint64_t x, uint64_t y, uint64_t x_ir, uint64_t y_ir, Func func, Args... args) {
    draw_photo_new(fb, image, x_ir, y_ir, x, y);
    if (cursor_mouse_x > x && cursor_mouse_x < x + x_ir && cursor_mouse_y > y && cursor_mouse_y < y + y_ir && lkm_click) {
        func(args...);
    }
}

template <typename Func, typename... Args>
void create_buton_pkm_image(limine_framebuffer* fb, const uint32_t* image, uint64_t x, uint64_t y, uint64_t x_ir, uint64_t y_ir, Func func, Args... args) {
    draw_photo_new(fb, image, x_ir, y_ir, x, y);
    if (cursor_mouse_x > x && cursor_mouse_x < x + x_ir && cursor_mouse_y > y && cursor_mouse_y < y + y_ir && pkm_click) {
        func(args...);
    }
}


