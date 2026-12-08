#include <raylib.h>
#include <string>
#include "tactoe.h"

#define WINDOW_W 600
#define WINDOW_H 700

int main()
{
    ChessPosition cp{0, 0};
    Tactoe game{};

    InitWindow(WINDOW_W, WINDOW_H, "tactoe");

    SetTargetFPS(10);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        std::string pos = std::to_string(cp.x) + "," + std::to_string(cp.y);
        ClearBackground(GetColor(0x906F00FF));
        DrawChessMap(game);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            cp = GetMouseDecide();
            game.chessSet(cp, BLACK_CHESS);
        }
        if (game.winningCheck() != NO_WINNER)
        {
            TraceLog(LOG_INFO, "GAME OVER");
            break;
        }
        DrawText(pos.c_str(), 30, 630, 30, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}