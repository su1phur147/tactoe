#include <raylib.h>
#include <string>
#include <thread>
#include "tactoe.h"
#define WINDOW_W 600
#define WINDOW_H 700

bool isGameOver = false;
bool isBlackWin = false;

int main()
{
    ChessPosition cp{0, 0};
    Tactoe game{};

    InitWindow(WINDOW_W, WINDOW_H, "tactoe");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (!isGameOver)
        {
            BeginDrawing();
            std::string pos = std::to_string(GetMouseDecide().x) + "," + std::to_string(GetMouseDecide().y);
            ClearBackground(GetColor(0x906F00FF));
            DrawChessMap(game);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                cp = GetMouseDecide();
                game.chessSet(cp, BLACK_CHESS);
            }
            GameStatus status = game.winningCheck();
            if (status != NO_WINNER)
            {
                isGameOver = true;
                isBlackWin = status == BLACK_WIN ? true : false;
            }

            DrawText(pos.c_str(), 30, 630, 30, BLACK);
            EndDrawing();
        }
        if (isGameOver)
        {
            BeginDrawing();
            DrawText(isBlackWin ? "Black Win" : "White Win", 250, 630, 50, BLACK);
            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}