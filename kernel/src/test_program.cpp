#include <cstdint>
#include <cstddef>
#include <limine.h>
#include "link.h"

const char *name = "TERMINAL";
uint64_t window_x = 500;
uint64_t window_y = 200;
uint64_t window_width = 500;
uint64_t window_height = 500;
uint8_t red = 255;
uint8_t green = 255;
uint8_t blue = 255;


void init_terminal_program(limine_framebuffer* fb) {
    draw_window(fb, window_x, window_y, window_width,window_height,red,green,blue, name);
    text_processing = execute_command;
    cursor_y = convert_cord_y(window_y, window_height, 0);
    text_red = 0;
    text_green = 0;
    text_blue = 0;
    cursor_x_start_keyboard = convert_cord_x(window_x, window_width, 0);
    cursor_y_start_keyboard = convert_cord_y(window_y, window_height, 0);
    max_cursor_x = window_x + window_width;
    max_cursor_y = window_y + window_height;
    current_action = init_terminal_program;
    background_blue = blue;
    background_green = green;
    background_red = red;
}

