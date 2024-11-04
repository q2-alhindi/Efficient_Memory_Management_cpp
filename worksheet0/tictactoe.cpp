// TicTacToe.cpp
#include "tictactoe.hpp"
#include <iostream>

TicTacToe::TicTacToe() : board(3, std::vector<char>(3, ' ')), currentPlayer('X') {}

void TicTacToe::displayBoard() {
    
    std::cout << "\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            std::cout << board[i][j] << " ";
            if (j < 2) std::cout << "| ";
        }
        std::cout << "\n";
        if (i < 2) std::cout << "---------\n";
    }
    std::cout << "\n";
}

bool TicTacToe::makeMove(int row, int col) {
    if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == ' ') {
        board[row][col] = currentPlayer;
        return true;
    }
    return false;
}

bool TicTacToe::checkWin() {
    auto checkLine = [this](char a, char b, char c) {
        return (a == currentPlayer && b == currentPlayer && c == currentPlayer);
    };

    for (int i = 0; i < 3; ++i) {
        if (checkLine(board[i][0], board[i][1], board[i][2]) || 
            checkLine(board[0][i], board[1][i], board[2][i]) ||
            checkLine(board[0][0], board[1][1], board[2][2]) || 
            checkLine(board[0][2], board[1][1], board[2][0])) 
        {
            return true;
        }
    }
    return false;
}

bool TicTacToe::isDraw() {
    for (const auto& row : board) {
        for (const auto& cell : row) {
            if (cell == ' ') {
                return false;
            }
        }
    }
    return !checkWin();
}

void TicTacToe::switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

char TicTacToe::getCurrentPlayer() const {
    return currentPlayer;
}

int main() {
    TicTacToe game;
    int row, col;
    bool gameEnded = false;

    std::cout << "Welcome to TicTacToe!\n";
    game.displayBoard();

    while (!gameEnded) {
        std::cout << "Player " << game.getCurrentPlayer() << ", enter your move (row and column): ";
        std::cin >> row >> col;

        if (game.makeMove(row, col)) {
            game.displayBoard();

            if (game.checkWin()) {
                std::cout << "Player " << game.getCurrentPlayer() << " wins!\n";
                gameEnded = true;
            } else if (game.isDraw()) {
                std::cout << "It's a draw!\n";
                gameEnded = true;
            } else {
                game.switchPlayer();
            }
        } else {
            std::cout << "Invalid move, try again.\n";
        }
    }

    return 0;
}
