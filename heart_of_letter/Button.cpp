#include "Button.h"
void Button::draw(SDL_Surface* target) {
    if (target == nullptr) return; 
    SDL_Rect rect = {
        getX(), 
        getY(), 
        getWidth(),
        getHeight()
    };

    Uint32 color = SDL_MapRGB(target->format,150, 150, 150);
    if (is_hover) {
        color = SDL_MapRGB(target->format, 200, 200, 200);
    }
    SDL_FillRect(target, &rect, color);
}
Button::Name Button::check_button(int mouseX, int mouseY, std::vector<Button*>& buttons) const {
    SDL_Point mousePoint = { mouseX, mouseY };

    for (Button* button : buttons) {
        SDL_Rect buttonRect = {
            button->getX(),
            button->getY(),
            button->getWidth(),
            button->getHeight()
        };

        if (SDL_PointInRect(&mousePoint, &buttonRect)) {
            return button->get_button_name();
        }
    }
    return Name::Null;
}