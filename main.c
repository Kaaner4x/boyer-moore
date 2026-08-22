#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

void badCharHeuristic(const char *pattern, int patternLen, int badChar[MAX_CHAR]) {
    for (int i = 0; i < MAX_CHAR; i++) {
        badChar[i] = patternLen;
    }
    for (int i = 0; i < patternLen - 1; i++) {
        badChar[(unsigned char)pattern[i]] = patternLen - 1 - i;
    }
}

int getLineNumber(const char *text, int index) {
    int line = 1;
    for (int i = 0; i < index; i++) {
        if (text[i] == '\n') {
            line++;
        }
    }
    return line;
}

void boyerMooreSearch(const char *text, int textLen, const char *pattern, int patternLen) {
    if (patternLen == 0) {
        printf("Error: Pattern cannot be empty.\n");
        return;
    }
    if (patternLen > textLen) {
        printf("Pattern size is larger than the search text.\n");
        return;
    }

    int badChar[MAX_CHAR];
    badCharHeuristic(pattern, patternLen, badChar);

    int shift = 0;
    int foundCount = 0;

    while (shift <= (textLen - patternLen)) {
        int j = patternLen - 1;

        while (j >= 0 && pattern[j] == text[shift + j]) {
            j--;
        }

        if (j < 0) {
            int line = getLineNumber(text, shift);
            printf("Pattern found at index %d (Line %d).\n", shift, line);
            foundCount++;
            shift += badChar[(unsigned char)text[shift + patternLen - 1]];
        } else {
            shift += badChar[(unsigned char)text[shift + patternLen - 1]];
        }
    }

    if (foundCount == 0) {
        printf("Pattern not found.\n");
    } else {
        printf("\nTotal %d match(es) found.\n", foundCount);
    }
}

char *readFile(const char *filename, int *fileLen) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (size < 0) {
        fclose(file);
        return NULL;
    }

    char *buffer = (char *)malloc(size + 1);
    if (!buffer) {
        fclose(file);
        fprintf(stderr, "Memory allocation failed.\n");
        return NULL;
    }

    size_t readBytes = fread(buffer, 1, size, file);
    buffer[readBytes] = '\0';
    *fileLen = (int)readBytes;

    fclose(file);
    return buffer;
}

int main(int argc, char *argv[]) {
    char filename[512];
    char pattern[256];
    char *text = NULL;
    int textLen = 0;

    if (argc >= 3) {
        strncpy(filename, argv[1], sizeof(filename) - 1);
        filename[sizeof(filename) - 1] = '\0';
        strncpy(pattern, argv[2], sizeof(pattern) - 1);
        pattern[sizeof(pattern) - 1] = '\0';
    } else if (argc == 2) {
        strncpy(filename, argv[1], sizeof(filename) - 1);
        filename[sizeof(filename) - 1] = '\0';

        if (filename[0] == '"' || filename[0] == '\'') {
            int len = strlen(filename);
            if (len >= 2 && (filename[len - 1] == '"' || filename[len - 1] == '\'')) {
                memmove(filename, filename + 1, len - 2);
                filename[len - 2] = '\0';
            }
        }

        printf("Enter pattern to search: ");
        if (fgets(pattern, sizeof(pattern), stdin) == NULL) {
            return 1;
        }
        pattern[strcspn(pattern, "\r\n")] = '\0';
    } else {
        printf("=== Boyer-Moore File Search Program ===\n");
        printf("Enter file path: ");
        if (fgets(filename, sizeof(filename), stdin) == NULL) {
            return 1;
        }
        filename[strcspn(filename, "\r\n")] = '\0';

        if (filename[0] == '"' || filename[0] == '\'') {
            int len = strlen(filename);
            if (len >= 2 && (filename[len - 1] == '"' || filename[len - 1] == '\'')) {
                memmove(filename, filename + 1, len - 2);
                filename[len - 2] = '\0';
            }
        }

        printf("Enter pattern to search: ");
        if (fgets(pattern, sizeof(pattern), stdin) == NULL) {
            return 1;
        }
        pattern[strcspn(pattern, "\r\n")] = '\0';
    }

    printf("\nReading file: %s...\n\n", filename);
    text = readFile(filename, &textLen);
    if (!text) {
        return 1;
    }

    printf("Searching for pattern: '%s'\n", pattern);
    boyerMooreSearch(text, textLen, pattern, strlen(pattern));

    free(text);
    return 0;
}