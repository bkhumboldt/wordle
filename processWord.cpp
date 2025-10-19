#include <string>

using namespace std;

const string DEFAULT = "90m";
const string GREEN = "32m";
const string YELLOW = "33m";

string processWord(string secret, string guess) {
    string save = guess;
    string toCombine[guess.length()];
    for(int i = 0; i < guess.length(); i++) toCombine[i] = DEFAULT;
    int totalGreen = 0;
    for(int i = 0; i < guess.length(); i++) {
        if(secret[i] == guess[i]) {
            secret[i] = ' ';
            guess[i] = '*';
            toCombine[i] = GREEN;
            totalGreen++;
            if(totalGreen == secret.length()) return "WIN";
        }
    }
    for(int i = 0; i < guess.length(); i++) {
        for(int j = 0; j < secret.length(); j++) {
            if(guess[i] == secret[j]) {
                toCombine[i] = YELLOW;
                secret[j] = ' ';
                break;
            }
        }
    }
    string toReturn = "";
    for(int i = 0; i < guess.length(); i++)
        toReturn = toReturn + "\e[1;" + toCombine[i] + save[i] + "\e[0m";
    return toReturn;
}