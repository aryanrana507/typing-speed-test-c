/*
 * Typing Speed Test - Console version (C)
 * ----------------------------------------
 * Shows a random passage, times how fast you type it,
 * then prints time taken, WPM and accuracy.
 *
 * WPM formula:  (correct characters / 5) / minutes
 * Accuracy:     (correct characters / typed characters) * 100
 * Best WPM is saved in best.txt so it survives between runs.
 *
 * Usage:  ./typing            (random passage)
 *         ./typing 2          (passage number 0-4, optional)
 *
 * Standard C only - no conio.h, compiles with plain gcc
 * on Windows, Linux and Mac.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LEN 600
#define NUM_PASSAGES 5

static const char *passages[NUM_PASSAGES] = {
    "The quick brown fox jumps over the lazy dog and runs into the forest to find food for the winter.",
    "Practice makes a man perfect and typing fast is a skill that grows better every single day with focus.",
    "A journey of a thousand miles begins with a single step and every great typist was once a beginner too.",
    "The sun rises in the east and sets in the west while the river flows quietly through the green valley.",
    "Learning to type fast saves time in exams and work and helps you finish your tasks before the deadline."
};

/* Remove trailing \n / \r left by fgets / getchar input. */
static void strip_newline(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r'))
        s[--n] = '\0';
}

static int read_best(void)
{
    FILE *f = fopen("best.txt", "r");
    int best = 0;
    if (f) {
        fscanf(f, "%d", &best);
        fclose(f);
    }
    return best;
}

static void save_best(int wpm)
{
    FILE *f = fopen("best.txt", "w");
    if (f) {
        fprintf(f, "%d\n", wpm);
        fclose(f);
    }
}

int main(int argc, char *argv[])
{
    int best = read_best();
    char typed[MAX_LEN];
    char again[16];

    srand((unsigned)time(NULL));

    printf("========== TYPING SPEED TEST ==========\n");
    printf("Best WPM so far: %d\n", best);

    do {
        int index;
        size_t plen, tlen, i;
        int correct = 0, wrong;
        double seconds, minutes, wpm, accuracy;
        time_t start, end;

        /* Pick a passage: number from command line, else random. */
        if (argc > 1) {
            index = atoi(argv[1]) % NUM_PASSAGES;
            if (index < 0)
                index = 0;
        } else {
            index = rand() % NUM_PASSAGES;
        }

        printf("\nType the passage below exactly as shown.\n\n");
        printf("%s\n\n", passages[index]);
        printf("Press ENTER to start the timer...");
        getchar(); /* wait for Enter */

        printf("Type now and press ENTER when done:\n");
        start = time(NULL); /* wall-clock time, not CPU time */
        if (!fgets(typed, sizeof typed, stdin))
            typed[0] = '\0';
        end = time(NULL);
        strip_newline(typed);

        seconds = difftime(end, start);
        if (seconds < 1.0)
            seconds = 1.0; /* avoid divide-by-zero */

        plen = strlen(passages[index]);
        tlen = strlen(typed);
        for (i = 0; i < tlen && i < plen; i++)
            if (typed[i] == passages[index][i])
                correct++;
        wrong = (int)tlen - correct;
        if (wrong < 0)
            wrong = 0;

        minutes = seconds / 60.0;
        wpm = (correct / 5.0) / minutes;
        accuracy = tlen > 0 ? (correct * 100.0) / (double)tlen : 0.0;

        printf("\n---------- RESULT ----------\n");
        printf("Time taken : %.0f seconds\n", seconds);
        printf("Correct    : %d characters\n", correct);
        printf("Wrong      : %d characters\n", wrong);
        printf("WPM        : %.1f\n", wpm);
        printf("Accuracy   : %.1f%%\n", accuracy);

        if ((int)wpm > best) {
            printf("New best WPM! (%d -> %d)\n", best, (int)wpm);
            best = (int)wpm;
            save_best(best);
        }

        printf("\nPlay again? (y/n): ");
        if (!fgets(again, sizeof again, stdin))
            break;
    } while (again[0] == 'y' || again[0] == 'Y');

    printf("Thanks for playing!\n");
    return 0;
}
