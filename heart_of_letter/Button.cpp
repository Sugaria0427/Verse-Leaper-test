#include "Button.h"
void Button::draw(SDL_Surface* target) {
    if (target == nullptr) return; 
    SDL_Rect rect = {
        getX(), 
        getY(), 
        getWidth(),
        getHeight()
    };

    Uint32 color = SDL_MapRGB(
        target->format,
        150, 150, 150 
    );

    SDL_FillRect(target, &rect, color);
}