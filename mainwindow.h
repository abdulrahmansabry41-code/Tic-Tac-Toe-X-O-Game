#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QFrame>
#include <array>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <limits>

using namespace std;

class TicTacToe : public QWidget
{
private:
    array<char, 9> board;
    QPushButton* cells[9];

    QComboBox* modeBox;
    QComboBox* symbolBox;
    QComboBox* levelBox;

    QLabel* statusLabel;
    QLabel* scoreLabel;

    char currentPlayer;
    char humanSymbol;

    int xScore = 0;
    int oScore = 0;

    bool gameOver = false;

    char getWinner(array<char, 9> b)
    {
        int lines[8][3] = {
            {0,1,2}, {3,4,5}, {6,7,8},
            {0,3,6}, {1,4,7}, {2,5,8},
            {0,4,8}, {2,4,6}
        };

        for (auto& line : lines)
        {
            if (b[line[0]] != ' ' &&
                b[line[0]] == b[line[1]] &&
                b[line[1]] == b[line[2]])
            {
                return b[line[0]];
            }
        }

        return ' ';
    }

    bool isFull(array<char, 9> b)
    {
        for (char c : b)
            if (c == ' ')
                return false;

        return true;
    }

    int minimax(array<char, 9>& b, char computer,
                char human, bool maximizing)
    {
        char result = getWinner(b);

        if (result == computer) return 10;
        if (result == human) return -10;
        if (isFull(b)) return 0;

        if (maximizing)
        {
            int best = numeric_limits<int>::min();

            for (int i = 0; i < 9; i++)
            {
                if (b[i] == ' ')
                {
                    b[i] = computer;

                    best = max(best, minimax(b, computer, human, false));

                    b[i] = ' ';
                }
            }

            return best;
        }
        else
        {
            int best = numeric_limits<int>::max();

            for (int i = 0; i < 9; i++)
            {
                if (b[i] == ' ')
                {
                    b[i] = human;

                    best = min(best, minimax(b, computer, human, true));

                    b[i] = ' ';
                }
            }

            return best;
        }
    }

    int computerChoice()
    {
        char computer = humanSymbol == 'X' ? 'O' : 'X';

        if (levelBox->currentIndex() == 0)
        {
            vector<int> moves;

            for (int i = 0; i < 9; i++)
                if (board[i] == ' ')
                    moves.push_back(i);

            if (moves.empty()) return -1;

            return moves[rand() % moves.size()];
        }

        if (levelBox->currentIndex() == 1)
        {
            for (int i = 0; i < 9; i++)
            {
                if (board[i] == ' ')
                {
                    board[i] = computer;

                    if (getWinner(board) == computer)
                    {
                        board[i] = ' ';
                        return i;
                    }

                    board[i] = ' ';
                }
            }

            for (int i = 0; i < 9; i++)
            {
                if (board[i] == ' ')
                {
                    board[i] = humanSymbol;

                    if (getWinner(board) == humanSymbol)
                    {
                        board[i] = ' ';
                        return i;
                    }

                    board[i] = ' ';
                }
            }

            vector<int> moves;

            for (int i = 0; i < 9; i++)
                if (board[i] == ' ')
                    moves.push_back(i);

            if (moves.empty()) return -1;

            return moves[rand() % moves.size()];
        }

        int bestScore = numeric_limits<int>::min();
        int bestMove = -1;

        for (int i = 0; i < 9; i++)
        {
            if (board[i] == ' ')
            {
                board[i] = computer;

                int score = minimax(board, computer, humanSymbol, false);

                board[i] = ' ';

                if (score > bestScore)
                {
                    bestScore = score;
                    bestMove = i;
                }
            }
        }

        return bestMove;
    }

    void updateBoard()
    {
        for (int i = 0; i < 9; i++)
        {
            cells[i]->setText(
                board[i] == ' ' ? "" : QString(QChar(board[i]))
                );

            cells[i]->setEnabled(!gameOver && board[i] == ' ');

            if (board[i] == 'X')
            {
                cells[i]->setStyleSheet(
                    "font-size:42px;font-weight:bold;"
                    "color:#2563eb;background:#dbeafe;"
                    "border:2px solid #93c5fd;border-radius:12px;"
                    );
            }
            else if (board[i] == 'O')
            {
                cells[i]->setStyleSheet(
                    "font-size:42px;font-weight:bold;"
                    "color:#dc2626;background:#fee2e2;"
                    "border:2px solid #fca5a5;border-radius:12px;"
                    );
            }
            else
            {
                cells[i]->setStyleSheet(
                    "font-size:42px;font-weight:bold;"
                    "background:#f1f5f9;border:2px solid #cbd5e1;"
                    "border-radius:12px;"
                    );
            }
        }
    }

    void updateScore()
    {
        scoreLabel->setText(
            QString("X: %1       O: %2").arg(xScore).arg(oScore)
            );
    }

    void checkGame()
    {
        char result = getWinner(board);

        if (result != ' ')
        {
            gameOver = true;

            if (result == 'X') xScore++;
            else oScore++;

            updateScore();
            updateBoard();

            statusLabel->setText(
                QString("Player %1 Wins!").arg(QChar(result))
                );

            QMessageBox::information(
                this, "Game Over",
                QString("Player %1 Wins!").arg(QChar(result))
                );
        }
        else if (isFull(board))
        {
            gameOver = true;
            updateBoard();

            statusLabel->setText("It's a Draw!");

            QMessageBox::information(
                this, "Game Over", "It's a Draw!"
                );
        }
    }

    void makeMove(int index)
    {
        if (gameOver || board[index] != ' ')
            return;

        board[index] = currentPlayer;

        updateBoard();
        checkGame();

        if (gameOver)
            return;

        currentPlayer = currentPlayer == 'X' ? 'O' : 'X';

        if (modeBox->currentIndex() == 0)
        {
            statusLabel->setText(
                QString("Player %1's Turn").arg(QChar(currentPlayer))
                );
        }
        else
        {
            if (currentPlayer != humanSymbol)
            {
                statusLabel->setText("Computer's Turn");
                computerMove();
            }
            else
            {
                statusLabel->setText("Your Turn");
            }
        }
    }

    void computerMove()
    {
        if (gameOver) return;

        int move = computerChoice();

        if (move != -1)
            makeMove(move);
    }

    void newRound()
    {
        board.fill(' ');
        gameOver = false;

        humanSymbol = symbolBox->currentIndex() == 0 ? 'X' : 'O';

        if (modeBox->currentIndex() == 0)
        {
            currentPlayer = 'X';
            statusLabel->setText("Player X's Turn");
        }
        else
        {
            currentPlayer = humanSymbol;
            statusLabel->setText("Your Turn");
        }

        updateBoard();

        if (modeBox->currentIndex() == 1)
        {
            if (currentPlayer != humanSymbol)
                computerMove();
        }
    }

public:
    TicTacToe()
    {
        srand(static_cast<unsigned>(time(nullptr)));

        setWindowTitle("Tic Tac Toe - OOP Project");
        setMinimumSize(480, 620);

        setStyleSheet(
            "QWidget { background:#ffffff; color:#1e293b; }"
            "QComboBox { padding:7px; border:1px solid #cbd5e1;"
            "border-radius:6px; }"
            "QPushButton { padding:10px; border-radius:8px; }"
            );

        QVBoxLayout* mainLayout = new QVBoxLayout(this);

        QLabel* title = new QLabel("TIC TAC TOE");

        title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet(
            "font-size:30px;font-weight:bold;color:#2563eb;"
            );

        mainLayout->addWidget(title);

        modeBox = new QComboBox;
        modeBox->addItems({
            "Player vs Player",
            "Player vs Computer"
        });

        symbolBox = new QComboBox;
        symbolBox->addItems({"X", "O"});

        levelBox = new QComboBox;
        levelBox->addItems({"Easy", "Medium", "Hard"});

        QGridLayout* settings = new QGridLayout;

        settings->addWidget(new QLabel("Game Mode:"), 0, 0);
        settings->addWidget(modeBox, 0, 1);

        settings->addWidget(new QLabel("Your Symbol:"), 1, 0);
        settings->addWidget(symbolBox, 1, 1);

        settings->addWidget(new QLabel("Difficulty:"), 2, 0);
        settings->addWidget(levelBox, 2, 1);

        mainLayout->addLayout(settings);

        scoreLabel = new QLabel;
        scoreLabel->setAlignment(Qt::AlignCenter);
        scoreLabel->setStyleSheet(
            "font-size:20px;font-weight:bold;color:#0f172a;"
            );

        mainLayout->addWidget(scoreLabel);

        statusLabel = new QLabel;
        statusLabel->setAlignment(Qt::AlignCenter);
        statusLabel->setStyleSheet(
            "font-size:17px;font-weight:bold;color:#475569;"
            );

        mainLayout->addWidget(statusLabel);

        QGridLayout* grid = new QGridLayout;
        grid->setSpacing(8);

        for (int i = 0; i < 9; i++)
        {
            cells[i] = new QPushButton;

            cells[i]->setMinimumSize(105, 105);

            grid->addWidget(cells[i], i / 3, i % 3);

            connect(cells[i], &QPushButton::clicked,
                    this, [this, i]() {
                        if (modeBox->currentIndex() == 0 ||
                            currentPlayer == humanSymbol)
                        {
                            makeMove(i);
                        }
                    });
        }

        mainLayout->addLayout(grid);

        QPushButton* newButton = new QPushButton("New Round");
        QPushButton* resetButton = new QPushButton("Reset Score");

        newButton->setStyleSheet(
            "background:#2563eb;color:white;font-weight:bold;"
            );

        resetButton->setStyleSheet(
            "background:#475569;color:white;font-weight:bold;"
            );

        QHBoxLayout* buttons = new QHBoxLayout;

        buttons->addWidget(newButton);
        buttons->addWidget(resetButton);

        mainLayout->addLayout(buttons);

        connect(newButton, &QPushButton::clicked,
                this, [this]() { newRound(); });

        connect(resetButton, &QPushButton::clicked,
                this, [this]() {
                    xScore = 0;
                    oScore = 0;
                    updateScore();
                    newRound();
                });

        connect(modeBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int) {
                    bool computerMode = modeBox->currentIndex() == 1;

                    symbolBox->setEnabled(computerMode);
                    levelBox->setEnabled(computerMode);

                    newRound();
                });

        connect(symbolBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int) { newRound(); });

        connect(levelBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int) { newRound(); });

        symbolBox->setEnabled(false);
        levelBox->setEnabled(false);

        updateScore();
        newRound();
    }
};

#endif // MAINWINDOW_H
