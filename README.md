# Hangman _but C++_

This is a C++ terminal app, in which you can play Hangman and Wordle.

I improved my C++ skills with this project, as i used more complex algorithms this time, and also discovered and used ANSI font styling.

<img width="577" height="606" alt="image" src="https://github.com/user-attachments/assets/b94661c6-fb35-4323-be76-682b3ba8442a" />
<img width="663" height="361" alt="image" src="https://github.com/user-attachments/assets/763ed603-6503-47eb-87e8-937c72910561" />
<img width="856" height="321" alt="image" src="https://github.com/user-attachments/assets/b6218fbd-0741-4a47-aca3-c2ddde8d24b4" />
<img width="1088" height="578" alt="image" src="https://github.com/user-attachments/assets/21ec053b-c38a-44a7-8f79-c28b9e9ed709" />


## Features

You can do the following in the game:

- play Hangman with random words
- play Hangman with a friend
- play Wordle with random words
- view stats about your rounds of games
- edit settings to make the game play your way

## How to run

You can do it the easy way or the hard way

1st method: download the `hangman.exe` from the release v1.0.0 (ONLY ON WINDOWS)

2nd method: clone the repo, and compile the `main.cpp` file. It should run on any platform, as it doesn't use any platform specific features.

Also, make sure that there is a `words.txt` file in the same folder as the executable, with words in them. Please note that because of the ANSI color coding, the app might not work on older Windows terminals.

## How to actually use it

You can navigate the app using keys from your keyboard.

On each screen enter the number of the menu you'd like to select.

__Make sure that there is a `words.txt` file in the same folder as the executable, and it actually has at least one word in it. The app will not work without it.__

You can use the `words.txt` I included in the repo, which only has words for demo porpuses, or write your own. In the file, all words should be lowercase, and separated by a space/new line, like this: `door table phone`

Also, you should enter only lowercase letters everywhere, as capitalised letters/numbers/symbols will most likely break the app.
