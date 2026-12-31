#pragma once


#include "uint.hpp"
#include "SDL3/SDL.h"
#include <stdlib.h>
#include <stdio.h>


class Window_Display {
    private:
        SDL_Window *window;
        SDL_Renderer *renderer;
        SDL_Texture *texture;


    public:
        int x_res;
        int y_res;
        const char *title;
        u32 *framebuffer;
        bool created;
        bool create(int width, int height, const char *Title);
        void update_screen(void);
        Window_Display();
        ~Window_Display();
};


int update(int scale);

