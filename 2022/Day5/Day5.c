#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads the whole file, without the last line breaks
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
    fclose(file);
    while (size > 0 && (text[size - 1] == '\n' || text[size - 1] == '\r')) size--;
    text[size] = '\0';
    return text;
}

// Splits the text into its lines, in place
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (true) {
        lines[(*count)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

#define STACKS 10
#define MAX_CRATES 512

// Not using a stack since the input comes in reverse order: position 0 is the top
static char stacks_part1[STACKS][MAX_CRATES];
static char stacks_part2[STACKS][MAX_CRATES];

// Moves the first how crates of origin on top of to, keeping their order
static void move_crates(char *origin, char *to, int how) {
    memmove(to + how, to, strlen(to) + 1);
    memcpy(to, origin, how);
    memmove(origin, origin + how, strlen(origin + how) + 1);
}

static void append(char *stack, char crate) {
    int length = strlen(stack);
    stack[length] = crate;
    stack[length + 1] = '\0';
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);
    bool fill_done = false;

    for (int i = 0; i < count; i++) {
        int how, origin, to;
        if (sscanf(lines[i], "move %d from %d to %d", &how, &origin, &to) == 3) {
            origin--;
            to--;
            for (int j = 0; j < how; j++) move_crates(stacks_part1[origin], stacks_part1[to], 1);
            move_crates(stacks_part2[origin], stacks_part2[to], how);
        } else {
            for (int idx = 1; lines[i][idx - 1]; idx++) {
                char c = lines[i][idx - 1];
                if (c == '1') fill_done = true;
                if (!fill_done && !strchr(" []", c)) {
                    append(stacks_part1[idx / 4], c);
                    append(stacks_part2[idx / 4], c);
                }
            }
        }
    }

    char part_1_res[STACKS + 1] = "";
    char part_2_res[STACKS + 1] = "";
    for (int i = 0; i < STACKS; i++) {
        if (stacks_part1[i][0]) append(part_1_res, stacks_part1[i][0]);
        if (stacks_part2[i][0]) append(part_2_res, stacks_part2[i][0]);
    }

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
