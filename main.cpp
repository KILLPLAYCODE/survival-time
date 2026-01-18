#include "raylib.h"
#include <vector>
#include <iostream>

struct Player{
    Vector2 position;
    Vector2 velocity;
    Rectangle hitbox;
    float speed;
    float size;
    bool hit;
    int health;
};
Player player;

struct Zombie{
    Vector2 position;
    Vector2 velocity;
    Rectangle hitbox;
    float speed;
    float size;
    float cooldown;
    int health;
};
Zombie zombie;
int main(){

    const int screenW = 900;
    const int screenH = 600;

    player.position = {screenW/2, screenH/2};
    player.velocity = {0,0};
    player.speed = 200;
    player.size = 42;
    player.health = 100;
    player.hit = false;

    zombie.position = {100,200};
    zombie.velocity = {0,0};
    zombie.speed = 100;
    zombie.size = 42;
    zombie.cooldown = 1;
    zombie.health = 100;

    float dt;
    float currentTime;
    float moveX;
    float moveY;
    float zombieMoveX;
    float zombieMoveY;
    float lastTime = 0;
    float lastHit = 0;
    float HitCooldown = 0.2f;
    float hitTime = 0;
    bool gameOver = false;

    Rectangle line = {10,10,400,50};
    Rectangle backBar = {10,10,400,50};
    Rectangle healthbar = {10,10,400,50};

    InitWindow(screenW, screenH, "SURVIVAL prototype");

    SetTargetFPS(60);

    while(!WindowShouldClose() && gameOver == false){

        dt = GetFrameTime();

        currentTime = GetTime();

        player.hitbox = {player.position.x, player.position.y,player.size,player.size};

        player.velocity.x = 0;
        player.velocity.y = 0;

        if(IsKeyDown(KEY_A)){
            player.velocity.x -= 1;
        }
        if(IsKeyDown(KEY_D)){
            player.velocity.x += 1;
        }
        moveX = player.velocity.x * player.speed * dt;

        player.position.x += moveX;


        if(IsKeyDown(KEY_S)){
            player.velocity.y += 1;
        }
        if(IsKeyDown(KEY_W)){
            player.velocity.y -= 1;
        }
        moveY = player.velocity.y * player.speed * dt;

        player.position.y += moveY;

        //ZOMBIE ZONE

        zombie.hitbox = {zombie.position.x, zombie.position.y, zombie.size, zombie.size};

        zombie.velocity.x = 0;
        zombie.velocity.y = 0;
        zombieMoveX = 0;
        zombieMoveY = 0;

        if(player.position.x > zombie.position.x){
        zombie.velocity.x += 1;
        }
        if(player.position.x < zombie.position.x){
            zombie.velocity.x -= 1;
        }
        zombieMoveX = zombie.velocity.x * zombie.speed * dt;
        zombie.position.x += zombieMoveX;

        if(player.position.y > zombie.position.y){
            zombie.velocity.y += 1;
        }
        if(player.position.y < zombie.position.y){
            zombie.velocity.y -= 1;
        }
        zombieMoveY = zombie.velocity.y * zombie.speed * dt;
        zombie.position.y += zombieMoveY;

        if(CheckCollisionRecs(player.hitbox,zombie.hitbox)){
            if(currentTime - lastTime >= zombie.cooldown){
                player.health -= 10;
                lastTime = currentTime;
            }
            if(currentTime - lastHit >= zombie.cooldown){
                lastHit = currentTime;
                player.hit = true;
                hitTime = currentTime;
            }
            if(player.health <= 0){
                gameOver = true;
            }
        }

        if(player.hit == true && GetTime() - hitTime >= HitCooldown){
            player.hit = false;
        }

        healthbar.width = player.health * 4;

        BeginDrawing();

        Color playerColor = BLUE;
        Color hpColor = GREEN;

        if(player.hit == true){
            playerColor = RED;
            hpColor = RED;
        }

        ClearBackground(DARKGREEN);

        DrawRectangleRec(player.hitbox, playerColor);

        DrawRectangleRec(zombie.hitbox, LIME);

        DrawRectangleRec(backBar, GRAY);

        DrawRectangleRec(healthbar, hpColor);

        DrawRectangleLines(line.x,line.y,line.width,line.height, BLACK);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
