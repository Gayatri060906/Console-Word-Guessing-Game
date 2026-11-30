#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <set>
#include <random>
#include <algorithm>
#include <cctype>

using namespace std;

const int MAX_LIVES = 6;

vector<string> loadWords() {
    vector<string> words;
    ifstream file("words.txt");
    string word;

    while (getline(file, word)) {
        if (!word.empty()) {
            transform(word.begin(), word.end(), word.begin(),
                      [](unsigned char c) { return toupper(c); });
            words.push_back(word);
        }
    }

    return words;
}

void displayHangman(int lives) {
    const string stages[] = {
        "  +---+\n  |   |\n  O   |\n /|\\  |\n / \\  |\n      |\n=========",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n /    |\n      |\n=========",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n      |\n      |\n=========",
        "  +---+\n  |   |\n  O   |\n /|   |\n      |\n      |\n=========",
        "  +---+\n  |   |\n  O   |\n  |   |\n      |\n      |\n=========",
        "  +---+\n  |   |\n  O   |\n      |\n      |\n      |\n=========",
        "  +---+\n  |   |\n      |\n      |\n      |\n      |\n========="
    };

    cout << stages[lives] << endl;
}

void displayWord(const string& word, const set<char>& guessed) {
    cout << "\nWord: ";

    for (char ch : word) {
        if (guessed.count(ch))
            cout << ch << " ";
        else
            cout << "_ ";
    }

    cout << endl;
}

bool isWordGuessed(const string& word,
                   const set<char>& guessed) {
    for (char ch : word) {
        if (!guessed.count(ch))
            return false;
    }

    return true;
}

void playGame(const vector<string>& words, int& score) {
    static random_device rd;
    static mt19937 gen(rd());

    uniform_int_distribution<int> dist(0, words.size() - 1);

    string secret = words[dist(gen)];
    set<char> guessed;
    int lives = MAX_LIVES;

    cout << "\n========== HANGMAN GAME ==========\n";
    cout << "Guess the secret word!\n";

    while (lives > 0) {
        displayHangman(lives);
        displayWord(secret, guessed);

        cout << "Remaining lives: " << lives << endl;
        cout << "Guessed letters: ";

        for (char ch : guessed)
            cout << ch << " ";

        cout << "\nEnter a letter: ";

        string input;
        getline(cin, input);

        if (input.length() != 1 ||
            !isalpha(static_cast<unsigned char>(input[0]))) {
            cout << "Invalid input! Enter one alphabet only.\n";
            continue;
        }

        char guess = toupper(static_cast<unsigned char>(input[0]));

        if (guessed.count(guess)) {
            cout << "You already guessed this letter!\n";
            continue;
        }

        guessed.insert(guess);

        if (secret.find(guess) != string::npos) {
            cout << "Correct guess!\n";
        } else {
            cout << "Wrong guess!\n";
            lives--;
        }

        if (isWordGuessed(secret, guessed)) {
            cout << "\nCongratulations! You won!\n";
            cout << "Secret word: " << secret << endl;

            score += lives * 10;
            cout << "Points earned: " << lives * 10 << endl;
            return;
        }
    }

    displayHangman(lives);
    cout << "\nGame Over! You lost.\n";
    cout << "The secret word was: " << secret << endl;
    cout << "Points earned: 0\n";
}

int main() {
    vector<string> words = loadWords();

    if (words.empty()) {
        cout << "Error: words.txt not found or empty!\n";
        cout << "Place words.txt in the same folder as main.cpp.\n";
        return 1;
    }

    int score = 0;
    char choice;

    cout << "================================\n";
    cout << "       HANGMAN WORD GAME\n";
    cout << "================================\n";

    do {
        playGame(words, score);

        cout << "\nCurrent total score: " << score << endl;
        cout << "\nDo you want to play again? (Y/N): ";

        string answer;
        getline(cin, answer);

        choice = answer.empty() ? 'N' :
                 toupper(static_cast<unsigned char>(answer[0]));

    } while (choice == 'Y');

    cout << "\n================================\n";
    cout << "       FINAL GAME SUMMARY\n";
    cout << "================================\n";
    cout << "Total Score: " << score << endl;
    cout << "Thank you for playing!\n";

    return 0;
}