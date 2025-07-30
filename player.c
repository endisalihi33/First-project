#include "player.h"
#include "platform.h"
#include "goal.h"

static Vector2 position;
static Vector2 velocity;
static float radius = 30.0f;
static float gravity = 0.5f;
static float speed = 5.0f;
static float jumpForce = -10.0f;
static bool onGround = false;

void InitPlayer()
{
    position = (Vector2){100, 1080 - 100};
    velocity = (Vector2){0, 0};
}

void UpdatePlayer() 
{
    if(IsKeyDown(KEY_RIGHT)) position.x += speed;
    if(IsKeyDown(KEY_LEFT)) position.x -= speed;

    velocity.y += gravity;
    position.y += velocity.y;

    onGround = false;
    Rectangle* plats;
    int count;
    GetPlatforms(&plats,&count);

    for(int i=0; i<count;i++)
    {
        Rectangle plat = plats[i];
        if(position.y + radius >= plat.y &&
           position.y + radius <= plat.y + plat.height &&
           position.x + radius > plat.x &&
           position.x - radius < plat.x + plat.width)
           {
            position.y = plat.y - radius;
            velocity.y = 0;
            onGround = true;
            break;
           } 
           
    }
    if (onGround && IsKeyPressed(KEY_SPACE))
    {
        velocity.y = jumpForce;
        onGround = false;
    }
}

void DrawPlayer()
{
    DrawCircleV(position,radius,RED);
}

Vector2 GetPlayerPosition()
{
    return position;
}