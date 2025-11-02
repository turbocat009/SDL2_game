#include "Scenes/MenuScene.hpp"
#include "Button.hpp"
#include <SDL2/SDL.h>

MenuScene::MenuScene(RenderWindow *win, SDL_Texture *bgTex)
    : window(win), bg(bgTex),
      menuImg(window->loadTexture("res/gfx/MainMenu.png")),
      btnTex(window->loadTexture("res/gfx/blackBTNBg.png")),
      btnTexHovered(window->loadTexture("res/gfx/blackBTNBgHovered.png")),
      popUpTex(window->loadTexture("res/gfx/PopUP.png")),
      Menu(Vector2f(window->getWidth() / 2 - 125, window->getHeight() / 2 + 25), Vector2f(512, 512), menuImg),
      settingsPopUP(Vector2f(100, 100), Vector2f(960, 540), popUpTex, window, getFont()),
      multiplayerPopUP(Vector2f(0, 0), Vector2f(960, 540), popUpTex, window, getFont()),
      singleplayerBtn(Vector2f(window->getWidth() / 2 - 100, window->getHeight() / 2 + 40), Vector2f(200, 50), btnTex, "Singleplayer", ' ', true, false, true, getFont(), window),
      multiplayerBtn(Vector2f(window->getWidth() / 2 - 100, window->getHeight() / 2 + 40 + 58), Vector2f(200, 50), btnTex, "Multiplayer", ' ', true, false, true, getFont(), window),
      settingsBtn(Vector2f(window->getWidth() / 2 - 100, window->getHeight() / 2 + 40 + 58 * 2), Vector2f(200, 50), btnTex, "Settings", ' ', true, false, true, getFont(), window),
      exitBtn(Vector2f(window->getWidth() / 2 - 100, window->getHeight() / 2 + 40 + 58 * 3), Vector2f(200, 50), btnTex, "Exit", ' ', true, false, true, getFont(), window)

{
    fontX = (window->getWidth() - 250) / 2;
    fontY = window->getHeight() - 100;
}

void MenuScene::handleEvent(SDL_Event &ev, bool &running) {
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    SDL_Point mouse = {mx, my};
    if (ev.type == SDL_QUIT)
        running = false;
    if (ev.type == SDL_KEYDOWN) {
        if (ev.key.keysym.scancode == SDL_SCANCODE_RETURN && continue_)
            start_ = true;
        if (ev.key.keysym.scancode == SDL_SCANCODE_RETURN && !continue_)
            continue_ = true;
        if (ev.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
            running = false;
    }
    if (continue_) {
        if (singleplayerBtn.clicked(singleplayerBtn.hovered(mouse), ev)) {
            start_ = true;
        }
        if (multiplayerBtn.clicked(multiplayerBtn.hovered(mouse), ev)) {
            std::cout << "Shout out! " << std::endl << "Do You Think I'll do a multiplayer mode" << std::endl;
            multiplayerPopUP.setCurrentFrame(3840, 1080, false);
        }
        if (settingsBtn.clicked(settingsBtn.hovered(mouse), ev)) {
            std::cout << "Silence " << std::endl
                      << "You're a fu***g pice of shit" << std::endl;
            settingsPopUP.setCurrentFrame(3840, 1080, false);
        }
        if (exitBtn.clicked(exitBtn.hovered(mouse), ev)) {
            running = false;
        }
    }
    if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT && !continue_) {
        continue_ = true;
    }
}

void MenuScene::update(float dt) {
    fontY = (window->getHeight() - 100) + 10 * SDL_sin(SDL_GetTicks() * (3.14 / 1500));

    if (continue_)
        Menu.setCurrentFrame(2048, 1024, false);

    buttonHovered();
}

void MenuScene::render() {
    window->clear();
    //if (bg) {
        //SDL_Rect r{0, 0, window->getWidth(), window->getHeight()};
        //SDL_RenderCopy(window->getRenderer(), bg, nullptr, &r);
    //}
    if (continue_) {
        window->render(Menu, Vector2f(250, 250));
        singleplayerBtn.Render(window->getRenderer());
        multiplayerBtn.Render(window->getRenderer());
        settingsBtn.Render(window->getRenderer());
        exitBtn.Render(window->getRenderer());
    }
    SDL_Color white = {255, 255, 255, 255};
    window->render(settingsPopUP, Vector2f(500, 300));
    window->render(multiplayerPopUP, Vector2f(500, 300));

    if (!continue_)
        window->renderText(getFont(), "Press any key to start", white, fontX, fontY);

    window->display();

 
}

void MenuScene::buttonHovered() {
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    SDL_Point mouse = {mx, my};

    if (singleplayerBtn.hovered(mouse)) {
        singleplayerBtn.setTexture(btnTexHovered);
    }
    else {
        singleplayerBtn.setTexture(btnTex);
    }

    if (multiplayerBtn.hovered(mouse)) {
        multiplayerBtn.setTexture(btnTexHovered);
    }
    else {
        multiplayerBtn.setTexture(btnTex);
    }

    if (settingsBtn.hovered(mouse)) {
        settingsBtn.setTexture(btnTexHovered);
    }
    else {
        settingsBtn.setTexture(btnTex);
    }

    if (exitBtn.hovered(mouse)) {
        exitBtn.setTexture(btnTexHovered);
    }
    else {
        exitBtn.setTexture(btnTex);
    }
}