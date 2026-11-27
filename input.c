#include "input.h"
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void read_line(const char *prompt, char *buf, int capacity)
{
    for (;;) {
        fputs(prompt, stdout);
        fflush(stdout);
        if (!fgets(buf, capacity, stdin)) {
            puts("\nInput closed.");
            exit(ferror(stdin) ? EXIT_FAILURE : EXIT_SUCCESS);
        }
        char *newline = strchr(buf, '\n');
        if (newline) {
            *newline = '\0';
            return;
        }
        int ch = getchar();
        if (ch == '\n' || ch == EOF) return;
        while (ch != '\n' && ch != EOF) ch = getchar();
        puts("Input too long. Try again.");
    }
}

void required_text(const char *prompt, char *text, int size)
{
    while (1) {
        read_line(prompt, text, size);
        if (strchr(text, '\r') != NULL) {
            puts("Input error: enter a single line.");
            continue;
        }
        for (int i = 0; text[i] != '\0'; i++) {
            if (text[i] != ' ' && text[i] != '\t' && text[i] != '\r') return;
        }
        puts("Input error: please enter some text.");
    }
}

static int valid_end(const char *start, const char *end)
{
    if (start == end) return 0;
    while (isspace((unsigned char)*end)) ++end;
    return *end == '\0' && errno == 0;
}

int menu_choice(const char *prompt, int low, int high)
{
    char line[128], *end;
    for (;;) {
        read_line(prompt, line, sizeof line);
        errno = 0;    //Clear the previous error
        long value = strtol(line, &end, 10);
        if (valid_end(line, end) && value >= low && value <= high)
            return (int)value;
        printf("Enter an integer from %d to %d.\n", low, high);
    }
}

double read_number(const char *prompt)
{
    char line[128], *end;
    for (;;) {
        read_line(prompt, line, sizeof line);
        errno = 0;    // Clear the previous error
        double value = strtod(line, &end);
        if (valid_end(line, end) && isfinite(value)) return value;
        puts("Enter a finite number, for example 0.025.");
    }
}
