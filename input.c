#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <time.h>
#include "input.h"

void trimSpaces(char *s) {
    int start = 0, len = (int)strlen(s);
    while (s[start] != '\0' && isspace((unsigned char)s[start])) start++;
    int end = len - 1;
    while (end >= start && isspace((unsigned char)s[end])) end--;
    int n = end - start + 1;
    if (n < 0) n = 0;
    memmove(s, s + start, (size_t)n);
    s[n] = '\0';
}

int readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput closed. Exiting program.\n");
        exit(0);
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        return 1;
    }
    if (feof(stdin)) return 1;      /* last line without newline */

    /* line longer than the buffer: throw away the rest of it */
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
    return 0;
}

int readInt(const char *prompt, int min, int max) {
    char buf[64];
    while (1) {
        printf("%s", prompt);
        if (!readLine(buf, sizeof buf)) {
            printf("Error: input is too long.\n");
            continue;
        }
        trimSpaces(buf);
        if (buf[0] == '\0') {
            printf("Error: input cannot be empty.\n");
            continue;
        }
        char *end;
        errno = 0;
        long v = strtol(buf, &end, 10);
        if (*end != '\0' || errno == ERANGE) {
            printf("Error: please enter a whole number.\n");
            continue;
        }
        if (v < min || v > max) {
            printf("Error: the number must be between %d and %d.\n", min, max);
            continue;
        }
        return (int)v;
    }
}

void readName(const char *prompt, char *out, int size) {
    char buf[128];
    while (1) {
        printf("%s", prompt);
        if (!readLine(buf, sizeof buf)) {
            printf("Error: input is too long.\n");
            continue;
        }
        trimSpaces(buf);
        int len = (int)strlen(buf);
        if (len == 0) {
            printf("Error: name cannot be empty.\n");
            continue;
        }
        if (len >= size) {
            printf("Error: name is too long (max %d letters).\n", size - 1);
            continue;
        }
        int ok = 1;
        for (int i = 0; i < len; i++) {
            if (!isalpha((unsigned char)buf[i])) { ok = 0; break; }
        }
        if (!ok) {
            printf("Error: name must contain letters only (no spaces, digits or symbols).\n");
            continue;
        }
        buf[0] = (char)toupper((unsigned char)buf[0]);
        for (int i = 1; i < len; i++) buf[i] = (char)tolower((unsigned char)buf[i]);
        strcpy(out, buf);
        return;
    }
}

char readGameCommand(int *column) {
    char buf[64];
    printf("Enter command: ");
    if (!readLine(buf, sizeof buf)) {
        printf("Error: input is too long.\n");
        return 0;
    }
    trimSpaces(buf);
    if (strlen(buf) != 1) {
        printf("Error: invalid command. Use 1-7, U, R, N, S or Q.\n");
        return 0;
    }
    char c = (char)toupper((unsigned char)buf[0]);
    if (c >= '1' && c <= '7') {
        *column = c - '1';
        return 'D';
    }
    if (c == 'U' || c == 'R' || c == 'N' || c == 'S' || c == 'Q') return c;
    printf("Error: invalid command. Use 1-7, U, R, N, S or Q.\n");
    return 0;
}

void pressEnterToContinue(void) {
    char buf[64];
    printf("\nPress Enter to continue...");
    readLine(buf, sizeof buf);
}

void getCurrentTimestamp(char *buf, int size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t == NULL || strftime(buf, (size_t)size, "%Y-%m-%d %H:%M:%S", t) == 0)
        snprintf(buf, (size_t)size, "unknown");
}

int askYesNo(const char *prompt) {
    char buf[64];
    while (1) {
        printf("%s", prompt);
        if (!readLine(buf, sizeof buf)) {
            printf("Error: input is too long.\n");
            continue;
        }
        trimSpaces(buf);
        if (strcmp(buf, "y") == 0 || strcmp(buf, "Y") == 0 ||
            strcmp(buf, "yes") == 0 || strcmp(buf, "YES") == 0) return 1;
        if (strcmp(buf, "n") == 0 || strcmp(buf, "N") == 0 ||
            strcmp(buf, "no") == 0 || strcmp(buf, "NO") == 0) return 0;
        printf("Error: please answer y or n.\n");
    }
}
