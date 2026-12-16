#include <limine.h>
#include "link.h"
#include <cstdint>

void clear_array(char buffer[], uint32_t len) {
    for (int i = 0; i < len; i++) {
        buffer[i] = '\0';
    }
}

uint32_t len(char buffer[]) {
    uint32_t len = 0;
    for (int i = 0; buffer[i] != '\0'; i++) {
        len = i;
    }
    return len;
}