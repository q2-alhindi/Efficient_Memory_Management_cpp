// TicTacToe.hpp
#ifndef TICTACTOE_HPP
#define TICTACTOE_HPP

#include <vector>

class TicTacToe {
private:
    std::vector<std::vector<char>> board;
    char currentPlayer;

public:
    TicTacToe(); //constructor
    void displayBoard();
    bool makeMove(int row, int col);
    bool checkWin();
    bool isDraw();
    void switchPlayer();
    char getCurrentPlayer() const; // Getter function
};

#endif
