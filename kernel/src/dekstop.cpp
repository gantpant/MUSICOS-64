#include "convertor/cotic.hpp"
#include <cstdint>
#include <cstddef>
#include <limine.h>
#include "link.h"
#include "convertor/logo.hpp"
#include "convertor/background.hpp"

void draw_dekstop(limine_framebuffer* fb) {
    draw_photo_new(fb, embedded_images_background::background_pixels, embedded_images_background::background_width, embedded_images_background::background_height, 0, 0);
}