#include <stdio.h>
#include <raylib.h>
#define MAX_PLATFORMS 20  // Changed to uppercase convention
#include <math.h>

typedef struct {
    float x, y, width, height;
} Platform;

typedef struct 
{
    Texture2D texture;
    float parallaxFactor;
    float yOffset;
}ParallaxLayer;

void DrawParallaxLayer(ParallaxLayer layer, int screenwidth, int screenheight, Vector2 cameraTarget){
    Texture2D tex = layer.texture;
    float factor = layer.parallaxFactor;

    float scale = (float)screenheight  / tex.height *1.5f;
    float texWidth = tex.width * scale;
    float texHeight = tex.height * scale;
    float offsetY = (screenheight - texHeight) / 2.0f;

    float parallaxX = cameraTarget.x * factor;

    int tilesNedded = screenwidth / texWidth + 3;

    for(int i = -1; i < tilesNedded; i++){
        float drawX = i* texWidth - fmodf(parallaxX, texWidth);
        DrawTextureEx(tex, (Vector2){drawX, offsetY}, 0.0f, scale, WHITE);
    }
}

int main(void) {
    // Screen setup
    const int screenwidth = 1920;
    const int screenheight = 1080;
    InitWindow(screenwidth, screenheight, "ALPHA Prototyping");
    // Parralax effect
    #define NUM_LAYERS 5
    ParallaxLayer layers[NUM_LAYERS]= {
    {LoadTexture("C:/Users/endis/Desktop/First project/Assets/2 Background/1.png"), 0.1f,0},    
    {LoadTexture("C:/Users/endis/Desktop/First project/Assets/2 Background/2.png"), 0.2f,0},    
    {LoadTexture("C:/Users/endis/Desktop/First project/Assets/2 Background/3.png"), 0.4f,0},    
    {LoadTexture("C:/Users/endis/Desktop/First project/Assets/2 Background/4.png"), 0.6f,0},    
    {LoadTexture("C:/Users/endis/Desktop/First project/Assets/2 Background/5.png"), 0.8f,0}    
    };
    SetTargetFPS(60);
    // Background texture
    //Texture2D background = LoadTexture ("C:/Users/endis/Desktop/First project/Assets/2 Background/Background.png");
    


    // Player setup - start on first platform
    Vector2 playerposition = {100, screenheight-100};  // Changed start position
    Vector2 playervelocity = {0, 0};
    float circleradius = 30.0f;
    float speed = 5.0f;
    const float gravity = 0.5f;
    const float jumpForce = -10.0f;
    bool onGround = false;

    // Levels 
    Platform level1[] = {
        {0, screenheight-50, screenwidth, 50},
        {2100, screenheight-50, 500, 50},
        {2600, screenheight-150, 200, 20},
        {2800, screenheight-250, 1000, 20},
        {4000, screenheight-50, 1000, 50},
        {-1, -1, -1, -1}
    };

    Rectangle platforms[MAX_PLATFORMS];  // Changed to lowercase
    int platformCount = 0;
    for (int i = 0; level1[i].x != -1 && i < MAX_PLATFORMS; i++) {
        platforms[i] = (Rectangle){level1[i].x, level1[i].y, level1[i].width, level1[i].height};
        platformCount++;
    }

    // Goal
    typedef struct {
        Rectangle rect;
        bool reached;
    } Goal;

    Goal goal = {
        .rect = {4900, screenheight-100, 50, 50},  // Adjusted position
        .reached = false
    };

    // Enemy
    Rectangle enemy = {600, platforms[0].y-60, 60, 60};
    float enemyspeed = 2.0f;

    // Camera
    Camera2D camera = {0};
    camera.target = playerposition;
    camera.offset = (Vector2){screenwidth/2, screenheight/1.3f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    // Game loop
    while (!WindowShouldClose()) {
        // Movement
        if (IsKeyDown(KEY_RIGHT)) playerposition.x += speed;
        if (IsKeyDown(KEY_LEFT)) playerposition.x -= speed;

        // Physics
        playervelocity.y += gravity;
        playerposition.y += playervelocity.y;

        // Ground collision
        onGround = false;
        for (int i = 0; i < platformCount; i++) {
            Rectangle plat = platforms[i];
            if (playerposition.y + circleradius >= plat.y && 
                playerposition.y + circleradius <= plat.y + plat.height &&
                playerposition.x + circleradius > plat.x &&
                playerposition.x - circleradius < plat.x + plat.width) {
                playerposition.y = plat.y - circleradius;
                playervelocity.y = 0;
                onGround = true;
                break;
            }
        }

        if (onGround && IsKeyPressed(KEY_SPACE)) {
            playervelocity.y = jumpForce;
            onGround = false;
        }

        // Enemy logic
        enemy.x += enemyspeed;
        if (enemy.x <= 0 || enemy.x + enemy.width >= screenwidth) {
            enemyspeed *= -1;
        }

        if (CheckCollisionCircleRec(playerposition, circleradius, enemy)) {
            playerposition = (Vector2){100, screenheight-100};  // Reset to start
        }

        // Goal collision - only check when player is near the end
        if (!goal.reached && 
            playerposition.x > 4000 &&  // Must be past the last platform
            CheckCollisionCircleRec(playerposition, circleradius, goal.rect)) {
            goal.reached = true;
        }

        // Camera
        camera.target = playerposition;

        // Drawing
        BeginDrawing();
        ClearBackground(RAYWHITE);
        

        BeginMode2D(camera);
        // Background
       for (int i= 0; i < NUM_LAYERS; i++){
        DrawParallaxLayer(layers[i], screenwidth, screenheight, camera.target);
       }
        // Draw platforms
        for (int i = 0; i < platformCount; i++) {
            DrawRectangleRec(platforms[i], GREEN);
            DrawRectangleLinesEx(platforms[i], 2, DARKBROWN);
        }
        
        // Draw goal if not reached
        if (!goal.reached) {
            DrawRectangleRec(goal.rect, GOLD);
            DrawRectangleLinesEx(goal.rect, 2, ORANGE);
        }
        
        // Draw player and enemy
        DrawCircleV(playerposition, circleradius, RED);
        DrawRectangleRec(enemy, BLACK);
        
        EndMode2D();

        // Win screen
        if (goal.reached) { 
            DrawRectangle(0, 0, screenwidth, screenheight, Fade(BLACK, 0.7f));
            
            const char* text = "LEVEL COMPLETE!";
            int fontSize = 60;
            int textWidth = MeasureText(text, fontSize);
            DrawText(text, (screenwidth - textWidth)/2, screenheight/2-50, fontSize, YELLOW);
            
            const char* prompt = "Press SPACE to continue";
            fontSize = 30;
            textWidth = MeasureText(prompt, fontSize);
            DrawText(prompt, (screenwidth-textWidth)/2, screenheight/2+50, fontSize, WHITE);
        }

        DrawText("Version 1.0 PLATFORMER", 10, 10, 20, DARKGRAY);
        EndDrawing();

        // Reset game if won
        if (goal.reached && IsKeyPressed(KEY_SPACE)) {
            goal.reached = false;
            playerposition = (Vector2){100, screenheight-100};
        }
    }
    for(int i = 0; i < NUM_LAYERS; i++){
        UnloadTexture(layers[i].texture);
    }
    CloseWindow();
    return 0;
}