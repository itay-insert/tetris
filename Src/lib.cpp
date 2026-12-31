#include "uint.hpp"
#include "SDL3/SDL.h"


u8 previous = 0;
bool rep = false;
bool pressed = false;

u8 read_key(bool ascii, bool wait) {
    do { 
        const bool *keys = SDL_GetKeyboardState(nullptr);
   
        for (int i = 0; i < SDL_SCANCODE_COUNT; i++) {
            if (keys[i] && ((((u8)i) != previous) || rep)) {
                previous = (u8)i;
                return (u8)i;
            } else if (keys[i] && ((u8)i) == previous) {
                int delay = 135;
                if (i != SDL_SCANCODE_DOWN)
                    return 0;
               
                
                SDL_Delay(delay);
                rep = true;
                u8 key = read_key(false, false);
                rep = false;
                return key;
            }
        }

    } while (wait);

    previous = 0;
    return 0; // no key
}