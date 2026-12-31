#pragma once

#include <ctime>
#include <cstdlib>
#include <iostream>
#include <random>
#include "uint.hpp"
#include "SDL3/SDL.h"

#define UP SDL_SCANCODE_UP
#define LEFT SDL_SCANCODE_LEFT
#define RIGHT SDL_SCANCODE_RIGHT
#define DOWN SDL_SCANCODE_DOWN
#define ESC SDL_SCANCODE_ESCAPE
#define CTRL SDL_SCANCODE_LCTRL
#define ALT SDL_SCANCODE_LALT


static inline void random_init() {
	std::srand(std::time(nullptr));
}


static inline int randomP() {
	int ran = rand() % 7;
	return ran;
}


static inline int get_size(char *str) {
	int count = 0;
	while (str[count] != '\0')
		count++;

	return count;
}

extern u8 read_key(bool ascii, bool wait);
