#include "goal.h"

static Rectangle goalRect;
static bool reached = false;
static const int screenHeight = 1080;

void InitGoal(void)
{
    goalRect.x = 4900;
    goalRect.y = screenHeight - 100;
    goalRect.width = 50;
    goalRect.height = 50;
    reached = false;
}

void UpdateGoal(Vector2 playerPos)
{
    if (!reached && playerPos.x > 4000)
    {
        const float playerRadius = 30.0f;
        if(CheckCollisionCircleRec(playerPos, playerRadius, goalRect))
        {
            reached = true;
        }
    }
}

void DrawGoal(void)
{
    if(!reached)
    {
        DrawRectangleRec(goalRect, GOLD);
        DrawRectangleLinesEx(goalRect, 2, ORANGE);
    }
}

bool IsGoalReached(void)
{
    return reached;
}