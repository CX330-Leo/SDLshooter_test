#ifndef OBJECT_H
#define OBJECT_H

#include <SDL.h>
struct Player 
{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    int width = 0;
    int height = 0; 
    int speed = 500;
    Uint32 coolDown = 300;
    Uint32 LastShootTime = 0;
    int currentHealth = 5;
};


struct Enemy
{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    int width = 0;
    int height = 0; 
    int speed = 200;
     Uint32 coolDown = 2000;
    Uint32 LastShootTime = 0;
    int currentHealth = 1;
};


struct ProjectilePlayer
{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    int width = 0;
    int height = 0;  
    int speed = 300;
    int damage = 1;

    
};

struct ProjectileEnemy
{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    SDL_FPoint direction = {0, 0};
    int width = 0;
    int height = 0;  
    int speed = 500;
    int damage = 1;
};

struct Explosion
{
    SDL_Texture* texture = nullptr;
    SDL_FPoint position = {0, 0};
    int width = 0;
    int height = 0;  
    int currentFrame = 0;
    int totalFrame = 0;
    Uint32 stratTime = 0;
    Uint32 FPS = 10;    
};



#endif // OBJECT_H