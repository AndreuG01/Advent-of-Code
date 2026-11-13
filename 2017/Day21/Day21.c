#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_input(const char *path) {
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
    while (size > 0 && isspace((unsigned char)content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

static char **split_lines(char *content, int *count) {
    char **lines = NULL;
    *count = 0;
    for (char *line = strtok(content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        lines = realloc(lines, (*count + 1) * sizeof(char *));
        lines[(*count)++] = line;
    }
    return lines;
}

typedef struct {
    char rows[4][4]; // the square a rule produces, of 3 or 4 rows
} Rule;

// A pattern is at most 3x3, so its bits are the rule's index. No hash map needed.
static Rule rules_2[1 << 4];
static Rule rules_3[1 << 9];

static int pattern_key(char pattern[3][3], int size) {
    int key = 0;
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) key = key << 1 | (pattern[row][col] == '#');
    }
    return key;
}

static void rotate(char pattern[3][3], int size) {
    char rotated[3][3];
    for (int row = 0; row < size; row++) {
        for (int col = 0; col < size; col++) rotated[row][col] = pattern[size - 1 - col][row];
    }
    memcpy(pattern, rotated, sizeof(rotated));
}

static void flip(char pattern[3][3], int size, char flipped[3][3]) {
    for (int row = 0; row < size; row++) memcpy(flipped[size - 1 - row], pattern[row], 3);
}

static char *enhance(const char *grid, int *size) {
    int block = *size % 2 == 0 ? 2 : 3;
    int new_size = *size / block * (block + 1);
    char *new_grid = malloc((size_t)new_size * new_size);
    for (int top = 0; top < *size / block; top++) {
        for (int left = 0; left < *size / block; left++) {
            char square[3][3];
            for (int row = 0; row < block; row++) {
                memcpy(square[row], &grid[(size_t)(top * block + row) * *size + left * block], block);
            }
            int key = pattern_key(square, block);
            const Rule *rule = block == 2 ? &rules_2[key] : &rules_3[key];
            for (int row = 0; row <= block; row++) {
                memcpy(&new_grid[(size_t)(top * (block + 1) + row) * new_size + left * (block + 1)], rule->rows[row], block + 1);
            }
        }
    }
    *size = new_size;
    return new_grid;
}

static int pixels_on(const char *grid, int size) {
    int total = 0;
    for (size_t i = 0; i < (size_t)size * size; i++) {
        if (grid[i] == '#') total++;
    }
    return total;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    // Store every rotation and flip of each rule, so a lookup is enough
    int count;
    char **lines = split_lines(file_content, &count);
    for (int i = 0; i < count; i++) {
        char *arrow = strstr(lines[i], " => ");
        char *result = arrow + 4;
        int size = strchr(lines[i], '/') - lines[i];

        char pattern[3][3];
        for (int row = 0; row < size; row++) memcpy(pattern[row], lines[i] + row * (size + 1), size);
        Rule rule;
        for (int row = 0; row <= size; row++) memcpy(rule.rows[row], result + row * (size + 2), size + 1);

        Rule *rules = size == 2 ? rules_2 : rules_3;
        for (int turn = 0; turn < 4; turn++) {
            rotate(pattern, size);
            rules[pattern_key(pattern, size)] = rule;
            char flipped[3][3];
            flip(pattern, size, flipped);
            rules[pattern_key(flipped, size)] = rule;
        }
    }

    // The example only has rules for two enhancements
    bool example = strstr(argv[1], "example") != NULL;
    int part_1_iterations = example ? 2 : 5;
    int part_2_iterations = example ? 2 : 18;

    int part_1_res = 0;
    int size = 3;
    char *grid = malloc(9);
    memcpy(grid, ".#...####", 9);
    for (int iteration = 1; iteration <= part_2_iterations; iteration++) {
        char *new_grid = enhance(grid, &size);
        free(grid);
        grid = new_grid;
        if (iteration == part_1_iterations) part_1_res = pixels_on(grid, size);
    }
    int part_2_res = pixels_on(grid, size);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
