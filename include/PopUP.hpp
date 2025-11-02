#pragma once
#include "Entity.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "Player.hpp"
#include "Button.hpp"
#include "RenderWindow.hpp"

class PopUP : public Entity {
    public:
        PopUP(Vector2f p_pos, Vector2f p_size, SDL_Texture *p_tex, RenderWindow *win, TTF_Font *font);
        void Update(float deltaTime, SDL_Renderer *renderer);
        void Render(SDL_Renderer *renderer, SDL_Window *wind);
        void checkCollisions(Player &player);
    private:
        RenderWindow *window;
        SDL_Texture *buttonTex;
        SDL_Texture *buttonTexHover;
        Button continueBtn;
        TTF_Font *myFont;
};