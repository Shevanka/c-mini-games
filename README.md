# C Mini Games

A collection of simple terminal-based games developed using the C programming language.

This repository focuses on applying fundamental programming concepts into small, interactive console applications with clean logic and structured code.

## Overview

The projects in this repository are designed to strengthen problem-solving skills by translating programming logic into playable text-based games.

Rather than focusing on graphics, each game emphasizes:

- Clear control flow
- Modular function design
- Proper use of arrays and strings
- Correct input handling
- Readable and maintainable code

This repository complements the `c-fundamentals` project by demonstrating how basic concepts can be applied in practical scenarios.

## Folder Structure

```
c-mini-games/
├── math-quiz/
│  ├── output/
│  │  ├── highscore.txt
│  │  ├── math-quiz.exe
│  ├── math_quiz.c
│  └── README.md
│
├── word-guess/
│  ├── output/
│  │  ├── word-guess.exe
│  ├── word_guess.c
│  └── README.md
│
└── README.md
```

## Games Included

### Math Quiz

A simple arithmetic quiz game that presents math questions to the user and evaluates their answers.

Concepts demonstrated:

- Control flow (if-else, switch)
- Loops
- Functions
- Random number generation
- Basic scoring logic

Typical gameplay:

- User is given a series of math questions
- Each correct answer increases the score
- Final score is displayed at the end

### Word Guess

A terminal-based word guessing game where players attempt to guess a hidden word within a limited number of attempts.

Concepts demonstrated:

- Arrays
- Strings
- String comparison
- Loop control
- Conditional logic

Typical gameplay:

- A word is selected internally
- User attempts to guess the word
- The game ends when the word is guessed or attempts run out

## How to Compile

General compilation format:

```
gcc filename.c -o output
./output
```

Example:

```
gcc math-quiz/math_quiz.c -o math_quiz
./math_quiz
```

## Coding Style

- Written in standard C
- Uses clear naming conventions
- Avoids unnecessary complexity
- Focuses on readability and correctness

## Repository Purpose

This repository serves as:

- Practice for applying C fundamentals
- A showcase of logic-based mini projects
- A stepping stone toward larger system-level programs

## License

MIT License
