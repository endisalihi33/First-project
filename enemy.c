#include "enemy.h"
#include "platform.h"

static Rectangle enemy;
static float enemyspeed = 2.0f;
static const int screenWidth = 1920;
static const int enemyWidth = 60;
static const int enemyHeight = 60;

void InitEnemy(void)
{
    Rectangle * platforms;
    int count;
    GetPlatforms(&platforms, &count);
    if(count > 0)
    {
        enemy.x = 600;
        enemy.y = platforms[0].y - enemyHeight;
        enemy.width = enemyWidth;
        enemy.height = enemyHeight;
    } else
    {
        enemy.x = 600;
        enemy.y = 1080; - enemyHeight;
        enemy.width = enemyWidth;
        enemy.height = enemyHeight;
    }
}
void UpdateEnemy(void)
{
    enemy.x += enemyspeed;
    if(enemy.x <= 0 || enemy.x + enemy.width >= screenWidth)
    {
        enemyspeed *= -1;
    }
}

void DrawEnemy(void)
{
    DrawRectangleRec(enemy, BLACK);
}

Rectangle GetEnemyRec(void)
{
    return enemy;
}