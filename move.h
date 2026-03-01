#ifndef MOVE_H
#define MOVE_H

struct Move {
    int startRow;
    int startCol;
    int endRow;
    int endCol;
    char capturedPiece;
};
#endif