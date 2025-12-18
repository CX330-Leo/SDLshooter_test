#include "SceneMain.h"
#include "Game.h"
#include <SDL.h>
#include <SDL_image.h>
#include <random>
#include <string>

SceneMain::SceneMain() : game(Game::getInstance())
{
}

SceneMain::~SceneMain()
{
}

void SceneMain::update(float deltaTime)
{
    keyboardControl(deltaTime);
    updatePlayerProjectiles(deltaTime);
    spawEnemy();
    updateEnemies(deltaTime);
    updateEnemyProjectiles(deltaTime);
    updatePlayer(deltaTime);
    updateExplosions(deltaTime);;
}

void SceneMain::render()
{  
    //渲染玩家子弹
    renderPlayerProjectiles();
    //渲染敌机子弹
    renderEnemyProjectiles();
    //渲染玩家
   if(!isDead)
   {
        SDL_Rect playerRect = { static_cast<int>(player.position.x), 
                            static_cast<int>(player.position.y), 
                            player.width, 
                            player.height };
         SDL_RenderCopy(game.getRenderer(), player.texture, NULL, &playerRect); 
   }

    //渲染敌机
    renderEnemies();
    //渲染爆炸
    renderExplosions();
    //渲染ui
    renderui();
}

void SceneMain::handleEvent(SDL_Event *event)
{
}

void SceneMain::init()
{
    std::random_device rd;
    gen = std::mt19937(rd()); 
    dis = std::uniform_real_distribution<float>(0.0f, 1.0f);

    //读取ui Health
    uiHealth = IMG_LoadTexture(game.getRenderer(), "assets/image/Health UI Black.png");

    //初始化玩家
    player.texture = IMG_LoadTexture(game.getRenderer(), "assets/image/SpaceShip.png");
    if (player.texture == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Failed to load texture: %s", IMG_GetError());
    }
    SDL_QueryTexture(player.texture, NULL, NULL, &player.width, &player.height);
    player.width /=4;
    player.height /=4;
    player.position.x = game.getWindowWidth() / 2 - player.width / 2;
    player.position.y = game.getWindowHeight() - player.height ;

    //初始化字体
    ScoreFont = TTF_OpenFont("assets/font/VonwaonBitmap-12px.ttf", 24);

    //初始化模板
     projectilePlayerTemplate.texture  =  IMG_LoadTexture(game.getRenderer(), "assets/image/laser-1.png");
    SDL_QueryTexture( projectilePlayerTemplate.texture, NULL, NULL, & projectilePlayerTemplate.width, & projectilePlayerTemplate.height);
     projectilePlayerTemplate.width /= 4;
     projectilePlayerTemplate.height /= 4;

     enemyTemplate.texture  =  IMG_LoadTexture(game.getRenderer(), "assets/image/insect-1.png");
     SDL_QueryTexture( enemyTemplate.texture, NULL, NULL, & enemyTemplate.width, & enemyTemplate.height);
     enemyTemplate.width /= 4;
     enemyTemplate.height /= 4;

    projectileEnemyTemplate.texture  =  IMG_LoadTexture(game.getRenderer(), "assets/image/bullet-1.png");
    SDL_QueryTexture( projectileEnemyTemplate.texture, NULL, NULL, & projectileEnemyTemplate.width, & projectileEnemyTemplate.height);
     projectileEnemyTemplate.width /= 4;
     projectileEnemyTemplate.height /= 4;

     explosionTemplate.texture  =  IMG_LoadTexture(game.getRenderer(), "assets/effect/explosion.png");
     SDL_QueryTexture( explosionTemplate.texture, NULL, NULL, & explosionTemplate.width, & explosionTemplate.height);
     explosionTemplate.totalFrame = explosionTemplate.width / explosionTemplate.height;
     explosionTemplate.width = explosionTemplate.height;



}

void SceneMain::clean()
{   
    //清理键盘状态
    SDL_ResetKeyboard();

    //清理容器
    for (auto &projectile : projectilesPlayer)
    {
        if (projectile != nullptr)
        {
            delete projectile;
            projectile = nullptr;
        }
    }
    projectilesPlayer.clear();
    //清理敌机
    for (auto &enemy : enemies)
    {
        if (enemy != nullptr)
        {
            delete enemy;
            enemy = nullptr;
        }
    }
    enemies.clear();
    //清理敌机子弹
    for (auto &projectile : projectilesEnemy)
    {
        if (projectile != nullptr)
        {
            delete projectile;
            projectile = nullptr;
        }
    }
    projectilesEnemy.clear();

    //清理ui
    if (uiHealth != nullptr)
    {
        SDL_DestroyTexture(uiHealth);
        uiHealth = nullptr;
    }

    //清理字体
    if (ScoreFont != nullptr)
    {
        TTF_CloseFont(ScoreFont);
        ScoreFont = nullptr;
    }
    //清理模板
    if (player.texture != nullptr)
    {
      SDL_DestroyTexture(player.texture)  ;
      player.texture = nullptr;
    }
    if (projectilePlayerTemplate.texture != nullptr)
    {
        SDL_DestroyTexture(projectilePlayerTemplate.texture);
        projectilePlayerTemplate.texture = nullptr;
    }
    if (enemyTemplate.texture != nullptr)
    {
        SDL_DestroyTexture(enemyTemplate.texture);
        enemyTemplate.texture = nullptr;
    }
    if (projectileEnemyTemplate.texture != nullptr)
    {
        SDL_DestroyTexture(projectileEnemyTemplate.texture);
        projectileEnemyTemplate.texture = nullptr;
    }
}


void SceneMain::keyboardControl(float deltaTime)
{
    if (isDead)
    {
        return;
    }
    
    auto keyboardState = SDL_GetKeyboardState(NULL);
    if (keyboardState == NULL){
        SDL_Log("Failed to get keyboard state: %s", SDL_GetError());
        return;
    }
    if (keyboardState[SDL_SCANCODE_W])
    {
        player.position.y -= deltaTime * player.speed;
    }
    if (keyboardState[SDL_SCANCODE_S])
    {
        player.position.y += deltaTime * player.speed;
    }
    if (keyboardState[SDL_SCANCODE_A])
    {
        player.position.x -= deltaTime * player.speed;
    }
    if (keyboardState[SDL_SCANCODE_D])
    {
        player.position.x += deltaTime * player.speed;
    }

    // // 定义按键状态变量（需在循环外声明）
    // bool keyWPressed = false;

    // // 在事件循环中更新按键状态
    // SDL_Event event;
    // while (SDL_PollEvent(&event)) {
    //     switch (event.type) {
    //         case SDL_KEYDOWN:
    //             if (event.key.keysym.scancode == SDL_SCANCODE_W) {
    //                 keyWPressed = true;
    //             }
    //             break;
    //         case SDL_KEYUP:
    //             if (event.key.keysym.scancode == SDL_SCANCODE_W) {
    //                 keyWPressed = false;
    //             }
    //             break;
    //     }
    // }

    // //单次触发逻辑
    // if (keyWPressed) {
    //     player.position.y -= deltaTime * player.speed;
    //     keyWPressed = false; // 触发后重置，避免持续触发
    //     SDL_Log("w pressed once");
    // }
    
    // 限制飞机移动范围
    if (player.position.x < 0)
    {
        player.position.x = 0;
    }
    if (player.position.x > game.getWindowWidth() - player.width)
    {
        player.position.x = game.getWindowWidth() - player.width;
    }
    if (player.position.y < 0)
    {
        player.position.y = 0;
    }
    if (player.position.y > game.getWindowHeight() - player.height)
    {
        player.position.y = game.getWindowHeight() - player.height;
    }

   // 控制子弹发射
    if (keyboardState[SDL_SCANCODE_J])
    {
        auto currentTime = SDL_GetTicks();
        if (currentTime - player.LastShootTime > player.coolDown)
        {
            shootPlayer();
            player.LastShootTime = currentTime;
        }
    }
}

void SceneMain::shootPlayer()
{
    auto projectile =  new ProjectilePlayer(projectilePlayerTemplate);
    projectile->position.x = player.position.x + player.width / 2 - projectile->width / 2;
    projectile->position.y = player.position.y ;
    projectilesPlayer.push_back(projectile);
}

void SceneMain::updatePlayerProjectiles(float deltaTime)
{
    int margin = 32;
    for (auto it = projectilesPlayer.begin(); it != projectilesPlayer.end(); )
    {
        auto projectile = *it;
        projectile->position.y -= deltaTime * projectile->speed; 
        //检查子弹是否超出屏幕
        if (projectile->position.y + margin < 0)
        {
            delete projectile;
            it = projectilesPlayer.erase(it);
        }
        else
        {
            bool hit = false;
            for (auto enemy : enemies)
            {
                SDL_Rect enemyRect = {
                    static_cast<int> (enemy->position.x),
                    static_cast<int> (enemy->position.y),
                    enemy->width,
                    enemy->height
                };
                SDL_Rect projectileRect = {
                    static_cast<int> (projectile->position.x),
                    static_cast<int> (projectile->position.y),
                    projectile->width,
                    projectile->height
                };
                if (SDL_HasIntersection(&enemyRect, &projectileRect))
                {
                    enemy->currentHealth -= projectile->damage;

                    delete projectile;
                    it = projectilesPlayer.erase(it);
                    hit = true;
                    break;
                }
                
            }
            if (!hit)
            {
                ++it;
            }
             
           
        }
    }
}

void SceneMain::renderPlayerProjectiles()
{
    for (auto projectile : projectilesPlayer)
    {
        SDL_Rect projectileRect = {
            static_cast<int> (projectile->position.x),
            static_cast<int> (projectile->position.y),
            projectile->width,
            projectile->height
        };
        SDL_RenderCopy(game.getRenderer(), projectile->texture, NULL, &projectileRect);
    }
}

void SceneMain::spawEnemy()
{
    if (dis(gen) > 1 / 60.0f)
    {
        return ;
    }
    Enemy* enemy = new Enemy(enemyTemplate);
    enemy->position.x = dis(gen) *(game.getWindowWidth() - enemy->width);
    enemy->position.y = - enemy->height;
    enemies.push_back(enemy);
}

void SceneMain::updateEnemies(float deltaTime)
{
    auto currentTime = SDL_GetTicks();
    for (auto it = enemies.begin(); it != enemies.end(); )
    {
        auto enemy = *it;
        enemy->position.y += deltaTime * enemy->speed;
        if (enemy->position.y > game.getWindowHeight())
        {
            delete enemy;
            it = enemies.erase(it);
        }
        else
        {
            if ((currentTime - enemy->LastShootTime) > enemy->coolDown && !isDead)
            {
                shootEnemy(enemy);
                enemy->LastShootTime = currentTime;
            }
            if(enemy->currentHealth <= 0)
            {
                enemyExplode(enemy); 
                it = enemies.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }
}

void SceneMain::updateEnemyProjectiles(float deltaTime)
{
    auto margin = 32;
    for (auto it = projectilesEnemy.begin(); it != projectilesEnemy.end(); )
    {
        auto projectile = *it;
        projectile->position.x += deltaTime * projectile->speed * projectile->direction.x;
        projectile->position.y += deltaTime * projectile->speed * projectile->direction.y;
        if (projectile->position.y > game.getWindowHeight() + margin ||
            projectile->position.y < - margin ||
            projectile->position.x < - margin ||
            projectile->position.x > game.getWindowWidth() + margin)
        {
            delete projectile;
            it = projectilesEnemy.erase(it);
        }
        else
        {
            SDL_Rect projectileRect = {
                static_cast<int> (projectile->position.x),
                static_cast<int> (projectile->position.y),
                projectile->width,
                projectile->height
            };
            SDL_Rect playerRect = {
                static_cast<int> (player.position.x),
                static_cast<int> (player.position.y),
                player.width,
                player.height
            };
            if (SDL_HasIntersection(&projectileRect, &playerRect) && !isDead)
            {
                player.currentHealth -= projectile->damage;
                delete projectile;
                it = projectilesEnemy.erase(it);
            }
            else
            {
                ++it;
            }
        }
    }
            
    
 }

 void SceneMain::updatePlayer(float deltaTime)
 {
    if(isDead)
    {
        return;
    }
    if(player.currentHealth <= 0)
    {
        auto currentTime = SDL_GetTicks();
        isDead = true;
        auto explosion = new Explosion(explosionTemplate);
        explosion->position.x = player.position.x + player.width / 2 - explosion->width / 2;
        explosion->position.y = player.position.y + player.height / 2 - explosion->height / 2;
        explosion->stratTime = currentTime;
        explosions.push_back(explosion); 
        return;
    }
    for (auto enemy : enemies)
    {
        SDL_Rect enemyRect = {
            static_cast<int> (enemy->position.x),
            static_cast<int> (enemy->position.y),
            enemy->width,
            enemy->height
        };
        SDL_Rect playerRect = {
            static_cast<int> (player.position.x),
            static_cast<int> (player.position.y),
            player.width,
            player.height
        };
        if (SDL_HasIntersection(&enemyRect, &playerRect))
        {
            player.currentHealth -= 1;
            enemy->currentHealth = 0;
        }
    }

 }

void SceneMain::renderEnemies()
{
    for (auto enemy : enemies)
    {
        SDL_Rect enemyRect = {
            static_cast<int> (enemy->position.x),
            static_cast<int> (enemy->position.y),
            enemy->width,
            enemy->height
        };
        SDL_RenderCopy(game.getRenderer(), enemy->texture, NULL, &enemyRect);
    }
}

void SceneMain::renderEnemyProjectiles()
{
    for (auto projectile : projectilesEnemy)
    {
        SDL_Rect projectileRect = {
            static_cast<int> (projectile->position.x),
            static_cast<int> (projectile->position.y),
            projectile->width,
            projectile->height
        };
        SDL_RenderCopy(game.getRenderer(), projectile->texture, NULL, &projectileRect);
    }
}

void SceneMain::shootEnemy(Enemy *enemy)
{
    auto projectile = new ProjectileEnemy(projectileEnemyTemplate);
    projectile->position.x = enemy->position.x + enemy->width / 2 - projectile->width / 2;
    projectile->position.y = enemy->position.y + enemy->height /2 - projectile->height / 2;
    projectile->direction = getDirection(enemy);
    projectilesEnemy.push_back(projectile);

}

SDL_FPoint SceneMain::getDirection(Enemy *enemy)
{
    auto x =( player.position.x + player.width / 2)-( enemy->position.x - enemy->width / 2);
    auto y = (player.position.y + player.height / 2) - (enemy->position.y + enemy->height / 2);
    auto length = sqrt(x * x + y * y);
    x /= length;
    y /= length;

    return SDL_FPoint{x,y};
}

void SceneMain::enemyExplode(Enemy *enemy)
{
    auto currentTime = SDL_GetTicks();
    auto explosion = new Explosion(explosionTemplate); 
    explosion->position.x = enemy->position.x + enemy->width / 2 - explosion->width / 2;
    explosion->position.y = enemy->position.y + enemy->height / 2 - explosion->height / 2;
    explosion->stratTime = currentTime;
    explosions.push_back(explosion);
    delete enemy; 
}

void SceneMain::updateExplosions(float deltaTime)
{
    auto currentTime = SDL_GetTicks();
    for (auto it = explosions.begin(); it != explosions.end();)
    {
        auto explosion = *it;
        explosion->currentFrame = (currentTime - explosion->stratTime)  * explosion->FPS / 1000  ;
        if (explosion->currentFrame >= explosion->totalFrame)
        {
            score +=10;
            delete explosion;
            it = explosions.erase(it);
        }
        else
        {
            ++it;
        }
        
        
    }
}

void SceneMain::renderExplosions()
{
  for (auto explosion : explosions)
    {
        SDL_Rect src = {explosion->currentFrame * explosion->width, 0, explosion->width, explosion->height};
        SDL_Rect dst = {static_cast<int> (explosion->position.x),
                        static_cast<int>  (explosion->position.y), 
                        explosion->width, 
                        explosion->height};
    SDL_RenderCopy(game.getRenderer(), explosion->texture, &src, &dst);
    }
}

void SceneMain::renderui()
{
    int x = 10;
    int y = 10;
    int size = 32;
    int offset = 40;
    SDL_SetTextureColorMod(uiHealth, 100, 100, 100);
    for (int i = 0; i < player.currentHealth; i++)
    {
        SDL_Rect src = {x + i * offset ,  y, size, size};
        SDL_RenderCopy(game.getRenderer(), uiHealth, NULL, &src);
    }
    SDL_SetTextureColorMod(uiHealth, 255, 255, 255);
    for (int i = 0; i < player.currentHealth; i++)
    {
        SDL_Rect src = {x + i * offset ,  y, size, size};
        SDL_RenderCopy(game.getRenderer(), uiHealth, NULL, &src);
        
    }

    //渲染得分
    auto text = "SCORE: " + std::to_string(score);
    SDL_Color color = {255, 255, 255, 255};
    SDL_Surface* surface = TTF_RenderUTF8_Solid(ScoreFont, text.c_str(), color);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(game.getRenderer(), surface);
    SDL_Rect dst = {10, 50, surface->w, surface->h};
    SDL_RenderCopy(game.getRenderer(), texture, NULL, &dst);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
    

}
