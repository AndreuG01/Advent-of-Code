#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static void move(char elem, int *x, int *y) {
    if (elem == '^') (*y)++;
    else if (elem == '>') (*x)++;
    else if (elem == '<') (*x)--;
    else (*y)--;
}

// C has no sets: a position becomes one number, and sorting puts repeats side by side
static long pack(int x, int y) {
    return (long)(x + 100000) * 1000000 + (y + 100000);
}

static int compare(const void *a, const void *b) {
    long x = *(const long *)a, y = *(const long *)b;
    return (x > y) - (x < y);
}

static int count_unique(long *positions, int size) {
    qsort(positions, size, sizeof(long), compare);
    int unique = 1;
    for (int i = 1; i < size; i++) {
        if (positions[i] != positions[i - 1]) unique++;
    }
    return unique;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    file_content[strcspn(file_content, "\r\n")] = 0;
    int size = strlen(file_content);
    long *positions = malloc((size + 1) * sizeof(long));

    int x = 0, y = 0;
    positions[0] = pack(0, 0);
    for (int i = 0; i < size; i++) {
        move(file_content[i], &x, &y);
        positions[i + 1] = pack(x, y);
    }
    int part_1_res = count_unique(positions, size + 1);

    int santas[2][2] = {{0, 0}, {0, 0}}; // Santa and Robo-Santa
    positions[0] = pack(0, 0);
    for (int i = 0; i < size; i++) {
        int *santa = santas[i % 2];
        move(file_content[i], &santa[0], &santa[1]);
        positions[i + 1] = pack(santa[0], santa[1]);
    }
    int part_2_res = count_unique(positions, size + 1);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
