#pragma once
#include "Scenes/Scene.hpp"
#include "RenderWindow.hpp"
#include "Button.hpp"

#include <string>


class SelectionScene1 : public Scene
{
public:
    SelectionScene1(RenderWindow *win, SDL_Texture *bgTex);
    void handleEvent(SDL_Event &ev, bool &running) override;
    void render() override;
    void update(float dt) override;
    bool startRequestedContinue() const { return start_; }
    bool startRequestedBack() const { return back_; }
    void detectInput();
    SDL_Texture *bg;
    void buttonHovered();
private:
    RenderWindow *window;
    SDL_Texture *whiteBackground;
    SDL_Texture *defaultButtonTexture;
    SDL_Texture *hoverButtonTexture;
    SDL_Texture *defaultButtonTextureBlack;
    SDL_Texture *hoverButtonTextureBlack;
    bool start_ = false;
    bool back_ = false;
    int fontX;
    int fontY;
    std::string controllerType;
    SDL_Texture *inputImg;
    std::vector<Entity> entities;
    Button goBackButton;
    Button startButton;
    Button settings;
    Button change;
    bool continue_ = false;
};