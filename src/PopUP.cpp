#include "PopUP.hpp"
#include <SDL2/SDL.h>

PopUP::PopUP(Vector2f p_pos, Vector2f p_size, SDL_Texture *p_tex, RenderWindow *win, TTF_Font *font)
    : Entity(p_pos, p_size, p_tex), 
      window(win),
      buttonTex(window->loadTexture("res/gfx/blackBTNBg.png")),
      buttonTexHover(window->loadTexture("res/gfx/blackBTNBgHovered.png")),
      continueBtn(Vector2f(0, 0), Vector2f(100, 50), buttonTex, "Continue", ' ', true, false, true, myFont, window),
      myFont(font)
{
}

void PopUP::Update(float deltaTime, SDL_Renderer *renderer) {
    Entity::update();
    continueBtn.Render(renderer);
}

void PopUP::Render(SDL_Renderer *renderer, SDL_Window *wind) {
    Entity::render(renderer, wind);
}

void PopUP::checkCollisions(Player &player) {
    if (this->collidesWith(player)) {
        std::cout << "Collision detected between Object and Player!" << std::endl;
        this->destroy();
        pos.x = rand() % 500;
        pos.y = rand() % 500;
        player.setMaxSpeed(400.0f);
    }
}
