#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>

#include "Entity.hpp"

Entity::Entity(Vector2f p_pos, Vector2f p_size, SDL_Texture* p_tex) 
    :pos(p_pos), size(p_size), tex(p_tex) {
    currentFrame.x = 0;
    currentFrame.y = 0;
    currentFrame.w = size.x;
    currentFrame.h = size.y;

    collisionBox.x = static_cast<int>(p_pos.x);
    collisionBox.y = static_cast<int>(p_pos.y);
    collisionBox.w = static_cast<int>(p_size.x);
    collisionBox.h = static_cast<int>(p_size.y);
}

SDL_Texture* Entity::getTex() {
    return tex;
}

SDL_Rect Entity::getCurrentFrame() {
    return currentFrame;
}

void Entity::setCurrentFrame(int maxX, int maxY, bool repeat) {
    if((maxX - currentFrame.w) ==  currentFrame.x) {
        if ((maxY - currentFrame.h) == currentFrame.y) {
            if (repeat) {
                currentFrame.x = 0;
                currentFrame.y = 0;
            } else {
                return;
            }
        }
        else {
            currentFrame.x = 0;
            currentFrame.y += currentFrame.h;
        }
    }
    else {
        currentFrame.x += currentFrame.w;
    }
    
}

bool Entity::collidesWith(const Entity &other) {
    return SDL_HasIntersection(&collisionBox, &other.collisionBox);
}

void Entity::render(SDL_Renderer *renderer, SDL_Window *wind) {
    int winW, winH;
    SDL_GetWindowSize(wind, &winW, &winH);

    const int baseW = 1024;
    const int baseH = 576;

    float scaleX = (float)winW / baseW;
    float scaleY = (float)winH / baseH;
    float scale = std::min(scaleX, scaleY);

    float offsetX = (winW - (baseW * scale)) / 2;
    float offsetY = (winH - (baseH * scale)) / 2;

    SDL_Rect dest;
    dest.x = static_cast<int>(offsetX + pos.x * scale);
    dest.y = static_cast<int>(offsetY + pos.y * scale);
    dest.w = static_cast<int>(size.x * scale);
    dest.h = static_cast<int>(size.y * scale);
    SDL_RenderCopy(renderer, tex, nullptr, &dest);
}

void Entity::destroy() {
    /*if (tex) {
        SDL_DestroyTexture(tex);
        tex = nullptr;
    }*/
    pos.x = -1000.0f;
    pos.y = -1000.0f;

}