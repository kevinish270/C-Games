
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <windows.h>

using namespace std;

// COLORS
void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// HEADER
void header() {
    color(11);
    cout << "\n";
    cout << "  ==========================================\n";
    cout << "          H A N G M A N  E X T R E M E\n";
    cout << "             THE WORD CHALLENGE\n";
    cout << "  ==========================================\n";
    color(7);
}

// WELCOME SCREEN
void welcome() {
    system("cls");
    color(14);

    cout << "\n\n";
    cout << "       * * * * * * * * * * * * *\n";
    cout << "       *                       *\n";
    cout << "       *    WELCOME PLAYER!    *\n";
    cout << "       *                       *\n";
    cout << "       * * * * * * * * * * * * *\n";

    color(11);
    cout << "\n          HANGMAN EXTREME\n";
    cout << "        TEST YOUR KNOWLEDGE!\n";

    color(10);
    cout << "\n       Guess the word and WIN!\n";

    color(7);
    cout << "\n       Press ENTER to continue...";
    cin.get();
}

// HANGMAN DRAWING
void drawHangman(int wrong, int maxTries) {

    int stage = (wrong * 6) / maxTries;

    color(14);
    cout << "\n";
    cout << "          +---------+\n";
    cout << "          |         |\n";
    cout << "          |         ";

    if (stage >= 1) {
        color(12);
        cout << "O";
    }

    cout << "\n";

    color(14);
    cout << "          |        ";

    if (stage >= 3) {
        color(12);
        cout << "/";
    }
    else cout << " ";

    if (stage >= 2) {
        color(12);
        cout << "|";
    }
    else cout << " ";

    if (stage >= 4) {
        color(12);
        cout << "\\";
    }

    cout << "\n";

    color(14);
    cout << "          |        ";

    if (stage >= 5) {
        color(12);
        cout << "/";
    }
    else cout << " ";

    if (stage >= 6) {
        color(12);
        cout << " \\";
    }

    cout << "\n";

    color(14);
    cout << "          |\n";
    cout << "       ___|___\n";

    color(7);
}

// DISPLAY WORD
void displayWord(const string& word) {

    color(10);

    for (int i = 0; i < word.length(); i++) {
        cout << word[i] << "   ";
    }

    cout << "\n";
    color(7);
}

// CATEGORY WORDS
void getWords(string words[], int category, int& size) {

    if (category == 1) {
        string data[] = {
            "apple", "banana", "mango",
            "orange", "strawberry"
        };

        size = 5;

        for (int i = 0; i < size; i++)
            words[i] = data[i];
    }

    else if (category == 2) {
        string data[] = {
            "elephant", "lion", "monkey",
            "giraffe", "tiger"
        };

        size = 5;

        for (int i = 0; i < size; i++)
            words[i] = data[i];
    }

    else if (category == 3) {
        string data[] = {
            "computer", "keyboard", "internet",
            "software", "programming"
        };

        size = 5;

        for (int i = 0; i < size; i++)
            words[i] = data[i];
    }

    else if (category == 4) {
        string data[] = {
            "rwanda", "uganda", "kenya",
            "tanzania", "burundi"
        };

        size = 5;

        for (int i = 0; i < size; i++)
            words[i] = data[i];
    }

    else {
        string data[] = {
            "python", "javascript", "database",
            "html", "cplusplus"
        };

        size = 5;

        for (int i = 0; i < size; i++)
            words[i] = data[i];
    }
}

// HINT FEATURE
void useHint(string word, string& hiddenWord)
{
    bool hintAvailable = false;

    for (int i = 0; i < word.length(); i++)
    {
        if (hiddenWord[i] == '_')
        {
            hiddenWord[i] = word[i];
            hintAvailable = true;
            break;
        }
    }

    if (hintAvailable)
    {
        color(10);
        cout << "\n  HINT USED! ONE LETTER HAS BEEN REVEALED!\n";
    }
    else
    {
        color(14);
        cout << "\n  No hidden letters left!\n";
    }

    color(7);
}

// MAIN PROGRAM
int main() {

    srand(time(0));

    char playAgain = 'Y';
    int totalScore = 0;

    welcome();

    while (toupper(playAgain) == 'Y') {

        system("cls");
        header();

        int difficulty, category;
        int maxTries;

        color(14);
        cout << "\n  SELECT DIFFICULTY\n";

        color(10);
        cout << "  1. EASY    (8 attempts)\n";
        cout << "  2. MEDIUM  (6 attempts)\n";
        cout << "  3. HARD    (4 attempts)\n";

        color(7);
        cout << "\n  Enter choice: ";
        cin >> difficulty;

        if (difficulty < 1 || difficulty > 3) {
            cout << "\n  Invalid difficulty!";
            system("pause");
            continue;
        }

        if (difficulty == 1)
            maxTries = 8;
        else if (difficulty == 2)
            maxTries = 6;
        else
            maxTries = 4;

        system("cls");
        header();

        color(14);
        cout << "\n  SELECT WORD CATEGORY\n";

        color(11);
        cout << "  1. Fruits\n";
        cout << "  2. Animals\n";
        cout << "  3. Technology\n";
        cout << "  4. Countries\n";
        cout << "  5. Programming\n";

        color(7);
        cout << "\n  Enter category: ";
        cin >> category;

        if (category < 1 || category > 5) {
            cout << "\n  Invalid category!";
            system("pause");
            continue;
        }

        string words[5];
        int size = 0;

        getWords(words, category, size);

        string word = words[rand() % size];

        string hiddenWord(word.length(), '_');
        string guessedLetters = "";
        string wrongLetters = "";

        int wrongGuesses = 0;
        int score = 0;

        // GAME LOOP
        while (wrongGuesses < maxTries &&
               hiddenWord != word) {

            system("cls");
            header();

            color(14);
            cout << "\n  DIFFICULTY: ";

            if (difficulty == 1) cout << "EASY";
            else if (difficulty == 2) cout << "MEDIUM";
            else cout << "HARD";

            color(10);
            cout << "\n  CURRENT SCORE: " << totalScore + score;

            color(11);
            cout << "\n\n  GUESS THE HIDDEN WORD:\n\n";

            displayWord(hiddenWord);

            color(12);
            cout << "\n  WRONG LETTERS: " << wrongLetters;

            color(14);
            cout << "\n\n  ATTEMPTS: "
                 << wrongGuesses << "/" << maxTries;

            drawHangman(wrongGuesses, maxTries);

            string input;

            color(11);
            cout << "\n  ENTER ONE LETTER (OR H FOR HINT): ";
            cin >> input;

            // HINT KEY
            if (input == "H" || input == "h")
            {
                useHint(word, hiddenWord);

                wrongGuesses++;

                system("pause");
                continue;
            }

            if (input.length() != 1 ||
                !isalpha(static_cast<unsigned char>(input[0]))) {

                color(12);
                cout << "\n  Invalid input! Enter one letter.\n";
                system("pause");
                continue;
            }

            char guess = tolower(
                static_cast<unsigned char>(input[0])
            );

            if (guessedLetters.find(guess) != string::npos) {

                color(14);
                cout << "\n  You already guessed this letter!\n";
                system("pause");
                continue;
            }

            guessedLetters += guess;

            bool found = false;

            for (int i = 0; i < word.length(); i++) {

                if (word[i] == guess) {
                    hiddenWord[i] = guess;
                    found = true;
                }
            }

            if (found) {

                color(10);
                cout << "\n  CORRECT GUESS! +10 POINTS\n";

                score += 10;
            }
            else {

                wrongGuesses++;

                wrongLetters += guess;
                wrongLetters += " ";

                color(12);
                cout << "\n  WRONG GUESS! TRY AGAIN!\n";
            }

            system("pause");
        }

        // FINAL RESULTS
        system("cls");
        header();

        if (hiddenWord == word) {

            score += difficulty * 20;
            totalScore += score;

            color(10);
            cout << "\n\n       *** CONGRATULATIONS! ***\n";
            cout << "          YOU ARE A WINNER!\n";

            color(14);
            cout << "\n       +---------------------+\n";
            cout << "       |    VICTORY!         |\n";
            cout << "       +---------------------+\n";
        }

        else {

            color(12);
            cout << "\n\n          GAME OVER!\n";
            cout << "        BETTER LUCK NEXT TIME!\n";

            // SHOW COMPLETE HANGMAN AFTER LOSING
            drawHangman(maxTries, maxTries);
        }

        color(11);
        cout << "\n  THE CORRECT WORD WAS: ";

        color(10);
        cout << word << "\n";

        color(14);
        cout << "\n  ROUND SCORE: " << score;
        cout << "\n  TOTAL SCORE: " << totalScore;

        color(11);
        cout << "\n\n  PLAY AGAIN? (Y/N): ";

        color(7);
        cin >> playAgain;
    }

    system("cls");
    header();

    color(10);
    cout << "\n\n       THANK YOU FOR PLAYING!\n";

    color(14);
    cout << "\n       YOUR FINAL SCORE: "
         << totalScore << "\n";

    color(11);
    cout << "\n       SEE YOU NEXT TIME!\n\n";

    color(7);

    return 0;
}
