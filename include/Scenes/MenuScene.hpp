#pragma once
#include "Scenes/Scene.hpp"
#include "RenderWindow.hpp"
#include "Entity.hpp"
#include "Button.hpp"
#include "PopUP.hpp"

class MenuScene : public Scene {
    public:
        MenuScene(RenderWindow *win, SDL_Texture *bgTex);
        void handleEvent(SDL_Event &ev, bool &running) override;
        void update(float dt) override;
        void render() override;
        bool startRequested() const { return start_; }

    private:
        RenderWindow *window;
        SDL_Texture *bg;
        SDL_Texture *menuImg;
        SDL_Texture *btnTex;
        SDL_Texture *btnTexHovered;
        SDL_Texture *popUpTex;
        Entity Menu;
        PopUP settingsPopUP;
        PopUP multiplayerPopUP;
        Button singleplayerBtn;
        Button multiplayerBtn;
        Button settingsBtn;
        Button exitBtn;
        bool start_ = false;
        int fontX;
        int fontY;
        bool continue_;
        void buttonHovered();
};