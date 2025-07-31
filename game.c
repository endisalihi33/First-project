#include "game.h"
#include "player.h"
#include "platform.h"
#include "enemy.h"
#include "goal.h"
#include "parallaxbg.h"

Camera2D camera;
static GameState currentGameState = GAMEPLAY;

void RestartLevel()
{
    InitPlayer();
    InitEnemy();
    InitGoal();
}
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
    switch (currentGameState)
    {
        case GAMEPLAY:
        UpdatePlayer();
        UpdateEnemy();
        UpdateGoal(GetPlayerPosition());

        camera.target = GetPlayerPosition();

        if(IsGoalReached())
        {
            currentGameState = LEVEL_COMPLETE;
        } break;
    
        case LEVEL_COMPLETE:
        if(IsKeyPressed(KEY_ENTER))
        {
            RestartLevel();
            currentGameState = GAMEPLAY;
        }break;
    }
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
    if (currentGameState == LEVEL_COMPLETE)
    {
        DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),Fade(BLACK,0.5f));
        DrawText("LEVEL COMPLETE!", GetScreenWidth()/2-200, GetScreenHeight()/2-40,40, GOLD);
        DrawText("Press [ENTER] to restart...", GetScreenWidth() / 2-180,GetScreenHeight() / 2+10,20,WHITE);
    }
    EndDrawing();
}

void CloseGame()
{
    CloseWindow();
    CloseParallax();
}