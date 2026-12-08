#include "tactoe.h"
#include <raylib.h>
#include <cmath>
#include <string>
#include <iostream>
GameStatus Tactoe::winningCheck()
{
    TraceLog(LOG_INFO, "Checking");
    for (std::map<ChessPosition, ChessType>::iterator c = chessMap.begin(); c != chessMap.end(); ++c)
    {
        ChessPosition cp = c->first;
        int line_sum{chessMap[cp]};
        
        

        TraceLog(LOG_INFO, std::to_string(line_sum).c_str());

        if (line_sum == 5)
        {
            return BLACK_WIN;
        }
        if (line_sum == 10)
        {
            return WHITE_WIN;
        }

        return NO_WINNER;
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
    for (auto c : game.chessMap)
    {
        DrawChess(c.first, c.second);
    }
}

void Tactoe::chessSet(ChessPosition cp, ChessType ct)
{
    chessMap.insert({cp, ct});
    DrawChess(cp, ct);
}

void DrawChess(ChessPosition cp, ChessType ct)
{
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
    std::map<ChessPosition, ChessType>::iterator iter;
    iter = chessMap.find(cp);
    if (iter == chessMap.end())
    {
        return EMPTY;
    }
    else
        return iter->second;
}