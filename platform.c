#include "platform.h"
#define MAX_PLATFORMS 20

static Rectangle platforms[MAX_PLATFORMS];
static int platformCount = 0;

void InitPlatforms()
{
    float screenHeight = 1080;
    platforms[0] = (Rectangle){0, screenHeight - 50, 1920, 50};
    platforms[1] = (Rectangle){2100, screenHeight - 50, 500, 50};
    platforms[2] = (Rectangle){2600, screenHeight - 150, 200, 20};
    platforms[3] = (Rectangle){2800, screenHeight - 250, 1000, 20};
    platforms[4] = (Rectangle){4000, screenHeight - 50, 1000, 50};
    platformCount = 5;
}

void DrawPlatforms()
{
    for (int i = 0; i<platformCount;i++)
    {
        DrawRectangleRec(platforms[i], GREEN);
        DrawRectangleLinesEx(platforms[i],2,DARKBROWN);
    }

}

void GetPlatforms(Rectangle** out, int* count)
{
    *out = platforms;
    *count = platformCount;
}