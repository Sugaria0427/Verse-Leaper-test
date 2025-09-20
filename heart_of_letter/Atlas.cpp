#include "Atlas.h"

Atlas::Atlas(SDL_Renderer* SDL_renderer, const char* path, int size) :size(size) {
    char path_file[256];
    for (size_t i = 0; i < size; i++) {
        sprintf_s(path_file, path, i);
        this->frameList.push_back(new Image(SDL_renderer, path_file));
    }
}

Atlas::~Atlas() {
    for (Image* img : frameList) {
        delete img;
    }
}

SDL_Texture* Atlas::getFrame(int frameCounter)
{
    if (frameCounter < 13) {
        return this->frameList[0]->getImgTexture();
    }
    else {
        return this->frameList[1]->getImgTexture();
    }
}
