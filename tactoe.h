#include <map>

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

    ChessPosition operator+(ChessPosition other)
    {
        return {
            x = x + other.x,
            y = y + other.y};
    }

    ChessPosition operator-(ChessPosition other)
    {
        return {
            x = x - other.x,
            y = y - other.y};
    }

    ChessPosition operator*(int factor)
    {
        return {
            x = x * factor,
            y = y * factor};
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
};

class Tactoe
{
private:
    ChessPosition botPlayerDecide();

public:
    GameStatus winningCheck();
    std::map<ChessPosition, ChessType> chessMap;
    void chessSet(ChessPosition cp, ChessType ct);
    ChessType GetChess(ChessPosition cp);
    Tactoe(/* args */);
    ~Tactoe();
};

int MathClamp(int n, int min, int max);
void DrawChessMap(Tactoe& game);
void DrawChess(ChessPosition cp, ChessType ct);
ChessPosition GetMouseDecide();