#include <bits/stdc++.h>

using namespace std;

bool stillPlaying = true;
ifstream wordFile("words.txt");
char wordList[1000][100];
int wordCount;

void printHangman(int wrongGuesses) {
    cout << "    +----+" << endl;
    cout << "    |    |" << endl;
    cout << "    "; if(wrongGuesses >= 1) cout << "o"; else cout << " "; cout <<"    |" << endl;
    cout << "   "; if(wrongGuesses >= 3) cout << "/"; else cout << " "; if(wrongGuesses >= 2) cout << "|"; else cout << " "; if(wrongGuesses >= 4) cout << "\\"; else cout << " "; cout << "   |" << endl;
    cout << "   "; if(wrongGuesses >=5) cout << "/ "; else cout << "  "; if(wrongGuesses >= 6) cout << "\\"; else cout << " "; cout << "   |" << endl;
    cout << "         |" << endl;
    cout << "=====================" << endl;
}

void clearConsole() {
    cout << "\033[2J\033[1;1H";
}

void playRandom() {
    bool guessedLetters[26] = {};
    bool endedWithVictory = false;
    int wrongGuesses = 0;
    char selectedWord[100];
    int index = rand() % wordCount;
    strcpy(selectedWord, wordList[index]);
    int length = strlen(selectedWord);
    char guess;
    char guessWord[100];
    char message[200] = {};
    int correctGuesses = 0;

    while(wrongGuesses < 6) {
        clearConsole();
        printHangman(wrongGuesses);
        if(correctGuesses == length) {
            endedWithVictory = true;
            break;
        }
        for(int i=0; i<length; i++) {
            if(guessedLetters[selectedWord[i] - 'a']) {
                cout << selectedWord[i] << " ";
            }
            else cout << "_ ";
        }
        cout << endl << endl;
        if(wrongGuesses != 0) {
            cout << endl << endl << "Wrong guesses: ";
            for(int i=0; i<26; i++) {
                char letter = 'a' + i;
                if(guessedLetters[i] && strchr(selectedWord, letter) == NULL) {
                    cout << letter << " "; 
                }
            }
            cout << endl << endl;
        }
        cout << message << endl;
        message[0] = '\0';
        cout << "Enter a letter to guess.\nIf you'd like to guess the word, enter [0]\nFor a hint, enter [1] (NOTE: It will count as a wrong guess)\nDo not enter more than one character: ";
        cin >> guess;
        if(guess == '0') {
            cout << "Enter your guess for the word. If not right, it will count as two wrong guesses: ";
            cin >> guessWord;
            if(strcmp(guessWord, selectedWord) == 0) {
                strcpy(message, "You are right!");
                endedWithVictory = true;
                break;
            }
            else {
                strcpy(message, "You are wrong!");
                wrongGuesses += 2;
            }
        }

        else if(guess == '1') {
            if(wrongGuesses == 5) {
                strcpy(message, "\033[31mYou cannot get a hint, as you have only one wrong guess left.\033[0m");
            } 
            else {
                strcpy(message, "One letter is revealed.");
                bool failedRandom=false;
                do {
                    int random = rand() % 26;
                    char randomLetter = 'a' + random;
                    if(guessedLetters[random] || strchr(selectedWord, randomLetter) == NULL) failedRandom=true;
                    else {
                        guessedLetters[random]=true;
                        failedRandom=false;
                        for(int i=0; i<length; i++) {
                            if(selectedWord[i] == randomLetter) correctGuesses++;
                        }
                    }
                } while(failedRandom);
                wrongGuesses++;
            }
        }

        else {
            guess = tolower(guess);
            if(guessedLetters[guess - 'a']) {
                strcpy(message, "You already guessed that.");
            }
            else {
                guessedLetters[guess - 'a'] = true;
                if(strchr(selectedWord, guess) == NULL) {
                    wrongGuesses++;
                }
                else {
                    for(int i=0; i<length; i++) {
                        if(selectedWord[i] == guess) correctGuesses++;
                    }

                }
            }
        }

    }
    clearConsole();
    printHangman(wrongGuesses);
    if(endedWithVictory) {
        cout << "You solved the puzzle!" << endl;
    }
    else {
        cout << "You failed!" << endl;
    }
    cout << "Press enter to return to main menu.";
    cin.ignore();
    cin.get();
    clearConsole();
}



void loadWords() {
    while(wordFile >> wordList[wordCount]) {
        wordCount++;
    }
}

void mainPage() {
    int option;
    cout << "\033[1;34m+-----------------------+" << endl;
    cout << "| MAIN PAGE             |" << endl;
    cout << "+-----------------------+\033[0m" << endl << endl;
    cout << "Select an option below: " << endl;
    cout << "[1] Play alone" << endl;
    cout << "=========================" << endl;
    cout << "[0] Exit" << endl;
    cout << "Enter your option: ";
    cin >> option;

    clearConsole();

    if(option==1) {
        playRandom();
    }
    else if(option==0) {
        stillPlaying = false;
    }
    else {
        cout << "No such option exists." << endl;
    }
}

int main() {
    srand(time(0));
    loadWords();
    cout << "    +----+" << endl;
    cout << "    |    |" << endl;
    cout << "    o    | HANGMAN but C++" << endl;
    cout << "   /|\\   | By Timoti902 for Terra" << endl;
    cout << "   / \\   |" << endl;
    cout << "         |" << endl;
    cout << "======================================" << endl;
    if (wordCount != 0) cout << "Loaded " << wordCount << " words" << endl;
    else {
        cout << "Failed to load any words. Make sure there is a words.txt file\nin the same folder as the executable, and that it has at least 1 word." << endl;
        cout << "Press enter to close." << endl;
        stillPlaying = false;
        cin.ignore();
        cin.get();
    } 

    cout << endl << endl;
    
    while(stillPlaying) {
        mainPage();
    }
    return 0;
}