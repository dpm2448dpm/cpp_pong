#pragma once
#include "raylib.h"

struct  Paddle 
{
    Rectangle rect;
    float speed;
};

struct Ball
{
    Vector2 pos;
    Vector2 vel;
    float radius;   
};


struct Game
{
    int screenWidth;
    int screenHeight;

    Paddle left;
    Paddle right;
    Ball ball;
};


Game make_game(int screenWidth, int screenHeight);
void update_game(Game& g, float dt);
void draw_game(const Game& g);