/*
 * utils.h - Small helper functions used by the whole project
 * (safe input, string helpers, screen helpers).
 */
#ifndef UTILS_H
#define UTILS_H

/* Reads one line safely (no buffer overflow). The prompt is shown first. */
void readLine(const char *prompt, char *buf, int size);

/* Reads an integer between min and max. Repeats until the input is valid. */
int readInt(const char *prompt, int min, int max);

/* Reads a decimal number between min and max. Repeats until valid. */
float readFloat(const char *prompt, float min, float max);

/* Copies src into dst in lower case. */
void toLowerStr(const char *src, char *dst);

/* Returns 1 if pattern is found inside text (ignoring upper/lower case). */
int containsIgnoreCase(const char *text, const char *pattern);

/* Returns 1 if both strings are equal (ignoring upper/lower case). */
int equalsIgnoreCase(const char *a, const char *b);

/* Prints a line made of the character ch, n times. */
void printLine(char ch, int n);

/* Waits for the user to press Enter. */
void pauseScreen(void);

/* Web version only: saves data files to the browser storage. */
void saveToBrowserStorage(void);

#endif
