#include <iostream>
#include "board.h"
#include "ai.h"

int main() {
    Board board;
    AI ai;

    board.printBoard();

    while (!board.isGameOver()) {
        if (board.getTurn() == WHITE) {
            std::string input;
            std::cout << "Enter move (e.g., e2e4): ";
            std::cin >> input;
            if(input.length()<4) continue;

            Move move;
            move.fromCol = input[0]-'a';
            move.fromRow = 8-(input[1]-'0');
            move.toCol = input[2]-'a';
            move.toRow = 8-(input[3]-'0');
            move.promotion = (input.length()==5 ? input[4] : ' ');

            if(!board.makeMove(move)){
                std::cout << "Invalid move. Try again.\n";
                continue;
            }
        } else {
            std::cout << "AI is thinking...\n";
            Move move = ai.getBestMove(board);
            board.makeMove(move);
            char fromC='a'+move.fromCol, toC='a'+move.toCol;
            std::cout << "AI plays: " << fromC << 8-move.fromRow << toC << 8-move.toRow;
            if(move.promotion!=' ') std::cout << move.promotion;
            std::cout << "\n";
        }
        board.printBoard();
    }

    std::cout << "Game Over!\n";
    return 0;
}