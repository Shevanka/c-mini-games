# Math Quiz

A simple terminal-based math quiz game written in C.

This program challenges users with basic arithmetic questions and evaluates their answers, focusing on logic accuracy rather than graphical presentation.

## Overview

The Math Quiz game is designed to apply fundamental programming concepts into an interactive console application.

The game generates math questions, accepts user input, checks correctness, and calculates a final score.

## Concepts Implemented

- Control flow (if-else)
- Looping
- Functions
- Random number generation
- User input validation
- Simple scoring system

## Gameplay Flow

- The program generates a set of math questions
- The user inputs answers for each question
- Each correct answer increases the score
- The final score is displayed at the end of the game

## File Structure

```
math-quiz/
├── output/
│  ├── highscore.txt
│  ├── math-quiz.exe
├── math_quiz.c
└── README.md
```

## How to Compile

Compile the program using the following command:

```
gcc math_quiz.c -o math_quiz
```

Run the program:

```
./math_quiz
```

## Example Output

```
Question 1: 8 + 5 = ?
Your answer: 13
Correct!

Question 2: 6 * 4 = ?
Your answer: 20
Wrong! The correct answer is 24.

Final Score: 1 / 2
```

## Learning Outcomes

After completing this program, you should understand:

- How to build interactive console programs
- How to use loops for repeated logic
- How to validate user input
- How to manage simple game state and scoring

## Notes

- This game is intentionally kept simple
- The focus is on logic clarity and code structure
- No external libraries are used beyond the C standard library

## License

MIT License
