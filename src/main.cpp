#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <filesystem>

#include "RenderWindow.hpp"
#include "Entity.hpp"
#include "Math.hpp"
#include "Utils.hpp"
#include "Player.hpp"
#include "Debug.hpp"

#include "Scenes/Scene.hpp"
#include "Scenes/MenuScene.hpp"
#include "Scenes/GameScene.hpp"
#include "Scenes/SelectionScene1.hpp"

int main(int argc, char *argv[]) {
    if (argc > 1) {
        debug::setDebugOptions(argc, argv);
    }
    if(SDL_Init(SDL_INIT_VIDEO) > 0)
        std::cout << "SDL_Init failed:" << SDL_GetError() << std::endl;

    if (!(IMG_Init(IMG_INIT_PNG)))
        std::cout << "IMG_Init failed:" << SDL_GetError() << std::endl;

    if (TTF_Init() == -1)
        std::cout << "TTF_Init failed:" << TTF_GetError() << std::endl;

    RenderWindow window("Game v1.0", 1024, 576);

    TTF_Font* font = window.loadFont("res/fonts/montserrat.ttf", 24);
    TTF_SetFontStyle(font, TTF_STYLE_NORMAL);

    TTF_Font *menuFont = window.loadFont("res/fonts/myraidpro.ttf", 32);

    SDL_Texture *defTexture = window.loadTexture("res/gfx/default.png");
    SDL_Texture *playerTexture = window.loadTexture("res/gfx/player.png");
    SDL_Texture *gunTexture = window.loadTexture("res/gfx/gun.png");

    Scene *scene = new MenuScene(&window, gunTexture);
    scene->setFont(font);

    /*     Entity entities[3] = {Entity(0, 0, defTexture),
                              Entity(64, 0, defTexture),
                              Entity(0, 64, defTexture)}; */

    /*std::vector<Entity> entities;

    for (int i = 0; i < 1024 / 64; i++)
    {
        for (int j = 0; j < 576 / 64; j++)
        {
            Entity andreu(Vector2f(i * 64, j * 64), Vector2f(64, 64), defTexture);
            //andreu.moveEntity(deltaTime);
            entities.push_back(andreu);
        }
    }*/


    /*Player player(Vector2f(100, 100), Vector2f(42, 42), playerTexture);
    player.setGunTexture(gunTexture);*/

    bool gameRunning = true;

    SDL_Event event;
    DeltaTimer timer;

    const float timeStep = 0.01f;
    float accumulator = 0.0f;
    float currentTime = utils::hireTimeInSeconds();

    while (gameRunning) {
        int startTicks = SDL_GetTicks();

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                gameRunning = false;
            }
            scene->handleEvent(event, gameRunning);
        }

        timer.update();
        float deltaTime = timer.getDeltaTime();
        scene->update(deltaTime);

        if (MenuScene *m = dynamic_cast<MenuScene *>(scene)) {
            if (m->startRequested()) {
                delete scene;
                scene = new SelectionScene1(&window, defTexture);
                scene->setFont(menuFont);
                continue;
            }
        }

        if (SelectionScene1 *m = dynamic_cast<SelectionScene1 *>(scene)) {
            if (m->startRequestedContinue()) {
                delete scene;
                scene = new GameScene(&window, defTexture, playerTexture, gunTexture);
                scene->setFont(menuFont);
                continue;
            }
            if (m->startRequestedBack()) {
                delete scene;
                scene = new MenuScene(&window, defTexture);
                scene->setFont(font);
                continue;
            }
        }

        scene->render();


        utils::showFPS(window.getWindow());

        int frameTicks = SDL_GetTicks() - startTicks;
        int refreshRate = window.getRefreshRate();
        if (refreshRate > 0 && frameTicks < 1000 / refreshRate) {
            SDL_Delay((1000 / refreshRate) - frameTicks);
        }
    }
    delete scene;

    window.cleanUp();
    TTF_CloseFont(font);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}