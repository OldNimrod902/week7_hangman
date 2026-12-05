#include <bits/stdc++.h>

using namespace std;

bool stillPlaying = true;

void play() {

}

ifstream wordFile("words.txt");
char wordList[1000][100];
int wordCount;

void loadWords() {
    while(wordFile >> wordList[wordCount]) {
        wordCount++;
    }
}

void mainPage() {
    int option;
    cout << "Select an option below: " << endl;
    cout << "[1] Play" << endl;
    cout << "=========================" << endl;
    cout << "[0] Exit" << endl;
    cout << "Enter your option: ";
    cin >> option;

    if(option==1) {
        play();
    }
    else if(option==0) {
        stillPlaying = false;
    }
    else {
        cout << "No such option exists. ";
    }
}

int main() {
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
    while(stillPlaying) {
        mainPage();
    }
    return 0;
}