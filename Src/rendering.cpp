#include "rendering.hpp"

extern u32 *framebuffer;
extern Window_Display *Window;

Window_Display::Window_Display() {
    
    // zero_init all window_display() members
    
    x_res = 0;
    y_res = 0;
    title = nullptr;
    framebuffer = nullptr;
    window = nullptr;
    texture = nullptr;
    renderer = nullptr;
    window = nullptr;
    created = false;
}


Window_Display::~Window_Display() {
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    free(framebuffer);
}


bool Window_Display::create(int width, int height, const char *Title) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Init(SDL_INIT_AUDIO);

    window = SDL_CreateWindow(
        Title,
        width,
        height,
        SDL_WINDOW_RESIZABLE
    );

    
    SDL_SetWindowPosition(
        window,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED
    );


    if (!window) {
        printf("SDL3/SDL.h: window creation failed, Error: %s\n", SDL_GetError());
        return false;
    }

    x_res = width;
    y_res = height;


    renderer = SDL_CreateRenderer(window, nullptr);


    if (!renderer) {
        printf("SDL3/SDL.h: renderer creation failed, Error: %s\n", SDL_GetError());
        return false;
    }

    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, 
    SDL_TEXTUREACCESS_STREAMING,
    x_res, y_res);

    if (!texture) {
        printf("SDL3/SDL.h: texture creation failed, Error: %s\n", SDL_GetError());
        return false;
    }

    framebuffer = (u32 *)malloc((x_res*y_res)<<2);
    memset(framebuffer, 0, width*height<<2);

    printf("rendering.h: created window successfully\n");
    created = true;
    return true;
} // mustn't use update before create




void Window_Display::update_screen(void) {
    SDL_UpdateTexture(texture, nullptr, framebuffer, x_res<<2);
    // update texture


    SDL_RenderClear(renderer);
    // clear renderer


    SDL_RenderTexture(
        renderer,
        texture,
        nullptr,
        nullptr
    );

    SDL_RenderPresent(renderer);

    // present texture
}




int update(int scale) {
    if (scale < 0 || scale == 0) {
        printf("rendering.h: invalid scale value\n");
        return 1;
    }

    if (!Window) {
        printf("rendering.h: window pointer is null\n");
        return 1;
    }

    if (!Window->created) {
        printf("rendering.h: window not created yet\n");
        return 1;
    }

    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 320; j++) {
            int start_x = j * scale;
            int start_y = i * scale;
            for (int g = 0; g < scale; g++) {
                for (int h = 0; h < scale; h++) {
                    Window->framebuffer[((start_y+g)*Window->x_res) + (start_x+h)] = framebuffer[(i * 320) + j];
                }
                    
            }
        }
    }

    Window->update_screen();
    return 0;
}