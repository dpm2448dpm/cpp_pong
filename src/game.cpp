#include "game.hpp"

static void update_ball(Game& g, float dt);

static void update_paddle(Paddle& p, int keyUp, int keyDown, float dt, int screenHeight)
{
    float dy = 0.0f;
    if (IsKeyDown(keyUp))   dy -= p.speed * dt;
    if (IsKeyDown(keyDown)) dy += p.speed * dt;

    p.rect.y += dy;

    if (p.rect.y < 0) p.rect.y = 0;
    if (p.rect.y + p.rect.height > screenHeight)
        p.rect.y = screenHeight - p.rect.height;

}

Game make_game(int screenWidth, int screenHeight)
{
    Game g{};
    g.screenHeight = screenHeight;
    g.screenWidth = screenWidth;

    const float paddleW = 12.0f;
    const float paddleH = 90.0f;
    const float margin = 30.0f;

    g.left.rect = Rectangle{ margin, (screenHeight - paddleH) / 2.0f, paddleW, paddleH};
    g.left.speed = 420.0f;

    g.right.rect = Rectangle{ screenWidth - margin - paddleW, (screenHeight - paddleH) / 2.0f, paddleW, paddleH};
    g.right.speed = 420.0f;

    g.ball.pos = Vector2{screenWidth / 2.0f, screenHeight / 2.0f};
    g.ball.vel = Vector2{ 300.0f, 200.0f};
    g.ball.radius = 8.0f;

    return g;
}

void update_game(Game& g, float dt) 
{
    update_paddle(g.left, KEY_W, KEY_S, dt, g.screenHeight);
    update_paddle(g.right, KEY_UP, KEY_DOWN, dt, g.screenHeight);

    update_ball(g, dt);
}

void draw_game(const Game& g)
{
    ClearBackground(BLACK);
    
    DrawLine(g.screenWidth / 2, 0, g.screenWidth / 2, g.screenHeight, DARKGRAY);

    // Paddles
    DrawRectangleRec(g.left.rect, RAYWHITE);
    DrawRectangleRec(g.right.rect, RAYWHITE);

    // Pelota
    DrawCircleV(g.ball.pos, g.ball.radius, RAYWHITE);
}

static void update_ball(Game& g, float dt)
{
    g.ball.pos.x += g.ball.vel.x * dt;
    g.ball.pos.y += g.ball.vel.y * dt;

    if (g.ball.pos.y - g.ball.radius <= 0 || 
    g.ball.pos.y + g.ball.radius >= g.screenHeight)
    {
        g.ball.vel.y *= -1.0f;
    }

    if (g.ball.pos.x < 0 || g.ball.pos.x > g.screenWidth)
    {
        g.ball.pos = Vector2{ g.screenWidth / 2.0f, g.screenHeight / 2.0f };
        g.ball.vel.x *= -1.0f;
    }

    // colision con la pala
    if (CheckCollisionCircleRec(g.ball.pos, g.ball.radius, g.left.rect) ||
        CheckCollisionCircleRec(g.ball.pos, g.ball.radius, g.right.rect))    
    {
        g.ball.vel.x *= -1.0f;
    }
}