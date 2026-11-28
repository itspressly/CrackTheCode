#include "game_logic.h"

#include <random>
#include <chrono>

using namespace std;


// PHASE 1: Start a new game
void startNewGame(GameState& game)
{
    // Reset all game information
    game = GameState{};

    // Generate a changing seed using the system clock
    static mt19937 generator(
        static_cast<unsigned>(
            chrono::steady_clock::now().time_since_epoch().count()
        )
    );

    // Generate random digits between 0 and 9
    uniform_int_distribution<int> distribution(0, 9);

    // Generate four unique digits
    for (int i = 0; i < CODE_LENGTH; i++)
    {
        bool duplicate;

        do
        {
            duplicate = false;

            game.secretCode[i] = distribution(generator);

            // Check whether the digit already exists
            for (int j = 0; j < i; j++)
            {
                if (game.secretCode[i] == game.secretCode[j])
                {
                    duplicate = true;
                    break;
                }
            }

        } while (duplicate);
    }
}


// PHASE 4: Add a digit to the current guess
bool addDigit(GameState& game, int digit)
{
    // Prevent input if the game has ended
    if (game.gameOver)
        return false;

    // Only accept digits between 0 and 9
    if (digit < 0 || digit > 9)
        return false;

    // Do not allow more than four digits
    if (game.guessLength >= CODE_LENGTH)
        return false;

    // Prevent repeated digits
    for (int i = 0; i < game.guessLength; i++)
    {
        if (game.currentGuess[i] == digit)
            return false;
    }

    // Add the digit to the current guess
    game.currentGuess[game.guessLength] = digit;

    game.guessLength++;

    return true;
}


// Remove the most recently entered digit
bool removeLastDigit(GameState& game)
{
    if (game.gameOver || game.guessLength == 0)
        return false;

    game.guessLength--;

    game.currentGuess[game.guessLength] = 0;

    return true;
}


// Clear the entire current guess
bool clearGuess(GameState& game)
{
    if (game.gameOver)
        return false;

    for (int i = 0; i < CODE_LENGTH; i++)
    {
        game.currentGuess[i] = 0;
    }

    game.guessLength = 0;

    return true;
}


// PHASE 5–8: Submit, compare, store feedback and calculate score
bool submitGuess(GameState& game)
{
    // Prevent submissions after the game ends
    if (game.gameOver)
        return false;

    // Check that exactly four digits have been entered
    if (game.guessLength != CODE_LENGTH)
        return false;

    // Prevent more than eight attempts
    if (game.attemptsUsed >= MAX_ATTEMPTS)
        return false;


    // Reset the latest feedback
    game.feedback = GuessFeedback{};


    // Compare the player's guess against the secret code
    for (int i = 0; i < CODE_LENGTH; i++)
    {
        for (int j = 0; j < CODE_LENGTH; j++)
        {
            if (game.currentGuess[i] == game.secretCode[j])
            {
                if (i == j)
                {
                    game.feedback.correctPositions++;
                }
                else
                {
                    game.feedback.wrongPositions++;
                }

                break;
            }
        }
    }


    // Store the submitted guess in history
    for (int i = 0; i < CODE_LENGTH; i++)
    {
        game.guessHistory[game.attemptsUsed][i] =
            game.currentGuess[i];
    }

    // Store the feedback for this attempt
    game.feedbackHistory[game.attemptsUsed] = game.feedback;


    // Increase the number of attempts used
    game.attemptsUsed++;


    // PHASE 7: Check whether the player has won
    if (game.feedback.correctPositions == CODE_LENGTH)
    {
        game.won = true;
        game.gameOver = true;

        // PHASE 8: Calculate the winning score
        game.score = 1000 - (game.attemptsUsed * 100);
    }

    // Check whether the player has lost
    else if (game.attemptsUsed >= MAX_ATTEMPTS)
    {
        game.won = false;
        game.gameOver = true;

        game.score = 0;
    }


    // Clear the current guess for the next attempt
    for (int i = 0; i < CODE_LENGTH; i++)
    {
        game.currentGuess[i] = 0;
    }

    game.guessLength = 0;


    // The guess was successfully submitted
    return true;
}