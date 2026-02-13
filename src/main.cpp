#include "raylib.h"
#include "game.hpp"

int main() 
{
    const int screenWidth {800};
    const int screenHeight {450};

    InitWindow(screenWidth, screenHeight, "Pong - C++");
    SetTargetFPS(60);

    Game game = make_game(screenWidth, screenHeight);

    while(!WindowShouldClose())
    {
        float dt = GetFrameTime();
        
        update_game(game, dt);

        BeginDrawing();
        draw_game(game);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}