#include "collision.hpp"
#include "rendering.hpp"
#include "uint.hpp"
#include "SDL3/SDL.h"
#include "lib.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>


u32 *framebuffer = nullptr;
Window_Display *Window = nullptr;

int padding = 200;

extern int width;
extern int hidth;
extern int sizeX;
extern int sizeY;

extern bool inside_loop;

int main(int argc, char *argv[]) {
    random_init(); 

    if (argc < 2) {
        fprintf(stderr, "error: not enough terminal args\n");
        return 1;
    }

    char *end = nullptr;
    errno = 0;
    int scale = (int)strtol(argv[1], &end, 10); // fetch a base 10 int from args

    if (!scale || scale < 0) {
        fprintf(stderr, "error: Invalid Scale %d\n", scale);
        return 1;
    }

    sizeX = 100 / width;
    sizeY = 200 / hidth;

    framebuffer = new u32[320*200];
    Window = new Window_Display;

    Window->create(320*scale, 200*scale, "Tetris For Linux");

    SDL_Event event;
    int fps = 2;
    bool running = true;

    while (running) {
        u8 scancode;
        
        u64 frameticks = (SDL_NS_PER_SECOND * 2) / fps;
        u64 current_tick = SDL_GetTicksNS();
        inside_loop = false;

        while ((SDL_GetTicksNS() - current_tick) < frameticks) {
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT)
                    running = false;
            }

            scancode = read_key(false, false);
            if (scancode == UP || scancode == DOWN || scancode == RIGHT || scancode == LEFT || scancode == ESC || scancode == ALT || scancode == CTRL) {
                inside_loop = true;
                memset(framebuffer, 0, 320 * 200 * sizeof(u32));
                int res = Game(&fps, scancode);
                if (res)
                    goto exit;
                update(scale);
                inside_loop = false;
            }
            __asm__ volatile("pause");
        }

        memset(framebuffer, 0, 320 * 200 * sizeof(u32));
        int res = Game(&fps, 0);
        if (res)
            goto exit;
        update(scale);
            
    }
   
    exit:

    delete Window; // the Window_Display destructor would automatically free it's dynamically allocated memory
    delete[] framebuffer;
    SDL_Quit();
    return 0;
}
