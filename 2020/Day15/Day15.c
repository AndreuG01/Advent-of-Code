#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUMBERS 32

// The whole file, without the whitespace at the end
static char *read_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("The file could not be found\n");
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    char *content = malloc(size + 1);
    size = fread(content, 1, size, file);
    fclose(file);
    while (size > 0 && isspace((unsigned char) content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

static int numbers[MAX_NUMBERS];
static int count = 0;

static int number_spoken(int turns) {
    // last_turn[n] = the last turn n was spoken, without the most recent number.
    // A number can't be higher than the turns, so an array is enough
    int size = turns;
    for (int i = 0; i < count; i++) {
        if (numbers[i] + 1 > size) size = numbers[i] + 1;
    }
    int *last_turn = calloc(size, sizeof(int));
    for (int i = 0; i < count - 1; i++) {
        last_turn[numbers[i]] = i + 1;
    }
    int last = numbers[count - 1];
    for (int turn = count; turn < turns; turn++) {
        int spoken = last_turn[last] ? turn - last_turn[last] : 0;
        last_turn[last] = turn;
        last = spoken;
    }
    free(last_turn);
    return last;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    for (char *text = strtok(file_content, ","); text != NULL; text = strtok(NULL, ",")) {
        numbers[count++] = atoi(text);
    }

    int part_1_res = number_spoken(2020);
    int part_2_res = number_spoken(30000000);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
