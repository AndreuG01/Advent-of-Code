#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PEOPLE 12

static char *read_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("The file could not be found\n");
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    char *text = malloc(size + 1);
    size = fread(text, 1, size, file);
    text[size] = 0;
    fclose(file);
    return text;
}

// happiness[a][b] = how much a's happiness changes when sitting next to b
static int happiness[MAX_PEOPLE][MAX_PEOPLE];
static char people[MAX_PEOPLE][16];
static int num_people = 0;

static int person_index(const char *name) {
    for (int i = 0; i < num_people; i++) {
        if (strcmp(people[i], name) == 0) return i;
    }
    strcpy(people[num_people], name);
    return num_people++;
}

static int total_happiness(const int *arrangement, int size) {
    int total = 0;
    for (int i = 0; i < size; i++) {
        int a = arrangement[i];
        int b = arrangement[(i + 1) % size]; // the table is round
        total += happiness[a][b] + happiness[b][a];
    }
    return total;
}

static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static void try_orders(int *arrangement, int size, int start, int *best) {
    if (start == size) {
        int total = total_happiness(arrangement, size);
        if (total > *best) *best = total;
        return;
    }
    for (int i = start; i < size; i++) {
        swap(&arrangement[start], &arrangement[i]);
        try_orders(arrangement, size, start + 1, best);
        swap(&arrangement[start], &arrangement[i]);
    }
}

static int best_arrangement(int size) {
    // The table is round, so rotations are the same seating: fix the first
    // person and only try every order of the rest
    int arrangement[MAX_PEOPLE];
    for (int i = 0; i < size; i++) arrangement[i] = i;
    int best = INT_MIN;
    try_orders(arrangement, size, 1, &best);
    return best;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        // e.g. "Alice would gain 54 happiness units by sitting next to Bob."
        char person[16], action[8], neighbour[16];
        int amount;
        sscanf(line, "%15s would %7s %d happiness units by sitting next to %15[^.]", person, action, &amount, neighbour);
        int i = person_index(person), j = person_index(neighbour);
        happiness[i][j] = strcmp(action, "gain") == 0 ? amount : -amount;
    }

    int part_1_res = best_arrangement(num_people);

    // Part 2: add yourself, with 0 happiness towards and from everyone
    int part_2_res = best_arrangement(num_people + 1);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
