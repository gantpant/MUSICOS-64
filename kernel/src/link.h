#pragma once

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