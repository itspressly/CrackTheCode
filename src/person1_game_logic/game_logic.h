#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

const int CODE_LENGTH = 4;
const int MAX_ATTEMPTS = 8;

// Stores feedback for one submitted guess
struct GuessFeedback
{
    int correctPositions = 0;
    int wrongPositions = 0;
};

struct GameState
{
    int secretCode[CODE_LENGTH];
    int currentGuess[CODE_LENGTH];
    int guessLength = 0;

    // Previous guesses and their feedback
    int guessHistory[MAX_ATTEMPTS][CODE_LENGTH];
    GuessFeedback feedbackHistory[MAX_ATTEMPTS];

    // Latest feedback
    GuessFeedback feedback;

    // Game progress
    int attemptsUsed = 0;
    int score = 0;

    bool won = false;
    bool gameOver = false;
};

// Function declarations
void startNewGame(GameState& game);

bool addDigit(GameState& game, int digit);
bool removeLastDigit(GameState& game);
bool clearGuess(GameState& game);

bool submitGuess(GameState& game);

#endif