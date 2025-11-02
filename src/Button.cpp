#include "Button.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

Button::Button(Vector2f p_pos, Vector2f p_size, SDL_Texture *p_tex, std::string p_text, char p_button, bool bW, bool leftIMG, bool isCentered, TTF_Font *font, RenderWindow *win)
    : Entity(p_pos, p_size, p_tex), window(win), text(p_text), button(p_button), black(bW), left(leftIMG), centered(isCentered)
{
    m_font = window->loadFont("res/fonts/myraidpro.ttf", 28);

    ButtonTypes[0] = window->loadTexture("res/gfx/Buttons/ButtonA.png");
    ButtonTypes[1] = window->loadTexture("res/gfx/Buttons/ButtonB.png");
    ButtonTypes[2] = window->loadTexture("res/gfx/Buttons/ButtonX.png");
    ButtonTypes[3] = window->loadTexture("res/gfx/Buttons/ButtonY.png");
    ButtonTypes[4] = window->loadTexture("res/gfx/Buttons/Button+.png");
    ButtonTypes[5] = window->loadTexture("res/gfx/Buttons/Button-.png");

    switch (button) {
        case 'a':
            Buttonn = ButtonTypes[0];
            break;
        case 'b':
            Buttonn = ButtonTypes[1];
            break;
        case 'x':
            Buttonn = ButtonTypes[2];
            break;
        case 'y':
            Buttonn = ButtonTypes[3];
            break;
        case '+':
            Buttonn = ButtonTypes[4];
            break;
        case '-':
            Buttonn = ButtonTypes[5];
            break;
        case ' ':
            Buttonn = nullptr;
            break; 
        default:
            Buttonn = window->loadTexture("res/gfx/default.png");
            break;
    }

    wind = window->getWindow();
}

void Button::Update(float deltaTime) {
    Entity::update();

}

void Button::Render(SDL_Renderer *renderer) {
    Entity::render(renderer, wind);

    int winW, winH;
    SDL_GetWindowSize(wind, &winW, &winH);

    const int baseW = 1024;
    const int baseH = 576;

    float scaleX = (float)winW / baseW;
    float scaleY = (float)winH / baseH;
    float scale = std::min(scaleX, scaleY);

    float offsetX = (winW - (baseW * scale)) / 2;
    float offsetY = (winH - (baseH * scale)) / 2;

    if (!m_font)
        std::cerr << "Font not loaded!" << std::endl;

    if (!left){
        if(!centered) {
            SDL_Rect src;
            src.x = 0;
            src.y = 0;
            src.w = 128;
            src.h = 128;
    
            SDL_Rect dst;
            dst.x = offsetX + pos.x * scale + 15 * scale;
            dst.y = offsetY + pos.y * scale + (size.y / 2 - 16)*scale;
            dst.w = 32*scale;
            dst.h = 32*scale;
            SDL_RenderCopy(renderer, Buttonn, &src, &dst);
    
            if (black)
                b_color = {255, 255, 255, 255};
            else
                b_color = {0, 0, 0, 255};
    
            window->renderText(m_font, text, b_color, pos.x + 52, pos.y + size.y / 2 - 12);
        }
        if(centered) {
            SDL_Rect src;
            src.x = 0;
            src.y = 0;
            src.w = 128;
            src.h = 128;

            SDL_Rect dst;
            dst.x = offsetX + pos.x * scale + 15 * scale;
            dst.y = offsetY + pos.y * scale + (size.y / 2 - 16) * scale;
            dst.w = 32 * scale;
            dst.h = 32 * scale;
            SDL_RenderCopy(renderer, Buttonn, &src, &dst);

            if (black)
                b_color = {255, 255, 255, 255};
            else
                b_color = {0, 0, 0, 255};

            window->renderText(m_font, text, b_color, pos.x + size.x / 2 - text.length() * 6.5f , pos.y + size.y / 2 - 12);
        }
    }

    if (left)
    {
        SDL_Rect src;
        src.x = 0;
        src.y = 0;
        src.w = 128;
        src.h = 128;

        SDL_Rect dst;
        dst.x = offsetX + pos.x * scale + 130 * scale;
        dst.y = offsetY + pos.y * scale + (size.y / 2 - 16) * scale;
        dst.w = 32 * scale;
        dst.h = 32 * scale;
        SDL_RenderCopy(renderer, Buttonn, &src, &dst);

        if (black)
            b_color = {255, 255, 255, 255};
        else
            b_color = {0, 0, 0, 255};

        window->renderText(m_font, text, b_color, pos.x + 10, pos.y + size.y / 2 - 12);
    }
}

void Button::checkCollisions(Player &player) {
    if (this->collidesWith(player)) {
        std::cout << "Collision detected between Button and Player!" << std::endl;
        this->destroy();
        pos.x = rand() % 500;
        pos.y = rand() % 500;
        player.setMaxSpeed(400.0f);
    }
}

bool Button::hovered(SDL_Point mousePos) {
    SDL_Rect buttonRect = { static_cast<int>(pos.x), static_cast<int>(pos.y),
                            static_cast<int>(size.x), static_cast<int>(size.y) };
    return SDL_PointInRect(&mousePos, &buttonRect);
}

bool Button::clicked(bool hovered, SDL_Event &ev) {
    if (hovered) {
        if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) 
            return 1;
        return 0;
    }
    return 0;
}
