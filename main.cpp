#include <iostream>
#include <fstream>
#include <string>
#include "processWord.h"
#include "readWords.h"

using namespace std;

const int MAX_TRIES = 6;

int main() {
    cout << boolalpha;

    string validWords = readWords("valid-wordle-words.txt");
    string validAnswers = readWords("valid-wordle-answers.txt");

    cout << "\033[2J";

    srand((unsigned) time(NULL));
    int temp = (rand() % 2315) * 6;

    string answer = validAnswers.substr(temp, 5);
    //answer = "roomy";
    bool won = false;
    int i;
    for(i = 0; i < MAX_TRIES; i++) {
        string guess;
        cout << "\033[2A\33[2K\r\033[2BMake a guess: ";
        cin >> guess;
        //guess = guess.toLowerCase();
        if(guess == "q") return EXIT_SUCCESS;
        if(guess.length() == 5 && validWords.find(guess) != -1) {
            string result = processWord(answer, guess);
            if(result == "WIN") {
                cout << endl;
                won = true;
                break;
            } else {
                cout << result << endl;
            }
        } else {
            cout << "Invalid guess" << endl;
            i--;
            continue;
        }
    }
    cout << "\033[2A\33[2K\r\033[B\n";
    if(won) {
        cout << "\e[1;32m" << answer << "\e[0m\n\n";
        cout << "You got it in " << (i+1) << " tries!" << endl;
    }
    else cout << "You lost, it was \033[1;31m" << answer << "\033[0m\n";

    cout << "Play again? (y/n) : ";
    string again;
    cin >> again;
    if(again == "y") main();

    return EXIT_SUCCESS;
}
