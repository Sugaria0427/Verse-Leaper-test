#include "Renderer.h"

void Renderer::draw()
{
    sceneManager->getCurrentScene()->draw();
    drawButton();
}


void Renderer::drawImage()
{
}

void Renderer::drawButton()
{
    for (Button* button : buttonVec) {
        button->draw(surf);
    }
}
