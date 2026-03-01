#ifndef BOARD_H
#define BOARD_H

#include <string>
#include <vector>

enum Color { WHITE, BLACK };

struct Move {
    int fromRow, fromCol;
    int toRow, toCol;
    char promotion; // pawn promotion
};

class Board {
private:
    char board[8][8];
    Color turn;
    bool whiteKingMoved, blackKingMoved;
    bool whiteLeftRookMoved, whiteRightRookMoved;
    bool blackLeftRookMoved, blackRightRookMoved;
    int enPassantCol;

public:
    Board();
    void printBoard();
    bool makeMove(const Move& move);
    bool isGameOver();
    bool isCheckmate();
    Color getTurn() { return turn; }
    std::vector<Move> getAllLegalMoves(Color c);
    char getPiece(int row, int col) { return board[row][col]; }
    bool isSquareAttacked(int row,int col, Color attacker);
};

#endif