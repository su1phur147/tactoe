#include <map>

const int CHESS_MAP_SIZE = 7;

typedef struct ChessPosition
{
    int x;
    int y;
};

class Tactoe
{
private:
    std::map<ChessPosition, char> chessMap;
    int winningCheck();
public:
    int chessSet(ChessPosition cp, bool is_black);
    Tactoe(/* args */);
    ~Tactoe();
};