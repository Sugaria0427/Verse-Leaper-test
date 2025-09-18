#include "Atlas.h"

Atlas::Atlas(SDL_Renderer* SDL_renderer, const char* path, int size) :size(size) {
    char path_file[256];
    for (size_t i = 0; i < size; i++) {
        sprintf_s(path_file, path, i);
        SDL_Surface* surf = SDL_LoadBMP(path_file);
        if (surf == nullptr) {
            printf("Failed to load BMP: %s, error: %s\n", path_file, SDL_GetError());
            continue;
        }
        // ×ª»»ÎªÎÆÀí
        SDL_Texture* tex = SDL_CreateTextureFromSurface(SDL_renderer, surf);
        SDL_FreeSurface(surf);
        if (tex == nullptr) {
            printf("Failed to create texture: %s, error: %s\n", path_file, SDL_GetError());
            continue;
        }
        this->frameList.push_back(tex);
    }
}

Atlas::~Atlas() {
    for (SDL_Texture* tex : frameList) {
        SDL_DestroyTexture(tex);
    }
}

SDL_Texture* Atlas::getFrame(int frameCounter)
{
    if (frameCounter < 13) {
        return this->frameList[0];
    }
    else {
        return this->frameList[1];
    }
}
