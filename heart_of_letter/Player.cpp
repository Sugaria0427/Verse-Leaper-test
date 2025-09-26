#include "Player.h"

extern Camera* camera;

void Player::decreaseHP(int _damage){
    HP-= _damage;
    if (HP < 0) {
        HP = 0;
    }
}

void Player::draw(SDL_Renderer* SDL_renderer) {
    GameObject::draw(SDL_renderer);
    SDL_Rect bgRect = {0, 0, 100, 10 };
    SDL_Rect hpRect = { bgRect.x, bgRect.y, (int)(bgRect.w * ((float)getHP() / 10)), bgRect.h };
    SDL_SetRenderDrawColor(SDL_renderer, 255, 0, 0, 255); // ºìÉ«±³¾°
    SDL_RenderFillRect(SDL_renderer, &bgRect);
    SDL_SetRenderDrawColor(SDL_renderer, 0, 255, 0, 255); // ÂÌÉ«ÑªÌõ
    SDL_RenderFillRect(SDL_renderer, &hpRect);
}