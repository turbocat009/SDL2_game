#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <string>

#include "RenderWindow.hpp"
#include "Entity.hpp"

RenderWindow::RenderWindow(const char *p_title, int p_w, int p_h)
    : window(nullptr), renderer(nullptr), width(p_w), height(p_h)
{
    window = SDL_CreateWindow(p_title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, p_w, p_h, SDL_WINDOW_RESIZABLE);

    if (window == nullptr)
        std::cout << "Window failed to init. Error: " << SDL_GetError() << std::endl;

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
}

SDL_Texture* RenderWindow::loadTexture(const char* p_filePath) {
    SDL_Texture* texture = NULL;
    texture = IMG_LoadTexture(renderer, p_filePath);

    if (texture == NULL)
        std::cout << "Failed to load texture. Error: " << SDL_GetError() << std::endl;

    return texture;
}

TTF_Font* RenderWindow::loadFont(const char* p_filePath, int p_size) {
    TTF_Font* font = TTF_OpenFont(p_filePath, p_size);
    if (font == nullptr) {
        std::cout << "Failed to load font. Error: " << TTF_GetError() << std::endl;
    }
    return font;
}

int RenderWindow::getRefreshRate() {
    int displayIndex = SDL_GetWindowDisplayIndex(window);

    SDL_DisplayMode mode;

    SDL_GetDisplayMode(displayIndex, 0, &mode);

    return mode.refresh_rate;
}

void RenderWindow::cleanUp() {
    SDL_DestroyWindow(window);
}

void RenderWindow::clear() {
    SDL_RenderClear(renderer);
}

void RenderWindow::render(Entity &p_entity, Vector2f p_size)
{
    int winW, winH;
    SDL_GetWindowSize(window, &winW, &winH);

    const int baseW = 1024;
    const int baseH = 576;

    float scaleX = (float)winW / baseW;
    float scaleY = (float)winH / baseH;
    float scale = std::min(scaleX, scaleY);

    SDL_Rect src;
    src.x = p_entity.getCurrentFrame().x;
    src.y = p_entity.getCurrentFrame().y;
    src.w = p_entity.getCurrentFrame().w;
    src.h = p_entity.getCurrentFrame().h;

    SDL_Rect dst;
    float offsetX = (winW - (baseW * scale)) / 2;
    float offsetY = (winH - (baseH * scale)) / 2;
    dst.x = offsetX + p_entity.getPos().x * scale;
    dst.y = offsetY + p_entity.getPos().y * scale;
    dst.w = p_size.x * scale;
    dst.h = p_size.y * scale;

    SDL_RenderCopy(renderer, p_entity.getTex(), &src, &dst);
}

void RenderWindow::display() {
    SDL_RenderPresent(renderer);
}

SDL_Window *RenderWindow::getWindow() const {
    return window;
}

SDL_Texture *RenderWindow::createTextTexture(TTF_Font *font, const std::string &text, SDL_Color color) {
    if (!font || !renderer)
        return nullptr;
    SDL_Surface *surf = TTF_RenderUTF8_Blended(font, text.c_str(), color);
    if (!surf)
        return nullptr;
    SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
    return tex;
}

void RenderWindow::renderText(TTF_Font *font, const std::string &text, SDL_Color color, int x, int y) {
    int winW, winH;
    SDL_GetWindowSize(window, &winW, &winH);

    const int baseW = 1024;
    const int baseH = 576;

    float scaleX = (float)winW / baseW;
    float scaleY = (float)winH / baseH;
    float scale = std::min(scaleX, scaleY);

    SDL_Texture *tex = createTextTexture(font, text, color);
    if (!tex || tex == nullptr)
        return;

    float offsetX = (winW - (baseW * scale)) / 2;
    float offsetY = (winH - (baseH * scale)) / 2;
    SDL_Rect dst;
    SDL_QueryTexture(tex, nullptr, nullptr, &dst.w, &dst.h);
    dst.x = offsetX + x * scale;
    dst.y = offsetY + y * scale;
    dst.w = static_cast<int>(dst.w * scale);
    dst.h = static_cast<int>(dst.h * scale);
    SDL_RenderCopy(renderer, tex, nullptr, &dst);
    SDL_DestroyTexture(tex);
}