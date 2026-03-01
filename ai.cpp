#include "ai.h"
#include <vector>
#include <cstdlib>

int pieceValue(char p){
    switch(toupper(p)){
        case 'P': return 10;
        case 'N': return 30;
        case 'B': return 30;
        case 'R': return 50;
        case 'Q': return 90;
        case 'K': return 900;
        default: return 0;
    }
}

int AI::evaluate(Board& board){
    int score=0;
    for(int r=0;r<8;r++)
        for(int c=0;c<8;c++){
            char p=board.getPiece(r,c);
            if(p==' ') continue;
            int val=pieceValue(p);
            if(isupper(p)) score+=val; else score-=val;
        }
    return score;
}

Move AI::getBestMove(Board& board){
    std::vector<Move> moves=board.getAllLegalMoves(BLACK);
    if(moves.empty()) return Move{0,0,0,0,' '};
    int bestScore=-100000; Move bestMove=moves[0];
    for(auto &move:moves){
        Board temp=board;
        temp.makeMove(move);
        int score=minimax(temp,2,false);
        if(score>bestScore){ bestScore=score; bestMove=move; }
    }
    return bestMove;
}

int AI::minimax(Board board,int depth,bool maximizingPlayer){
    if(depth==0 || board.isGameOver()) return evaluate(board);
    std::vector<Move> moves=board.getAllLegalMoves(maximizingPlayer?BLACK:WHITE);
    if(maximizingPlayer){
        int maxEval=-100000;
        for(auto &move:moves){ Board temp=board; temp.makeMove(move); int eval=minimax(temp,depth-1,false); if(eval>maxEval) maxEval=eval; }
        return maxEval;
    } else {
        int minEval=100000;
        for(auto &move:moves){ Board temp=board; temp.makeMove(move); int eval=minimax(temp,depth-1,true); if(eval<minEval) minEval=eval; }
        return minEval;
    }
}