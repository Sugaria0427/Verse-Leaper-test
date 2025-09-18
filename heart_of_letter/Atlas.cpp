#include "Atlas.h"

Atlas::Atlas(SDL_Renderer* renderer, const char* path, int num) : renderer(renderer) {
    char path_file[256];
    for (size_t i = 0; i < num; i++) {
        sprintf_s(path_file, path, i);
        SDL_Surface* surf = SDL_LoadBMP(path_file);
        if (surf == nullptr) {
            printf("Failed to load BMP: %s, error: %s\n", path_file, SDL_GetError());
            continue;
        }
        // ×ª»»ÎªÎÆÀí
        SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_FreeSurface(surf);
        if (tex == nullptr) {
            printf("Failed to create texture: %s, error: %s\n", path_file, SDL_GetError());
            continue;
        }
        this->frame_list.push_back(tex);
    }
}

Atlas::~Atlas() {
    for (SDL_Texture* tex : frame_list) {
        SDL_DestroyTexture(tex);
    }
}