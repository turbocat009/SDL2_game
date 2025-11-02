#pragma once
#include "Entity.hpp"
#include "Player.hpp"
#include "RenderWindow.hpp"

class Button : public Entity {
    public:
        Button(Vector2f p_pos, Vector2f p_size, SDL_Texture *p_tex, std::string p_text, char p_button, bool bW, bool leftIMG, bool isCentered, TTF_Font *font, RenderWindow *win);
        void Update(float deltaTime);
        void Render(SDL_Renderer *renderer);
        void checkCollisions(Player &player);
        void setFont(TTF_Font *f) { m_font = f; }
        TTF_Font *getFont() const { return m_font; }
        bool hovered(SDL_Point mousePos);
        void setTexture(SDL_Texture *texture) { tex = texture; }
        bool clicked(bool hovered, SDL_Event &ev);
    private:
        SDL_Window *wind;
        RenderWindow *window;
        std::string text;
        TTF_Font *m_font;
        char button;
        SDL_Texture *ButtonTypes[6];
        SDL_Texture *Buttonn;
        SDL_Color b_color;
        bool black;
        bool left;
        bool centered;
};