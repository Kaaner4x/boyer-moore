#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

// Function to generate the bad character heuristic jump table
void badCharHeuristic(const char *pattern, int patternLen, int badChar[MAX_CHAR]) {
    // By default, set the jump distance for all characters to the pattern length
    for (int i = 0; i < MAX_CHAR; i++) {
        badChar[i] = patternLen;
    }

    // Set shift values based on positions of characters in the pattern (excluding the last one)
    for (int i = 0; i < patternLen - 1; i++) {
        badChar[(unsigned char)pattern[i]] = patternLen - 1 - i;
    }
}

// Finds the line number (1-based) of the character at the specified index
int getLineNumber(const char *text, int index) {
    int line = 1;
    for (int i = 0; i < index; i++) {
        if (text[i] == '\n') {
            line++;
        }
    }
    return line;
}

// Boyer-Moore-Horspool Search Function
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
    
    // Prepare the table
    badCharHeuristic(pattern, patternLen, badChar);

    int shift = 0; // Shift of the pattern with respect to text
    int foundCount = 0;

    while (shift <= (textLen - patternLen)) {
        int j = patternLen - 1;

        // Start comparing from right to left
        while (j >= 0 && pattern[j] == text[shift + j]) {
            j--;
        }

        // If j < 0, it means the pattern has been found in the text
        if (j < 0) {
            int line = getLineNumber(text, shift);
            printf("Pattern found at index %d (Line %d).\n", shift, line);
            foundCount++;
            // Shift the pattern to the next possible occurrence based on the bad character table
            shift += badChar[(unsigned char)text[shift + patternLen - 1]];
        } else {
            // Shift the pattern based on the bad character table of the mismatching text character
            shift += badChar[(unsigned char)text[shift + patternLen - 1]];
        }
    }

    if (foundCount == 0) {
        printf("Pattern not found.\n");
    } else {
        printf("\nTotal %d match(es) found.\n", foundCount);
    }
}

// File reading function
char *readFile(const char *filename, int *fileLen) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    // Determine the size of the file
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
        // Retrieve both parameters from command line arguments
        strncpy(filename, argv[1], sizeof(filename) - 1);
        filename[sizeof(filename) - 1] = '\0';
        strncpy(pattern, argv[2], sizeof(pattern) - 1);
        pattern[sizeof(pattern) - 1] = '\0';
    } else if (argc == 2) {
        // Retrieve filename from argument, prompt only for pattern
        strncpy(filename, argv[1], sizeof(filename) - 1);
        filename[sizeof(filename) - 1] = '\0';

        // Strip surrounding quotes if present in filename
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
        // Prompt user interactively for both parameters
        printf("=== Boyer-Moore File Search Program ===\n");
        printf("Enter file path: ");
        if (fgets(filename, sizeof(filename), stdin) == NULL) {
            return 1;
        }
        // Remove trailing newline character
        filename[strcspn(filename, "\r\n")] = '\0';

        // Strip surrounding quotes if present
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