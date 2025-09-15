#include "Button.h"
void Button::draw(SDL_Surface* target) {
    if (target == nullptr) return; 
    SDL_Rect rect = {
        getX(), 
        getY(), 
        getWidth(),
        getHeight()
    };

    Uint32 color;
    if (isHover) {
        color = SDL_MapRGB(target->format, 200, 200, 200);
    }
    else {
        color = SDL_MapRGB(target->format, 150, 150, 150);
    }
    SDL_FillRect(target, &rect, color);
}

void Button::draw(SDL_Renderer* SDL_renderer) {
    if (isHover) {

    }
    else {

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
