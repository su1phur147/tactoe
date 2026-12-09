#include "tactoe.h"
#include <raylib.h>
#include <string>
#include <iostream>

GameStatus Tactoe::winningCheck()
{
    TraceLog(LOG_INFO, "Checking");
    /*for (int i = 0; i < CHESS_MAP_SIZE; i++)
    {
        for (int j = 0; j < CHESS_MAP_SIZE; j++)
        {
            if (chessMap[i][j] == EMPTY)
            {
                continue;
            }
            std::string loginfo = std::to_string(i) + "," + std::to_string(j) + ":" + std::to_string(line_sum);
            TraceLog(LOG_INFO, loginfo.c_str());

            return NO_WINNER;
        }
    }*/

    int line_sum{0};

    for (size_t k = 0; k < CHESS_MAP_SIZE - 4; k++)
    {
        for (size_t l = 0; l < CHESS_MAP_SIZE - 4; l++)
        {
            if (chessMap[k][l] == EMPTY)
            {
                continue;
            }
            for (size_t num = 0; num < 5; num++)
            {
                line_sum += chessMap[k + num][l + num];
            }

            if (line_sum == 5)
            {
                return BLACK_WIN;
            }
            if (line_sum == 10)
            {
                return WHITE_WIN;
            }
            std::string loginfo = std::to_string(k) + "," + std::to_string(l) + ":" + std::to_string(line_sum);
            TraceLog(LOG_INFO, loginfo.c_str());
            line_sum = 0;
        }
    }

    for (size_t k = 0; k < CHESS_MAP_SIZE; k++)
    {
        for (size_t l = 0; l < CHESS_MAP_SIZE - 4; l++)
        {
            if (chessMap[k][l] == EMPTY)
            {
                continue;
            }
            for (size_t num = 0; num < 5; num++)
            {
                line_sum += chessMap[k][l + num];
            }

            if (line_sum == 5)
            {
                return BLACK_WIN;
            }
            if (line_sum == 10)
            {
                return WHITE_WIN;
            }
            std::string loginfo = std::to_string(k) + "," + std::to_string(l) + ":" + std::to_string(line_sum);
            TraceLog(LOG_INFO, loginfo.c_str());
            line_sum = 0;
        }
    }

    for (size_t k = 4; k < CHESS_MAP_SIZE; k++)
    {
        for (size_t l = 0; l < CHESS_MAP_SIZE - 4; l++)
        {
            if (chessMap[k][l] == EMPTY)
            {
                continue;
            }
            for (size_t num = 0; num < 5; num++)
            {
                line_sum += chessMap[k - num][l + num];
            }

            if (line_sum == 5)
            {
                return BLACK_WIN;
            }
            if (line_sum == 10)
            {
                return WHITE_WIN;
            }
            std::string loginfo = std::to_string(k) + "," + std::to_string(l) + ":" + std::to_string(line_sum);
            TraceLog(LOG_INFO, loginfo.c_str());
            line_sum = 0;
        }
    }

    for (size_t k = 0; k < CHESS_MAP_SIZE - 4; k++)
    {
        for (size_t l = 0; l < CHESS_MAP_SIZE; l++)
        {
            if (chessMap[k][l] == EMPTY)
            {
                continue;
            }
            for (size_t num = 0; num < 5; num++)
            {
                line_sum += chessMap[k + num][l];
            }

            if (line_sum == 5)
            {
                return BLACK_WIN;
            }
            if (line_sum == 10)
            {
                return WHITE_WIN;
            }
            std::string loginfo = std::to_string(k) + "," + std::to_string(l) + ":" + std::to_string(line_sum);
            TraceLog(LOG_INFO, loginfo.c_str());
            line_sum = 0;
        }
    }

    return NO_WINNER;
}

ChessPosition Tactoe::botPlayerDecide()
{
    return ChessPosition{1, 0};
}

Tactoe::Tactoe() = default;
Tactoe::~Tactoe() = default;

void DrawChessMap(Tactoe &game)
{
    int border_length = CHESS_SIZE * CHESS_MAP_SIZE;
    for (size_t i = 0; i <= CHESS_MAP_SIZE; i++)
    {
        for (size_t j = 0; j < CHESS_MAP_BORDER_WEIGHT; j++)
        {
            DrawLine(
                CHESS_MAP_X + i * CHESS_SIZE + j,
                CHESS_MAP_Y,
                CHESS_MAP_X + i * CHESS_SIZE + j,
                CHESS_MAP_Y + border_length,
                GetColor(0x000000FF));
        }
    }
    for (size_t i = 0; i <= CHESS_MAP_SIZE; i++)
    {
        for (size_t j = 0; j < CHESS_MAP_BORDER_WEIGHT; j++)
        {
            DrawLine(
                CHESS_MAP_X,
                CHESS_MAP_Y + i * CHESS_SIZE + j,
                CHESS_MAP_X + border_length,
                CHESS_MAP_Y + i * CHESS_SIZE + j,
                GetColor(0x000000FF));
        }
    }
    for (int i = 0; i < CHESS_MAP_SIZE; i++)
    {
        for (int j = 0; j < CHESS_MAP_SIZE; j++)
        {
            DrawChess({i, j}, game.chessMap[i][j]);
        }
    }
}

void Tactoe::chessSet(ChessPosition cp, ChessType ct)
{
    chessMap[cp.x][cp.y] = ct;
    DrawChess(cp, ct);
}

void DrawChess(ChessPosition cp, ChessType ct)
{
    if (ct == EMPTY)
    {
        return;
    }

    DrawCircle(
        CHESS_MAP_X + cp.x * CHESS_SIZE + CHESS_SIZE / 2,
        CHESS_MAP_Y + cp.y * CHESS_SIZE + CHESS_SIZE / 2,
        CHESS_SIZE / 2 - 3,
        ct == BLACK_CHESS ? BLACK : WHITE);
}

ChessPosition GetMouseDecide()
{
    Vector2 mouse_pos = GetMousePosition();
    ChessPosition mp_to_cp = ChessPosition(
        MathClamp((mouse_pos.x - CHESS_MAP_X) / CHESS_SIZE, 0, CHESS_MAP_SIZE - 1),
        MathClamp((mouse_pos.y - CHESS_MAP_Y) / CHESS_SIZE, 0, CHESS_MAP_SIZE - 1));

    return mp_to_cp;
}

int MathClamp(int n, int min, int max)
{
    if (n > max)
    {
        return max;
    }
    if (n < min)
    {
        return min;
    }
    return n;
}

ChessType Tactoe::GetChess(ChessPosition cp)
{
    std::string info = "GetChess: " + std::to_string(cp.x) + "," + std::to_string(cp.y) + ":" + std::to_string(chessMap[cp.x][cp.y]);
    TraceLog(LOG_INFO, info.c_str());
    return chessMap[cp.x][cp.y];
}