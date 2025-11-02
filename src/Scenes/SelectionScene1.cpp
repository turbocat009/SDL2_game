#include "Scenes/SelectionScene1.hpp"
#include "Entity.hpp"
#include "Button.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <vector>

SelectionScene1::SelectionScene1(RenderWindow *win, SDL_Texture *bgTex)
    : bg(bgTex),
      window(win),
      whiteBackground(window->loadTexture("res/gfx/white-background.png")),
      defaultButtonTexture(window->loadTexture("res/gfx/whiteBTNBg.png")),
      hoverButtonTexture(window->loadTexture("res/gfx/whiteBTNBgHovered.png")),
      defaultButtonTextureBlack(window->loadTexture("res/gfx/blackBTNBg.png")),
      hoverButtonTextureBlack(window->loadTexture("res/gfx/blackBTNBgHovered.png")),
      goBackButton(Vector2f(25, window->getHeight() - 75), Vector2f(175, 50), defaultButtonTexture, "Go Back", 'b', false, false, false, getFont(), window),
      startButton(Vector2f(window->getWidth() - 175 - 25, window->getHeight() - 75), Vector2f(175, 50), defaultButtonTexture, "Continue", '+', false, true, false, getFont(), window),
      settings(Vector2f(window->getWidth() / 2 - 165, 325), Vector2f(325, 75), defaultButtonTextureBlack, "Controller Settings", ' ', true, false, true, getFont(), window),
      change(Vector2f(window->getWidth() / 2 - 165, 415), Vector2f(325, 75), defaultButtonTextureBlack, "Change Controller", ' ', true, false, true, getFont(), window)
{

    fontX = (window->getWidth() - 250) / 2;
    fontY = window->getHeight() - 100;
    inputImg = nullptr;

    for (int i = 0; i < 1024 / 64; i++) {
        for (int j = 0; j < 576 / 64; j++) {
            Entity andreu(Vector2f(i * 64, j * 64), Vector2f(64, 64), bg);
            entities.push_back(andreu);
        }
    }
}

void SelectionScene1::handleEvent(SDL_Event &ev, bool &running) {
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    SDL_Point mouse = {mx, my};
    if (ev.type == SDL_QUIT)
        running = false;
    if (ev.type == SDL_KEYDOWN) { 
        if (ev.key.keysym.scancode == SDL_SCANCODE_RETURN && continue_)
            start_ = true;
        if (ev.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
            running = false;
    }
    if (goBackButton.clicked(goBackButton.hovered(mouse), ev)) {
        back_ = true;
    }
    if (continue_) {
        if (startButton.clicked(startButton.hovered(mouse), ev)) {
            start_ = true;
        }
        if (settings.clicked(settings.hovered(mouse), ev)) {
            start_ = true;
        }
        if (change.clicked(change.hovered(mouse), ev)) {
            start_ = true;
        }
    }
}

void SelectionScene1::render()
{
    window->clear();
    for (Entity &e : entities)
        window->render(e, Vector2f(64, 64));

    Entity whiteBg(Vector2f(window->getWidth() / 2 - 200, 25), Vector2f(2110, 2615), whiteBackground);
    window->render(whiteBg, Vector2f(400, 500));

    SDL_Color white = {0, 0, 0, 255};
    window->renderText(getFont(), controllerType, white, window->getWidth() / 2 - 105, 75);

    Entity inputType(Vector2f(window->getWidth() / 2 - 200 + 75, 100), Vector2f(1024, 1024), inputImg);
    window->render(inputType, Vector2f(250, 250));

    /*window->render(goBackButton, Vector2f(175, 50));
    window->render(startButton, Vector2f(175, 50));*/

    goBackButton.Render(window->getRenderer());
    if(continue_) {
        settings.Render(window->getRenderer());
        change.Render(window->getRenderer());
        startButton.Render(window->getRenderer());
    }

    window->display();
}

void SelectionScene1::update(float dt)
{
    if (controllerType.empty()) {
        controllerType = "Controller Type";
    }
    fontY = (window->getHeight() - 100) + 10 * SDL_sin(SDL_GetTicks() * (3.14 / 1500));

    detectInput();
    startButton.Update(dt);
    goBackButton.Update(dt);
    buttonHovered();
}

void SelectionScene1::detectInput() {
    const Uint8 *keyState = SDL_GetKeyboardState(NULL);
    if (keyState[SDL_SCANCODE_RETURN]) {
        std::cout << "Enter key pressed!" << std::endl;
        inputImg = window->loadTexture("res/gfx/Controller.png");
        continue_ = true;
    }
}

void SelectionScene1::buttonHovered() {
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    SDL_Point mouse = {mx, my};
        if (startButton.hovered(mouse)) {
            startButton.setTexture(hoverButtonTexture);
        }
        else {
            startButton.setTexture(defaultButtonTexture);
        }
        if (goBackButton.hovered(mouse)) {
            goBackButton.setTexture(hoverButtonTexture);
        }
        else {
            goBackButton.setTexture(defaultButtonTexture);
        }
    
        if (settings.hovered(mouse)) {
            settings.setTexture(hoverButtonTextureBlack);
        }
        else {
            settings.setTexture(defaultButtonTextureBlack);
        }
        if (change.hovered(mouse)) {
            change.setTexture(hoverButtonTextureBlack);
        }
        else
        {
            change.setTexture(defaultButtonTextureBlack);
        }
    
    
}

