#include <stdio.h>
#include <stdlib.h>

typedef struct List {
    int value;
    struct List *next;
} List;

void append(List **head, int val) {
    List *newList = malloc(sizeof(List));
    if (newList == NULL) {
        printf("Error\n");
        return;
    }
    newList->value = val;
    newList->next = NULL;
    if (*head == NULL) {
        *head = newList;
        return;
    }

    List *cur = *head;
    while (cur->next) {
        cur = cur->next;
    }
    cur->next = newList;
}

List *find_min(List *top) {
    if (!top) return NULL;
    List *min_val = top;
    for (List *cur = top->next; cur; cur = cur->next)
        if (cur->value < min_val->value)
            min_val = cur;
    return min_val;
}

void add_num(FILE *file, List **chet_nums, List **nechet_nums) {
    int val;
    while (fscanf(file, "%d", &val) == 1) {
        if (val % 2) {
            append(nechet_nums, val);
        } else {
            append(chet_nums, val);
        }
    }
    fclose(file);
}

void replaceMinNums(List *min_ch, List *min_nech) {
    int tmp = min_ch->value;
    min_ch->value = min_nech->value;
    min_nech->value = tmp;
}

void writeFile(char *file_name, List *chet_nums) {
    FILE *file = fopen(file_name, "a");
    if (file == NULL) {
        perror("Error\n");
        exit(1);
    }
    while (chet_nums != NULL) {
        fprintf(file, "%d\n", chet_nums->value);
        chet_nums = chet_nums->next;
    }
    fclose(file);
}


int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Error\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error\n");
        exit(1);
    }

    List *chet_nums = NULL;
    List *nechet_nums = NULL;

    add_num(file, &chet_nums, &nechet_nums);

    List *min_ch = find_min(chet_nums);
    List *min_nech = find_min(nechet_nums);

    replaceMinNums(min_ch, min_nech);

    writeFile(argv[2], chet_nums);
}
