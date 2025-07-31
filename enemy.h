#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"

typedef enum 
{
    GAMEPLAY,
    LEVEL_COMPLETE
} GameState;

void InitEnemy(void);
void UpdateEnemy(void);
void DrawEnemy(void);
Rectangle GetEnemyRec(void);

#endif
