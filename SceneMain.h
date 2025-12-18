#ifndef SCENEMAIN_H
#define SCENEMAIN_H

#include "Scene.h"
#include "Object.h"
#include <list>
#include <random>
#include <SDL_ttf.h>

class Game;


class SceneMain : public Scene
{
public:
    SceneMain();
    ~SceneMain();
    

    void update(float deltaTime) override;
    void render() override;
    void handleEvent(SDL_Event* event) override;
    void init() override;
    void clean() override;

    void keyboardControl(float deltaTime);
    void shootPlayer();
    void updatePlayerProjectiles(float deltaTime);
    void renderPlayerProjectiles();
    void spawEnemy();
    void updateEnemies(float deltaTime);
    void updateEnemyProjectiles(float deltaTime);
    void updatePlayer(float deltaTime);
    void renderEnemies();
    void renderEnemyProjectiles();
    void shootEnemy(Enemy* enemy);
    SDL_FPoint getDirection(Enemy* enemy);
    void enemyExplode(Enemy* enemy);
    void updateExplosions(float deltaTime);
    void renderExplosions();
    void renderui();

private:
    bool isDead = false;//判断玩家是否死亡
    Game &game;
    Player player;
    std::mt19937 gen;
    std::uniform_real_distribution<float> dis;
    SDL_Texture* uiHealth;
    TTF_Font* ScoreFont;
    int score = 0;
    //创建每个物体的模板
    ProjectilePlayer projectilePlayerTemplate;
    Enemy enemyTemplate;
    ProjectileEnemy projectileEnemyTemplate;
    Explosion explosionTemplate;


    //存储每个物体的列表
    std::list<ProjectileEnemy*> projectilesEnemy;
    std::list<Enemy*> enemies;
    std::list<ProjectilePlayer*> projectilesPlayer;
    std::list<Explosion*> explosions;

};



#endif // SCENEMAIN_H