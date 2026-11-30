#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* inputString() {
    int size = 16;
    int length = 0;
    int ch;
    char* str = malloc(size);

    if (str == NULL)
        return NULL;

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (length + 1 >= size) {
            size *= 2;
            str = realloc(str, size);

            if (str == NULL)
                return NULL;
        }

        str[length++] = ch;
    }

    if (ch == EOF && length == 0) {
        free(str);
        return NULL;
    }

    str[length] = '\0';

    return str;
}

void removeSpaces(char* str) {
    int j = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '\t')
            str[j++] = str[i];
    }

    str[j] = '\0';
}

void outputStrings(char** strings, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s\n", strings[i]);
        free(strings[i]);
    }

    free(strings);
}

int main() {
    int count = 0;
    int capacity = 2;
    char** strings = malloc(capacity * sizeof(char*));
    char* str;

    while ((str = inputString()) != NULL) {
        removeSpaces(str);

        if (count == capacity) {
            capacity *= 2;
            char** temp = realloc(strings, capacity * sizeof(char*));
            if (temp == NULL) {
                free(str);
                break;
            }

            strings = temp;
        }

        strings[count++] = str;
    }
    outputStrings(strings, count);
    return 0;
}