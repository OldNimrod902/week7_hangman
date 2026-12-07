#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

bool stillPlaying = true;
ifstream wordFile("words.txt");
char wordList[1000][100];
int wordCount;
bool fiveLetterWordle = false;
int difficulty = 1;
bool allowHints = true;

unsigned wonRandomAloneStat = 0;
unsigned lostRandomAloneStat = 0;
unsigned wonMultiplayerStat = 0;
unsigned lostMultiplayerStat = 0;
unsigned usedHintsStat = 0;
unsigned playedWordleStat = 0;
unsigned wonWordleStat = 0;
unsigned lostWordleStat = 0;
float avgWordleGuessesStat = 0;

void printHangman(int wrongGuesses) {
    cout << "    +----+" << endl;
    cout << "    |    |" << endl;
    cout << "    "; if(wrongGuesses >= 1) cout << "\033[31mo\033[0m"; else cout << " "; cout <<"    |" << endl;
    cout << "   "; if(wrongGuesses >= 3) cout << "/"; else cout << " "; if(wrongGuesses >= 2) cout << "|"; else cout << " "; if(wrongGuesses >= 4) cout << "\\"; else cout << " "; cout << "   |" << endl;
    cout << "   "; if(wrongGuesses >=5) cout << "/ "; else cout << "  "; if(wrongGuesses >= 6) cout << "\\"; else cout << " "; cout << "   |" << endl;
    cout << "        / \\" << endl;
    cout << "=====================" << endl;
}

void clearConsole() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void playWordle() {
    int guesses = 0;
    char guessedWords[6][100];
    char selectedWord[100];
    bool isWordGood=false;
    while(!isWordGood) {
        int index = rand() % wordCount;
        strcpy(selectedWord, wordList[index]);
        if(fiveLetterWordle && strlen(selectedWord) != 5) isWordGood=false;
        else isWordGood=true;
    }
    int length = strlen(selectedWord);
    char message[200] = {};
    bool endedWithVictory=false;

    while(guesses<6) {
        clearConsole();
        cout << "\033[32;1m[WORDLE \033[33mMODE]\033[0m" << endl;
        cout << "The word is " << length << " letters long." << endl;
        for(int i=0; i<guesses; i++) {
            int color[100] = {};
            int remainingLetters[26] = {};

            for(int j=0; j<length; j++) {
                if(guessedWords[i][j] == selectedWord[j]) color[j] = 2;
                else remainingLetters[selectedWord[j] - 'a']++;
            }

            for(int j=0; j<length; j++) {
                if(color[j] != 2 && remainingLetters[guessedWords[i][j] - 'a'] > 0) {
                    color[j] = 1;
                    remainingLetters[guessedWords[i][j] - 'a']--;
                }
            }

            for(int j=0; j<length; j++) {
                if(color[j] == 2) cout << "\033[30;42m";
                else if(color[j] == 1) cout << "\033[30;43m";
                else cout << "\033[30;47m";
                cout << (char)toupper(guessedWords[i][j]) << "\033[0m";
            }
            cout << endl;
        }
        for(int i=0; i<6-guesses; i++) {
            for(int j=0; j<length; j++) {
                cout << "\033[30;47m ";
            }
            cout << "\033[0m" << endl;
        }
        cout << message;
        message[0] = '\0';
        cout << "Enter a guess that is " << length << " letters long: ";
        cin >> guessedWords[guesses];
        if(strlen(guessedWords[guesses])==length) guesses++;
        else strcpy(message, "Invalid word length. ");
        if(guesses != 0 && strcmp(guessedWords[guesses-1], selectedWord) == 0) {
            endedWithVictory = true;
            break;
        }
    }

    clearConsole();

    for(int i=0; i<guesses; i++) {
        int color[100] = {};
        int remainingLetters[26] = {};

        for(int j=0; j<length; j++) {
            if(guessedWords[i][j] == selectedWord[j]) color[j] = 2;
            else remainingLetters[selectedWord[j] - 'a']++;
        }

        for(int j=0; j<length; j++) {
            if(color[j] != 2 && remainingLetters[guessedWords[i][j] - 'a'] > 0) {
                color[j] = 1;
                remainingLetters[guessedWords[i][j] - 'a']--;
            }
        }

        for(int j=0; j<length; j++) {
            if(color[j] == 2) cout << "\033[30;42m";
            else if(color[j] == 1) cout << "\033[30;43m";
            else cout << "\033[30;47m";
            cout << (char)toupper(guessedWords[i][j]) << "\033[0m";
        }
        cout << endl;
    }
    for(int i=0; i<6-guesses; i++) {
        for(int j=0; j<length; j++) {
            cout << "\033[30;47m ";
        }
        cout << "\033[0m" << endl;
    }


    if(endedWithVictory) {
        cout << "You guessed the word in " << guesses << " guesses!" << endl;
        avgWordleGuessesStat=(avgWordleGuessesStat*wonWordleStat+guesses)/(wonWordleStat+1);
        wonWordleStat++;
    }
    else {
        cout << "You failed! The word was " << selectedWord << "." << endl;
        lostWordleStat++;
    }
    playedWordleStat++;
    char option;
    while(true) {
        cout << "Would you like to play again? \033[36;1m[Y/N]\033[0m: ";
        cin >> option;
        cin.ignore(100, '\n');
        option = tolower(option);
        if(option == 'n' || option == 'y') break;
        cout << "Please enter either Y or N. ";
    }
    clearConsole();
    if(option=='y') playWordle();

}

void playGame(bool areHintsAllowed, bool randomMode) {
    bool guessedLetters[26] = {};
    bool endedWithVictory = false;
    int wrongGuesses = 0;
    char selectedWord[100];
    int hintLimit=2;
    if(randomMode) {
        bool isWordGood=false;
        while(!isWordGood) {
            int index = rand() % wordCount;
            strcpy(selectedWord, wordList[index]);
            if(difficulty==1) isWordGood=true;
            if(difficulty==2 && strlen(selectedWord)>=8) isWordGood=true;
            if(difficulty==3 && strlen(selectedWord)>=5 && strlen(selectedWord)<=7) isWordGood=true;
            if(difficulty==4 && strlen(selectedWord)<=4) isWordGood=true;
        }
    }
    else {
        cout << "\033[35m[CHOOSER]\033[0m" << endl;
        cout << "Choose a word for the \033[35m[GUESSER]\033[0m." << endl;
        cout << "\033[31m|\033[0m The entered phrase must be a single word" << endl;
        cout << "\033[31m|\033[0m it must contain only the 26 base letters of the latin alphabet" << endl;
        cout << "\033[31m|\033[0m with all letters being lowercase." << endl;
        cout << "\033[31m|\033[0m And make sure the \033[35m[GUESSER]\033[0m isn\'t looking!" << endl;
        cout << "Enter the word: "; cin >> selectedWord;
    }
    int length = strlen(selectedWord);
    char guess;
    char guessWord[100];
    char message[200] = {};
    int correctGuesses = 0;

    while(wrongGuesses < 6) {
        clearConsole();
        if(!randomMode) cout << "\033[35m[GUESSER]\033[0m" << endl << endl;
        cout << "\033[33mYou have " << 6-wrongGuesses << " body parts left.\033[0m" << endl << endl;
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
        if(areHintsAllowed) cout << "Enter a letter to guess.\nIf you'd like to guess the word, enter \033[36;1m[0]\033[0m\nFor a hint, enter \033[36;1m[1]\033[0m (NOTE: It will count as a wrong guess, you have " << hintLimit << " hints left)\nDo not enter more than one character: ";
        else cout << "Enter a letter to guess.\nIf you'd like to guess the word, enter \033[36;1m[0]\033[0m\nDo not enter more than one character: ";
        cin >> guess;
        cin.ignore(100, '\n');
        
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

        else if(guess == '1' && areHintsAllowed) {
            if(wrongGuesses == 5) {
                strcpy(message, "\033[31mYou cannot get a hint, as you have only one wrong guess left.\033[0m");
            }
            else if(hintLimit == 0) {
                strcpy(message, "\033[31mYou have used up all of your hint(s).\033[0m");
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
                hintLimit--;
                usedHintsStat++;
            }
        }
        else if(!isalpha(guess)) {
            strcpy(message, "That is not a letter.");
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
        if(randomMode) wonRandomAloneStat++;
        else wonMultiplayerStat++;
    }
    else {
        cout << "\033[1;31mYou failed!\033[0m" << endl;
        cout << "The word was " << selectedWord << endl;
        if(randomMode) lostRandomAloneStat++;
        else lostMultiplayerStat++;
    }

    char option;
    while(true) {
        cout << "Would you like to play again? \033[36;1m[Y/N]\033[0m: ";
        cin >> option;
        cin.ignore(100, '\n');
        option = tolower(option);
        if(option == 'n' || option == 'y') break;
        cout << "Please enter either Y or N. ";
    }
    clearConsole();
    if(option=='y') playGame(areHintsAllowed, randomMode);
}

void loadWords() {
    while(wordFile >> wordList[wordCount]) {
        wordCount++;
    }
}

void settings() {
    char option;
    cout << "\033[1;36m+------------------------------------------------+" << endl;
    cout << "|                    SETTINGS                    |" << endl;
    cout << "+------------------------------------------------+\033[0m" << endl;
    cout << "|     \033[1mSelect an option below:\033[0m                    |" << endl;
    cout << "| \033[36;1m[1]\033[0m Wordles can only be 5 letters long   ";
    if(fiveLetterWordle) cout << "\033[32m [ON]\033[0m |" << endl; else cout << "\033[31m[OFF]\033[0m |" << endl;
    cout << "| \033[36;1m[2]\033[0m Set difficulty for random mode             |" << endl;
    cout << "| \033[36;1m[3]\033[0m Allow hints in random mode           ";
    if(allowHints) cout << "\033[32m [ON]\033[0m |" << endl; else cout << "\033[31m[OFF]\033[0m |" << endl;
    cout << "+------------------------------------------------+" << endl;
    cout << "| \033[36;1m[0]\033[0m Exit                                       |" << endl;
    cout << "| \033[31;1mNOTE:\033[0m Please make sure that you actually have  |" << endl;
    cout << "| words in the file for the filters you select.  |" << endl;
    cout << "+------------------------------------------------+" << endl;
    cout << "  Enter your option: ";
    cin >> option;

    cin.ignore(100, '\n');

    clearConsole();

    if(option=='1') {
        fiveLetterWordle=!fiveLetterWordle;
        settings();
    }
    else if(option=='2') {
        char difficultyOption;
        cout << "+------------------------------------------------+" << endl;
        cout << "| DIFFICULTY SETTINGS                    \033[36;1m";
        if(difficulty==1) cout << "   [ANY]\033[0m|" << endl;
        else if(difficulty==2) cout << "  [EASY]\033[0m|" << endl;
        else if(difficulty==3) cout << "[NORMAL]\033[0m|" << endl;
        else if(difficulty==4) cout << "  [HARD]\033[0m|" << endl;
        cout << "+------------------------------------------------+\033[0m" << endl;
        cout << "| Select a difficulty                            |" << endl;
        cout << "| \033[36;1m[1]\033[0m Words can have any amount of letters       |" << endl;
        cout << "| \033[36;1m[2]\033[0m Easy (8 or more letters)                   |" << endl;
        cout << "| \033[36;1m[3]\033[0m Normal (5-7 letters)                       |" << endl;
        cout << "| \033[36;1m[4]\033[0m Hard (4 or less letters)                   |" << endl;
        cout << "+------------------------------------------------+" << endl;
        cout << "  Select difficulty: ";
        cin >> difficultyOption;
        if(difficultyOption == '1') difficulty=1;
        else if(difficultyOption == '2') difficulty=2;
        else if(difficultyOption == '3') difficulty=3;
        else if(difficultyOption == '4') difficulty=4;
        else {
            clearConsole();
            settings();
        }
        clearConsole();
    }
    else if(option=='3') {
        allowHints=!allowHints;
        settings();
    }
    else if(option!='0') {
        cout << "No such option exists." << endl;
        settings();
    }
}

void statistics() {
    cout << "\033[1;36m+------------------------------------------------+" << endl;
    cout << "|                   STATISTICS                   |" << endl;
    cout << "+------------------------------------------------+\033[0m" << endl;
    cout << "| You played " << wonRandomAloneStat + lostRandomAloneStat << " rounds in the random hangman mode." << endl;
    cout << "| You won " << wonRandomAloneStat << " rounds out of them, and lost " << lostRandomAloneStat << "." << endl;
    cout << "| So your win-rate is ";
    if(wonRandomAloneStat + lostRandomAloneStat != 0) cout << 100.0f * (float)wonRandomAloneStat/(wonRandomAloneStat + lostRandomAloneStat) << "%." << endl; else cout << "0%." << endl;
    cout << "| You resorted to using hints " << usedHintsStat <<  " times.";
    if(usedHintsStat==0) cout << " Keep it that way.";
    cout << endl << "+" << endl;
    cout << "| You played " << wonMultiplayerStat + lostMultiplayerStat << " rounds with a friend." << endl; 
    cout << "| The guesser won " << wonMultiplayerStat << " times and the chooser won " << lostMultiplayerStat << " times." << endl;
    cout << "+" << endl;
    cout << "| You played " << playedWordleStat << " rounds of Wordle." << endl;
    cout << "| Of which you have won " << wonWordleStat << " times and lost " << lostWordleStat << " times." << endl;
    cout << "| You guessed a word in avg. " << avgWordleGuessesStat << " guesses and had a success rate of ";
    if(playedWordleStat != 0) cout << 100.0f * (float)wonWordleStat/playedWordleStat << "%." << endl; else cout << "0%." << endl;
    cout << endl << "Press \033[36;1m[ENTER]\033[0m to go back to main menu." << endl;
    cin.get();
    clearConsole();
}

void mainPage() {
    char option;
    cout << "\033[1;34m+--------------------------------------+" << endl;
    cout << "|              MAIN  PAGE              |" << endl;
    cout << "+--------------------------------------+\033[0m" << endl;
    cout << "|     \033[1mSelect an option below:\033[0m          |" << endl;
    cout << "| \033[36;1m[1]\033[0m Play alone                       |" << endl;
    cout << "| \033[36;1m[2]\033[0m Play with a friend               |" << endl;
    cout << "| \033[36;1m[3]\033[0m Wordle mode                      |" << endl;
    cout << "+--------------------------------------+" << endl;
    cout << "| \033[36;1m[8]\033[0m Statistics                       |" << endl;
    cout << "| \033[36;1m[9]\033[0m Settings                         |" << endl;
    cout << "+--------------------------------------+" << endl;
    cout << "| \033[36;1m[0]\033[0m Exit                             |" << endl;
    cout << "+--------------------------------------+" << endl;
    cout << "  Enter your option: ";
    cin >> option;

    cin.ignore(100, '\n');

    clearConsole();

    if(option=='1') {
        playGame(allowHints, true);
    }
    else if(option=='2') {
        playGame(false, false);
    }
    else if(option=='3') {
        playWordle();
    }
    else if(option=='8') {
        statistics();
    }
    else if(option=='9') {
        settings();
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
    cout << "        / \\" << endl;
    cout << "========================================" << endl;
    if (wordCount != 0) cout << "Loaded " << wordCount << " words" << endl;
    else {
        cout << "\033[31;1mFailed to load any words.\033[0m Make sure there is a \033[4mwords.txt\033[0m file\nin \033[4;1mthe same folder as the executable\033[0m, and that it has at least 1 word in it." << endl;
        cout << "Press \033[36;1m[ENTER]\033[0m to close." << endl;
        stillPlaying = false;
        cin.get();
    } 

    cout << endl << endl;
    
    while(stillPlaying) {
        mainPage();
    }
    return 0;
}