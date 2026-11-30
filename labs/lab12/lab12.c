#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct List {
    char *word;
    int count;
    struct List *next;
} List;

List *push_back(List *head, char *word) {
    List *new_list = malloc(sizeof(List));
    if (!new_list) {
        return head;
    }
    new_list->word = malloc(strlen(word) + 1);
    if (!new_list->word) {
        free(new_list);
        return head;
    }
    strcpy(new_list->word, word);
    new_list->count = 1;
    new_list->next = NULL;

    if (head == NULL) {
        return new_list;
    }

    List *current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_list;
    return head;
}

List *checkWord(List *start, char *word) {
    List *element;
    for (element = start; element != NULL; element = element->next) {
        if (strcmp(element->word, word) == 0) {
            element->count++;
            return start;
        }
    }
    return push_back(start, word);
}

void writeFile(const char *f, List *start) {
    FILE *file = fopen(f, "a+");
    if (file == NULL) {
        printf("Error");
        return;
    }
    for (List *element = start; element != NULL; element = element->next) {
        fprintf(file, "Слово - %s встречается %d раз. \n", element->word, element->count);
        free(element);
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Мало аргументов\n");
        return 1;
    }
    FILE *file = fopen(argv[0], "r");
    char word[100];
    List *list = NULL;
    if (file == NULL) {
        printf("Error");
        return 1;
    }
    while (fscanf(file, "%99s", word) == 1) {
        list = checkWord(list, word);
    }
    fclose(file);

    writeFile(argv[1], list);
}
