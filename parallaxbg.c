#include "parallaxbg.h"
#include <math.h>
#define NUM_LAYERS 5

typedef struct 
{
    Texture2D texture;
    float parallaxFactor;
    float yOffset;
}ParallaxLayer;

static ParallaxLayer layers[NUM_LAYERS];

void InitParallax(void)
{
    layers[0].texture = LoadTexture("assets/2 Background/1.png");
    layers[0].parallaxFactor = 0.1f;
    layers[0].yOffset = 0;

    layers[1].texture = LoadTexture("assets/2 Background/2.png");
    layers[1].parallaxFactor = 0.2f;
    layers[1].yOffset = 0;

    layers[2].texture = LoadTexture("assets/2 Background/3.png");
    layers[2].parallaxFactor = 0.4f;
    layers[2].yOffset = 0;

    layers[3].texture = LoadTexture("assets/2 Background/4.png");
    layers[3].parallaxFactor = 0.6f;
    layers[3].yOffset = 0;

    layers[4].texture = LoadTexture("assets/2 Background/5.png");
    layers[4].parallaxFactor = 0.8f;
    layers[4].yOffset = 0;
}

static void DrawParallaxLayer(ParallaxLayer layer, int screenWidth, int screenHeight, Vector2 cameraTarget)
{
    Texture2D tex = layer.texture;
    float factor = layer.parallaxFactor;

    float scale = (float)screenHeight / tex.height * 1.5f;
    float texWidth = tex.width * scale;
    float texHeight = tex.height * scale;

    float offsetY = (screenHeight - texHeight) / 2.0f;
    float parallaxX = cameraTarget.x * factor;
    int tilesNedded = screenWidth / texWidth + 3;

    for(int i = -1; i < tilesNedded; i++)
    {
        float drawX = i * texWidth - fmodf(parallaxX, texWidth);
        DrawTextureEx(tex, (Vector2){drawX, offsetY}, 0.0f, scale, WHITE);
    }
}

void DrawParallax(Vector2 cameraTarget)
{
    const int screenWidth = 1920;
    const int screenHeight = 1080;

    for(int i = 0; i < NUM_LAYERS; i++)
    {
        DrawParallaxLayer(layers[i], screenWidth, screenHeight, cameraTarget);
    }

}

void CloseParallax(void)
{
    for(int i = 0; i < NUM_LAYERS; i++)
    {
        UnloadTexture(layers[i].texture);
    }
}