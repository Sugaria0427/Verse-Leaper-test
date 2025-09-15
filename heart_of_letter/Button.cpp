#include "Button.h"

void Button::draw(SDL_Renderer* SDL_renderer) {
    if (isHover) {
        drawButton(SDL_renderer); //只在hover状态下绘制
    }
}

void Button::drawButton(SDL_Renderer* SDL_renderer) {
    SDL_Texture* buttonTexture = buttonImage->getImgTextrue();
    
    SDL_Rect destRect = { getX(), getY(), getWidth(), getHeight() };

    int renderResult = SDL_RenderCopy(SDL_renderer, buttonTexture, NULL, &destRect);
    // 创建失败
    if (renderResult != 0) {
        SDL_Log("SDL_RenderCopy failed: %s", SDL_GetError());
    }
}

bool Button::isMouseOn(SDL_Event event)
{
    SDL_Point mousePoint = { event.motion.x, event.motion.y };

    SDL_Rect buttonRect = {
        this->getX(),
        this->getY(),
        this->getWidth(),
        this->getHeight()
    };
    isHover = SDL_PointInRect(&mousePoint, &buttonRect);
    return isHover;
}

Button::Name Button::checkMouseOnButtonVec(SDL_Event event, std::vector<Button*>& buttons) {
    for (Button* button : buttons) {
        if (button->isMouseOn(event)) {
            return button->name;
        }
    }
    return Name::Null;
}
