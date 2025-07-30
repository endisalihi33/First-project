#include "game.h"
#include "player.h"
#include "platform.h"
#include "enemy.h"
#include "goal.h"
#include "parallaxbg.h"

Camera2D camera;


void InitGame()
{
    InitWindow(1920,1080,"ALPHA Prototyping");
    InitPlatforms();
    InitPlayer();
    InitEnemy();
    InitGoal();
    InitParallax();

    camera.offset = (Vector2) {1920/2, 1080/1.3f};
    camera.zoom = 1.0f;
}

void UpdateGame()
{
    UpdatePlayer();
    UpdateEnemy();
    UpdateGoal(GetPlayerPosition());

    camera.target = GetPlayerPosition();
}

void DrawGame()
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    BeginMode2D(camera);

    DrawParallax(camera.target);
    DrawPlatforms();
    DrawGoal();
    DrawPlayer();
    DrawEnemy();

    EndMode2D();

    DrawText("Version 1.0 PLATFORMER", 10, 10, 20, DARKGRAY);
    EndDrawing();
}

void CloseGame()
{
    CloseWindow();
    CloseParallax();
}