#ifndef PLATFORM_H
#define PLATFORM_H

#include "raylib.h"

void InitPlatforms(void);
void DrawPlatforms(void);
void GetPlatforms(Rectangle** out, int* count);

#endif