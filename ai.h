#ifndef AI_H
#define AI_H

#include "board.h"

class AI {
public:
    Move getBestMove(Board& board);
private:
    int minimax(Board board,int depth,bool maximizingPlayer);
    int evaluate(Board& board);
};

#endif