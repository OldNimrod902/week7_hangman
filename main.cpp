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
    cout << "======================================" << endl;
}

void clearConsole() {
    cout << "\033[2J\033[1;1H";
}

void playRandom() {
    int wrongGuesses = 0;
    char selectedWord[100];
    int index = rand() % wordCount;
    strcpy(selectedWord, wordList[index]);
    while(wrongGuesses <= 6) {
        
    }
}



void loadWords() {
    while(wordFile >> wordList[wordCount]) {
        wordCount++;
    }
}

void mainPage() {
    int option;
    cout << "+-----------------------+" << endl;
    cout << "| MAIN PAGE             |" << endl;
    cout << "+-----------------------+" << endl << endl;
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
    cout << "Failed to load any words. Make sure there is a words.txt file in the same folder as the executable, and it has at least 1 word." << endl;
    } 
    cout << endl << endl;
    while(stillPlaying) {
        mainPage();
    }
    return 0;
}