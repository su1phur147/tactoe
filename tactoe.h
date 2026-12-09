#ifndef FRONTEND_H
#define FRONTEND_H

constexpr int CHESS_MAP_SIZE = 9;
constexpr int CHESS_SIZE = 60;
constexpr int CHESS_MAP_X = 30;
constexpr int CHESS_MAP_Y = 30;
constexpr int CHESS_MAP_BORDER_WEIGHT = 2;
enum ChessType
{
    EMPTY = 0,
    BLACK_CHESS = 1,
    WHITE_CHESS = 2,
};

enum GameStatus
{
    NO_WINNER = 255,
    BLACK_WIN = 254,
    WHITE_WIN = 253
};

struct ChessPosition
{
    int x;
    int y;

    ChessPosition operator+(ChessPosition &other)
    {
        ChessPosition c;
        c.x = x + other.x;
        c.y = y + other.y;
        return c;
    }

    ChessPosition operator-(ChessPosition &other)
    {
        ChessPosition c;
        c.x = x - other.x;
        c.y = y - other.y;
        return c;
    }

    ChessPosition operator*(int factor)
    {
        ChessPosition c;
        c.x = x * factor;
        c.y = y * factor;
        return c;
    }

    bool operator<(const ChessPosition &other) const
    {
        return x != other.x ? x < other.x : y < other.y;
    }

    ChessPosition(int _x, int _y)
    {
        x = _x;
        y = _y;
    }

    ChessPosition()
    {
        x = 0;
        y = 0;
    }
};

class Tactoe
{
private:
    ChessPosition botPlayerDecide();

public:
    GameStatus winningCheck();
    ChessType chessMap[CHESS_MAP_SIZE][CHESS_MAP_SIZE] {EMPTY};
    void chessSet(ChessPosition cp, ChessType ct);
    ChessType GetChess(ChessPosition cp);
    Tactoe(/* args */);
    ~Tactoe();
};

int MathClamp(int n, int min, int max);
void DrawChessMap(Tactoe& game);
void DrawChess(ChessPosition cp, ChessType ct);
ChessPosition GetMouseDecide();

#endif