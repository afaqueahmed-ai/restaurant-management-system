/*
 * utils.c - Helper functions: safe input, string processing, screen helpers.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

#ifdef __EMSCRIPTEN__
/* Only used when the program is compiled for the web (see HOSTING.md). */
#include <emscripten.h>
EM_ASYNC_JS(void, js_read_line, (const char *prompt, char *buf, int size), {
    const line = await window.webReadLine(UTF8ToString(prompt));
    stringToUTF8(line, buf, size);
});
EM_JS(void, js_save_data, (void), {
    if (window.webSaveData) { window.webSaveData(); }
});
#endif

void readLine(const char *prompt, char *buf, int size)
{
    int len;

#ifdef __EMSCRIPTEN__
    fflush(stdout);
    js_read_line(prompt, buf, size);
#else
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, size, stdin) == NULL) {
        /* Input finished (for example Ctrl+D): leave the program cleanly. */
        printf("\nInput ended. Exiting program.\n");
        exit(0);
    }
    len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] != '\n') {
        /* The line was longer than the buffer: throw away the extra part. */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }
#endif

    /* Remove the newline / carriage return at the end. */
    len = (int)strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[len - 1] = '\0';
        len--;
    }
}

int readInt(const char *prompt, int min, int max)
{
    char line[64];
    char *end;
    long value;

    while (1) {
        readLine(prompt, line, sizeof(line));
        if (line[0] == '\0') {
            printf("  Input cannot be empty. Please try again.\n");
            continue;
        }
        value = strtol(line, &end, 10);
        while (*end == ' ') {
            end++;
        }
        if (*end != '\0') {
            printf("  Invalid input. Please enter a whole number.\n");
        } else if (value < min || value > max) {
            printf("  Please enter a number between %d and %d.\n", min, max);
        } else {
            return (int)value;
        }
    }
}

float readFloat(const char *prompt, float min, float max)
{
    char line[64];
    char *end;
    double value;

    while (1) {
        readLine(prompt, line, sizeof(line));
        if (line[0] == '\0') {
            printf("  Input cannot be empty. Please try again.\n");
            continue;
        }
        value = strtod(line, &end);
        while (*end == ' ') {
            end++;
        }
        if (*end != '\0') {
            printf("  Invalid input. Please enter a number.\n");
        } else if (value < min || value > max) {
            printf("  Please enter a value between %.2f and %.2f.\n", min, max);
        } else {
            return (float)value;
        }
    }
}

void toLowerStr(const char *src, char *dst)
{
    int i;
    for (i = 0; src[i] != '\0'; i++) {
        dst[i] = (char)tolower((unsigned char)src[i]);
    }
    dst[i] = '\0';
}

int containsIgnoreCase(const char *text, const char *pattern)
{
    char t[256];
    char p[256];

    strncpy(t, text, sizeof(t) - 1);
    t[sizeof(t) - 1] = '\0';
    strncpy(p, pattern, sizeof(p) - 1);
    p[sizeof(p) - 1] = '\0';
    toLowerStr(t, t);
    toLowerStr(p, p);
    return strstr(t, p) != NULL;
}

int equalsIgnoreCase(const char *a, const char *b)
{
    char x[256];
    char y[256];

    strncpy(x, a, sizeof(x) - 1);
    x[sizeof(x) - 1] = '\0';
    strncpy(y, b, sizeof(y) - 1);
    y[sizeof(y) - 1] = '\0';
    toLowerStr(x, x);
    toLowerStr(y, y);
    return strcmp(x, y) == 0;
}

void printLine(char ch, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        putchar(ch);
    }
    putchar('\n');
}

void pauseScreen(void)
{
    char dummy[8];
    readLine("\nPress Enter to continue...", dummy, sizeof(dummy));
}

void saveToBrowserStorage(void)
{
#ifdef __EMSCRIPTEN__
    js_save_data();
#endif
}
