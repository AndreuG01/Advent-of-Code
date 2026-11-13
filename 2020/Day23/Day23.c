#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static int *play(const int *cups, int size, int moves) {
    // next_cup[c] = the cup clockwise of c, so moving cups is only changing three links
    int *next_cup = calloc(size + 1, sizeof(int));
    for (int i = 0; i < size; i++) {
        next_cup[cups[i]] = cups[(i + 1) % size];
    }

    int current = cups[0];
    for (int i = 0; i < moves; i++) {
        int first = next_cup[current];
        int second = next_cup[first];
        int third = next_cup[second];

        int destination = current - 1 ? current - 1 : size;
        while (destination == first || destination == second || destination == third) {
            destination = destination - 1 ? destination - 1 : size;
        }

        next_cup[current] = next_cup[third];
        next_cup[third] = next_cup[destination];
        next_cup[destination] = first;
        current = next_cup[current];
    }
    return next_cup;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int num_labels = strlen(file_content);
    int *cups = malloc(1000000 * sizeof(int));
    int highest = 0;
    for (int i = 0; i < num_labels; i++) {
        cups[i] = file_content[i] - '0';
        if (cups[i] > highest) highest = cups[i];
    }

    int *next_cup = play(cups, num_labels, 100);
    char part_1_res[32];
    int length = 0;
    for (int cup = next_cup[1]; cup != 1; cup = next_cup[cup]) {
        part_1_res[length++] = '0' + cup;
    }
    part_1_res[length] = '\0';
    free(next_cup);

    // Part 2: the same game with many more cups
    int size = num_labels;
    for (int cup = highest + 1; cup <= 1000000; cup++) {
        cups[size++] = cup;
    }
    next_cup = play(cups, size, 10000000);
    long long part_2_res = (long long) next_cup[1] * next_cup[next_cup[1]];

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
