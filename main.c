#include "raylib.h"
#include "game.h"


int main(void)
{  
    InitGame(); 
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        UpdateGame();
        DrawGame();
    }

    CloseGame();
    return 0;
}