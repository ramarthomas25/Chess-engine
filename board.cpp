#include "board.h"
#include <iostream>
#include <cctype>
#include <algorithm>

Board::Board() {
    const char initBoard[8][8] = {
        {'r','n','b','q','k','b','n','r'},
        {'p','p','p','p','p','p','p','p'},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {'P','P','P','P','P','P','P','P'},
        {'R','N','B','Q','K','B','N','R'}
    };
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            board[i][j] = initBoard[i][j];

    turn = WHITE;
    whiteKingMoved = blackKingMoved = false;
    whiteLeftRookMoved = whiteRightRookMoved = false;
    blackLeftRookMoved = blackRightRookMoved = false;
    enPassantCol = -1;
}

void Board::printBoard() {
    std::cout << "  a b c d e f g h\n";
    for(int i=0;i<8;i++){
        std::cout << 8-i << " ";
        for(int j=0;j<8;j++)
            std::cout << board[i][j] << " ";
        std::cout << 8-i << "\n";
    }
    std::cout << "  a b c d e f g h\n";
}

bool Board::makeMove(const Move& move) {
    char piece = board[move.fromRow][move.fromCol];
    char target = board[move.toRow][move.toCol];

    // Castling
    if(toupper(piece)=='K' && abs(move.toCol-move.fromCol)==2){
        if(turn==WHITE){
            if(move.toCol==6){ board[7][5]='R'; board[7][7]=' '; }
            else{ board[7][3]='R'; board[7][0]=' '; }
            whiteKingMoved=true;
        } else {
            if(move.toCol==6){ board[0][5]='r'; board[0][7]=' '; }
            else{ board[0][3]='r'; board[0][0]=' '; }
            blackKingMoved=true;
        }
    }

    // En passant
    if(toupper(piece)=='P' && move.toCol==enPassantCol && target==' '){
        if(turn==WHITE) board[move.toRow+1][move.toCol]=' ';
        else board[move.toRow-1][move.toCol]=' ';
    }

    // Promotion
    if(move.promotion!=' '){ board[move.toRow][move.toCol]=move.promotion; board[move.fromRow][move.fromCol]=' '; }
    else{ board[move.toRow][move.toCol]=piece; board[move.fromRow][move.fromCol]=' '; }

    // Track moved pieces
    if(piece=='K') whiteKingMoved=true;
    if(piece=='k') blackKingMoved=true;
    if(piece=='R'){ if(move.fromRow==7 && move.fromCol==0) whiteLeftRookMoved=true; if(move.fromRow==7 && move.fromCol==7) whiteRightRookMoved=true; }
    if(piece=='r'){ if(move.fromRow==0 && move.fromCol==0) blackLeftRookMoved=true; if(move.fromRow==0 && move.fromCol==7) blackRightRookMoved=true; }

    // En passant setup
    if(toupper(piece)=='P' && abs(move.toRow-move.fromRow)==2) enPassantCol=move.fromCol;
    else enPassantCol=-1;

    turn = (turn==WHITE ? BLACK : WHITE);
    return true;
}

bool Board::isSquareAttacked(int row,int col, Color attacker){ return false; }
bool Board::isGameOver(){
    bool white=false,black=false;
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++){ if(board[i][j]=='K') white=true; if(board[i][j]=='k') black=true; }
    return !(white && black);
}
bool Board::isCheckmate(){ return false; }

std::vector<Move> Board::getAllLegalMoves(Color c){
    std::vector<Move> moves;
    for(int r=0;r<8;r++){
        for(int f=0;f<8;f++){
            char p=board[r][f]; if(p==' ') continue;
            if((c==WHITE && islower(p)) || (c==BLACK && isupper(p))) continue;
            int dr[8]={-1,-1,-1,0,0,1,1,1}, dc[8]={-1,0,1,-1,1,-1,0,1};

            if(toupper(p)=='P'){
                int dir=(c==WHITE?-1:1),nr=r+dir;
                if(nr>=0 && nr<8 && board[nr][f]==' '){ Move m{r,f,nr,f,' '}; if((c==WHITE && nr==0)||(c==BLACK && nr==7)) m.promotion=(c==WHITE?'Q':'q'); moves.push_back(m); }
                for(int dc_=-1;dc_<=1;dc_+=2){ int nc=f+dc_; if(nc>=0 && nc<8 && board[nr][nc]!=' ' && ((c==WHITE && islower(board[nr][nc]))||(c==BLACK && isupper(board[nr][nc])))){ Move m{r,f,nr,nc,' '}; if((c==WHITE && nr==0)||(c==BLACK && nr==7)) m.promotion=(c==WHITE?'Q':'q'); moves.push_back(m); } }
            } else {
                for(int k=0;k<8;k++){ int nr=r+dr[k], nc=f+dc[k]; if(nr>=0 && nr<8 && nc>=0 && nc<8){ if(board[nr][nc]==' ' || (c==WHITE && islower(board[nr][nc])) || (c==BLACK && isupper(board[nr][nc]))) moves.push_back(Move{r,f,nr,nc,' '}); } }
            }
        }
    }
    return moves;
}