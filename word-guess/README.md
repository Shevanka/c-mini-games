# Word Guess

A simple terminal-based word guessing game written in C.

This program challenges users to guess a hidden word within a limited number of attempts, focusing on string manipulation and control flow logic.

## Overview

The Word Guess game is designed to apply basic string handling and conditional logic into an interactive console application.

The program selects a word internally and allows the user to guess until the word is found or the attempt limit is reached.

## Concepts Implemented

- Arrays
- Strings
- String comparison
- Loop control
- Conditional logic
- Basic game state handling

## Gameplay Flow

- The program selects a hidden word
- The user inputs guesses
- The program checks whether the guess matches the word
- The game ends when the word is guessed correctly or attempts run out

## File Structure

```
word-guess/
├── output/
│  ├── word-guess.exe
├── word_guess.c
└── README.md
```

## How to Compile

Compile the program using the following command:

```
gcc word_guess.c -o word_guess
```

Run the program:

```
./word_guess
```

## Example Output

```
[Soal ke-1] Kata: AARSP
Tebakan Anda: pasar
BENAR! (+10 Poin)
Skor Total: 10

Lanjut main? (y/n): y

[Soal ke-2] Kata: TEEPNOL
Tebakan Anda: telepon
BENAR! (+10 Poin)
Skor Total: 20

Lanjut main? (y/n): n

======================================
Permainan Selesai. Skor Akhir: 20
======================================

Game Over.
```

## Learning Outcomes

After completing this program, you should understand:

- How to manipulate strings in C
- How to compare user input with stored data
- How to control program flow using loops and conditions
- How to build a simple interactive game in the terminal

## Notes

- This game is intentionally kept simple
- The focus is on string logic and clarity of code
- No external libraries are used beyond the C standard library

## License

MIT License
