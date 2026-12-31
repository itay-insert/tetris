#pragma once

#include "uint.hpp"

extern u32 vga16_color[16];

typedef struct {
    u8 map[8];
    u8 color;
    int statistics;
    char ch;
} tetromino_descriptor;


extern tetromino_descriptor tetrominos[7];