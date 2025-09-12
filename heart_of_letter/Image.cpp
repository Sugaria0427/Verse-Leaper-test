#include "Image.h"

SDL_Surface* Image::getSurf()
{
    SDL_Surface* bmp_surf = SDL_LoadBMP_RW(rw, 1);
    if (!bmp_surf) {
        SDL_Log("Œﬁ∑®º”‘ÿBMP: %s\n", SDL_GetError());
    }
    return bmp_surf;
}
