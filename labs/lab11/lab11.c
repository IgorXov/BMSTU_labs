#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 1024

typedef struct Stack {
    char *word;
    struct Stack *next;
} Stack;


int input_word(char *word) {
    int c;
    int len = 0;
    while ((c = getchar()) != EOF && isspace(c));
    if (c == EOF) {
        return 0;
    }
    while (c != EOF && !isspace(c)) {
        if (isalpha((unsigned char) c))
            word[len++] = c;
        c = getchar();
    }
    word[len] = '\0';
    return 1;
}

void push(Stack **top, char *word) {
    Stack *newStack = malloc(sizeof(Stack));

    if (newStack == NULL) {
        return;
    }

    newStack->word = malloc(strlen(word) + 1);

    if (newStack->word == NULL) {
        free(newStack);
        return;
    }
    strcpy(newStack->word, word);
    newStack->next = *top;
    *top = newStack;
}

void outputStack(Stack *top) {
    Stack *temp;
    while (top != NULL) {
        printf("%s\n", top->word);

        temp = top;
        top = top->next;

        free(temp->word);
        free(temp);
    }
}

int main() {
    Stack *top = NULL;
    char word[N];
    while (input_word(word)) {
        if (word[0] != '\0')
            push(&top, word);
    }
    outputStack(top);
    return 0;
}
