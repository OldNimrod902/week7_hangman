#include <bits/stdc++.h>

using namespace std;

bool stillPlaying = true;
ifstream wordFile("words.txt");
char wordList[1000][100];
int wordCount;

void printHangman(int wrongGuesses) {
    cout << "    +----+" << endl;
    cout << "    |    |" << endl;
    cout << "    "; if(wrongGuesses >= 1) cout << "\033[31mo\033[0m"; else cout << " "; cout <<"    |" << endl;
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
                cout << "\033[4m" << selectedWord[i] << "\033[0m ";
            }
            else cout << "\033[4m \033[0m ";
        }
        cout << endl << endl;
        if(wrongGuesses != 0) {
            cout << endl << endl << "\033[33;4mWrong guesses: ";
            for(int i=0; i<26; i++) {
                char letter = 'a' + i;
                if(guessedLetters[i] && strchr(selectedWord, letter) == NULL) {
                    cout << letter << " "; 
                }
            }
            cout << "\033[0m" << endl << endl;
        }
        cout << message << endl;
        message[0] = '\0';
        cout << "Enter a letter to guess.\nIf you'd like to guess the word, enter \033[36;1m[0]\033[0m\nFor a hint, enter \033[36;1m[1]\033[0m (NOTE: It will count as a wrong guess)\nDo not enter more than one character: ";
        cin >> guess;
        if(guess == '0') {
            cout << "Enter your guess for the word.\033[31m If not right, it will count as \033[31;4mtwo wrong guesses\033[0m: ";
            cin >> guessWord;
            if(strcmp(guessWord, selectedWord) == 0) {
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
        cout << "\033[1;32mYou solved the puzzle!\033[0m" << endl;
    }
    else {
        cout << "\033[1;31mYou failed!\033[0m" << endl;
    }
    cout << "Press \033[36;1m[ENTER]\033[0m to return to main menu.";
    cin.ignore();
    cin.get();
    clearConsole();
}

void playWithFriend() {
    bool guessedLetters[26] = {};
    bool endedWithVictory = false;
    int wrongGuesses = 0;
    char chosenWord[100];
    char guess;
    char guessWord[100];
    char message[200] = {};
    int correctGuesses = 0;

    cout << "\033[35m[CHOOSER]\033[0m" << endl;
    cout << "Choose a word for the \033[35m[GUESSER]\033[0m." << endl;
    cout << "\033[31m|\033[0m The entered phrase must be a single word" << endl;
    cout << "\033[31m|\033[0m it must contain only the 26 base letters of the latin alphabet" << endl;
    cout << "\033[31m|\033[0m with all letters being lowercase." << endl;
    cout << "\033[31m|\033[0m And make sure the \033[35m[GUESSER]\033[0m isn\'t looking!." << endl;
    cout << "Enter the word: "; cin >> chosenWord;
    int length = strlen(chosenWord);

    while(wrongGuesses < 6) {
        clearConsole();
        cout << "\033[35m[GUESSER]\033[0m" << endl << endl;
        printHangman(wrongGuesses);
        if(correctGuesses == length) {
            endedWithVictory = true;
            break;
        }
        for(int i=0; i<length; i++) {
            if(guessedLetters[chosenWord[i] - 'a']) {
                cout << "\033[4m" << chosenWord[i] << "\033[0m ";
            }
            else cout << "\033[4m \033[0m ";
        }
        cout << endl << endl;
        if(wrongGuesses != 0) {
            cout << endl << endl << "\033[33;4mWrong guesses: ";
            for(int i=0; i<26; i++) {
                char letter = 'a' + i;
                if(guessedLetters[i] && strchr(chosenWord, letter) == NULL) {
                    cout << letter << " "; 
                }
            }
            cout << "\033[0m" << endl << endl;
        }
        cout << message << endl;
        message[0] = '\0';
        cout << "Enter a letter to guess.\nIf you'd like to guess the word, enter \033[36;1m[0]\033[0m\nDo not enter more than one character: ";
        cin >> guess;
        if(guess == '0') {
            cout << "Enter your guess for the word.\033[31m If not right, it will count as \033[31;4mtwo wrong guesses\033[0m: ";
            cin >> guessWord;
            if(strcmp(guessWord, chosenWord) == 0) {
                endedWithVictory = true;
                break;
            }
            else {
                strcpy(message, "You are wrong!");
                wrongGuesses += 2;
            }
        }
        else {
            guess = tolower(guess);
            if(guessedLetters[guess - 'a']) {
                strcpy(message, "You already guessed that.");
            }
            else {
                guessedLetters[guess - 'a'] = true;
                if(strchr(chosenWord, guess) == NULL) {
                    wrongGuesses++;
                }
                else {
                    for(int i=0; i<length; i++) {
                        if(chosenWord[i] == guess) correctGuesses++;
                    }

                }
            }
        }

    }
    clearConsole();
    printHangman(wrongGuesses);
    if(endedWithVictory) {
        cout << "\033[1;32mYou solved the puzzle!\033[0m" << endl;
    }
    else {
        cout << "\033[1;31mYou failed!\033[0m" << endl;
    }
    cout << "Press \033[36;1m[ENTER]\033[0m to return to main menu.";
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
    char option;
    cout << "\033[1;34m+--------------------------------------+" << endl;
    cout << "| MAIN PAGE                            |" << endl;
    cout << "+--------------------------------------+\033[0m" << endl << endl;
    cout << "Select an option below: " << endl;
    cout << "\033[36;1m[1]\033[0m Play alone" << endl;
    cout << "\033[36;1m[2]\033[0m Play with a friend" << endl;
    cout << "=========================" << endl;
    cout << "\033[36;1m[0]\033[0m Exit" << endl;
    cout << "Enter your option: ";
    cin >> option;

    cin.ignore(100, '\n');

    clearConsole();

    if(option=='1') {
        playRandom();
    }
    else if(option=='2') {
        playWithFriend();
    }
    else if(option=='0') {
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
    cout << "    \033[31mo\033[0m    | \033[1;36mHANGMAN\033[0m\033[36m but C++\033[0m" << endl;
    cout << "   /|\\   | \033[32mBy \033[1mTimoti902\033[0m\033[32m for Terra\033[0m" << endl;
    cout << "   / \\   |" << endl;
    cout << "         |" << endl;
    cout << "========================================" << endl;
    if (wordCount != 0) cout << "Loaded " << wordCount << " words" << endl;
    else {
        cout << "\033[31;1mFailed to load any words.\033[0m Make sure there is a \033[4mwords.txt\033[0m file\nin \033[4;1mthe same folder as the executable\033[0m, and that it has at least 1 word in it." << endl;
        cout << "Press \033[36;1m[ENTER]\033[0m to close." << endl;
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