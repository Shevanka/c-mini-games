#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#include <conio.h>
#include <windows.h>

/* =================================================
   CONFIGURATION
   ================================================= */
#define SESSION_QUESTIONS 30
#define TIME_LIMIT 7
#define HIGH_FILE "highscore.txt"

/* ANSI COLORS */
#define RESET   "\x1b[0m"
#define CYAN    "\x1b[36m"
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define MAGENTA "\x1b[35m"

/* =================================================
   DATA STRUCTURES
   ================================================= */
typedef struct {
    char name[64];
    int score;
    int level;
} Highscore;

/* =================================================
   GLOBAL GAME STATE
   ================================================= */
int A, B, C, RESULT;
char op1, op2;
int missing;

int level, questionCount;
int correctCount, wrongCount, timeoutCount;
int combo, longestCombo;
int totalScore;
int correctSinceLevelUp;

int CURRENT_MODE = 1;
Highscore highscoreData = {"---", 0, 0};

/* =================================================
   UTILITIES
   ================================================= */
void enableANSI() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;

    if (GetConsoleMode(h, &mode)) {
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
}

void trim_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

/* =================================================
   SOUND EFFECTS
   ================================================= */
void sfxSuccess() {
    Beep(1300, 80);
    Beep(1700, 50);
}

void sfxWrong() {
    Beep(400, 150);
    Beep(300, 120);
}

void sfxTimeout() {
    Beep(700, 120);
    Beep(450, 200);
}

void sfxLevelUp() {
    Beep(900, 80);
    Beep(1200, 80);
    Beep(1500, 120);
}

void sfxHighscore() {
    Beep(1200, 120);
    Beep(1500, 120);
    Beep(1800, 150);
    Beep(2000, 200);
}

/* =================================================
   HIGHSCORE HANDLING
   ================================================= */
void loadHighscore() {
    FILE *f = fopen(HIGH_FILE, "r");
    if (!f) return;

    char buf[256];
    if (fgets(buf, sizeof(buf), f)) {
        int score, lvl;

        if (sscanf(buf, "%*[^0-9]%d %d", &score, &lvl) == 2) {
            highscoreData.score = score;
            highscoreData.level = lvl;

            char *p = buf;
            while (*p && !isdigit(*p)) p++;
            *p = '\0';

            trim_newline(buf);
            strcpy(highscoreData.name, buf);
        }
    }
    fclose(f);
}

void saveHighscore(const char *name, int score, int lvl) {
    FILE *f = fopen(HIGH_FILE, "w");
    if (!f) return;

    fprintf(f, "Nama : %s | Skor : %d | Level : %d\n", name, score, lvl);
    fclose(f);
}

/* =================================================
   TIMED INPUT (BACKSPACE SUPPORTED)
   ================================================= */
int timedInput(int *out, int sec) {
    time_t start = time(NULL);
    char buf[64] = {0};
    int idx = 0;

    while (1) {
        if (difftime(time(NULL), start) >= sec)
            return 0;

        if (_kbhit()) {
            int c = _getch();

            if (c == '\r' || c == '\n') {
                buf[idx] = '\0';
                *out = atoi(buf);
                return 1;
            }

            if (c == 8 && idx > 0) {
                idx--;
                buf[idx] = '\0';
                printf("\b \b");
                continue;
            }

            if (isdigit(c) || (c == '-' && idx == 0)) {
                if (idx < 62) {
                    buf[idx++] = c;
                    putchar(c);
                }
            }
        }
        Sleep(20);
    }
}

/* =================================================
   EXPRESSION EVALUATION
   ================================================= */
int evalFull(int A, char op1, int B, char op2, int C) {
    int left, right, mid;

    if ((op1 == '*' || op1 == '/') && (op2 == '+' || op2 == '-')) {
        if (op1 == '/' && B == 0) return 999999999;

        left = (op1 == '+') ? A + B :
               (op1 == '-') ? A - B :
               (op1 == '*') ? A * B : A / B;

        return (op2 == '+') ? left + C : left - C;
    }

    if (op2 == '*' || op2 == '/') {
        if (op2 == '/' && C == 0) return 999999999;

        right = (op2 == '+') ? B + C :
                (op2 == '-') ? B - C :
                (op2 == '*') ? B * C : B / C;

        return (op1 == '+') ? A + right : A - right;
    }

    mid = (op1 == '+') ? A + B :
          (op1 == '-') ? A - B :
          (op1 == '*') ? A * B : A / B;

    if (op2 == '/' && C == 0) return 999999999;

    return (op2 == '+') ? mid + C :
           (op2 == '-') ? mid - C :
           (op2 == '*') ? mid * C : mid / C;
}

/* =================================================
   QUESTION GENERATION
   ================================================= */
void generateNormal() {
    while (1) {
        int maxVal = 20;

        B = rand() % maxVal + 1;
        A = B * (rand() % 6 + 1);
        C = rand() % maxVal + 1;

        char ops[] = {'+','-','*','/'};
        op1 = ops[rand() % 4];
        op2 = ops[rand() % 4];

        if (op1 == '/' && (A % B != 0)) continue;
        if (op2 == '/' && (evalFull(A, op1, B, '*', 1) % C != 0)) continue;

        RESULT = evalFull(A, op1, B, op2, C);
        if (RESULT == 0 || RESULT > 100 || RESULT < -100) continue;

        missing = rand() % 4;
        return;
    }
}

void generateAddSub() {
    int range = 5 + level * 2;

    A = rand() % range + 1;
    B = rand() % range + 1;
    C = rand() % range + 1;

    op1 = (rand() % 2) ? '+' : '-';
    op2 = (rand() % 2) ? '+' : '-';

    RESULT = evalFull(A, op1, B, op2, C);
    missing = rand() % 4;
}

/* =================================================
   DISPLAY & VALIDATION
   ================================================= */
void printQuestion() {
    switch (missing) {
        case 0: printf(" ___ %c %d %c %d = %d\n", op1, B, op2, C, RESULT); break;
        case 1: printf(" %d %c ___ %c %d = %d\n", A, op1, op2, C, RESULT); break;
        case 2: printf(" %d %c %d %c ___ = %d\n", A, op1, B, op2, RESULT); break;
        case 3: printf(" %d %c %d %c %d = ___\n", A, op1, B, op2, C); break;
    }
}

int checkAnswer(int input) {
    int a = A, b = B, c = C;

    if (missing == 0) a = input;
    if (missing == 1) b = input;
    if (missing == 2) c = input;

    return evalFull(a, op1, b, op2, c) == RESULT;
}

int getCorrectAnswer() {
    for (int x = -30; x <= 200; x++) {
        int a = A, b = B, c = C;
        if (missing == 0) a = x;
        if (missing == 1) b = x;
        if (missing == 2) c = x;

        if (evalFull(a, op1, b, op2, c) == RESULT)
            return x;
    }
    return RESULT;
}

/* =================================================
   SCORING
   ================================================= */
int basePoints() {
    return 10 + level * 2 + combo;
}

/* =================================================
   GAME ENGINE
   ================================================= */
void playGame(int mode) {
    CURRENT_MODE = mode;
    level = 1;

    questionCount = 0;
    correctCount = wrongCount = timeoutCount = 0;
    combo = longestCombo = 0;
    totalScore = 0;
    correctSinceLevelUp = 0;

    while (questionCount < SESSION_QUESTIONS) {
        (mode == 1) ? generateNormal() : generateAddSub();

        system("cls");
        printf(CYAN "Soal %d/%d (Level %d)\n\n" RESET,
               questionCount + 1, SESSION_QUESTIONS, level);

        printQuestion();
        printf("Waktu: %d detik\nJawab: ", TIME_LIMIT);

        int val;
        int ok = timedInput(&val, TIME_LIMIT);

        if (!ok) {
            timeoutCount++;
            combo = 0;
            totalScore -= 5;
            printf(RED "\nWaktu habis!\nJawaban benar: %d\n" RESET,
                   getCorrectAnswer());
            sfxTimeout();
        } else if (checkAnswer(val)) {
            correctCount++;
            correctSinceLevelUp++;
            combo++;
            if (combo > longestCombo) longestCombo = combo;

            int pts = basePoints();
            totalScore += pts;

            printf(GREEN "\nBenar! +%d\n" RESET, pts);
            sfxSuccess();
        } else {
            wrongCount++;
            combo = 0;
            totalScore -= 3;

            printf(RED "\nSalah.\nJawaban benar: %d\n" RESET,
                   getCorrectAnswer());
            sfxWrong();
        }

        if (correctSinceLevelUp >= 8) {
            level++;
            correctSinceLevelUp = 0;
            printf(MAGENTA "Naik level ke %d!\n" RESET, level);
            sfxLevelUp();
        }

        questionCount++;
        printf("\nTekan tombol apapun...");
        while (!_kbhit()) Sleep(20);
        _getch();
    }
}

/* =================================================
   MENU
   ================================================= */
void menu() {
    while (1) {
        system("cls");
        printf(CYAN "=== GAME MATEMATIKA ===\n" RESET);
        printf("Highscore: %s (%d) Level %d\n\n",
               highscoreData.name,
               highscoreData.score,
               highscoreData.level);

        printf("1. Mode Normal\n");
        printf("2. Mode Penjumlahan & Pengurangan\n");
        printf("3. Keluar\n\n");
        printf("Pilih: ");

        int choice;
        scanf("%d", &choice);
        while (getchar() != '\n');

        if (choice == 1) playGame(1);
        else if (choice == 2) playGame(2);
        else break;
    }
}

/* =================================================
   MAIN
   ================================================= */
int main() {
    srand(time(NULL));
    enableANSI();
    loadHighscore();
    menu();
    return 0;
}
