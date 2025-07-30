#ifndef GOAL_H
#define GOAL_H

#include "raylib.h"
#include <stdbool.h>

void InitGoal(void);
void UpdateGoal(Vector2 playerPos);
void DrawGoal(void);
bool IsGoalReached(void);

#endif
