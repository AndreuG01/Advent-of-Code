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

#define MAX_REGISTERS 1024

static char *names[MAX_REGISTERS];
static int registers[MAX_REGISTERS];
static int register_count = 0;

// Reading a register creates it
static int *get_register(char *name) {
    for (int i = 0; i < register_count; i++) {
        if (strcmp(names[i], name) == 0) return &registers[i];
    }
    names[register_count] = name;
    return &registers[register_count++];
}

static bool check(int a, const char *comparison, int b) {
    if (strcmp(comparison, ">") == 0) return a > b;
    if (strcmp(comparison, "<") == 0) return a < b;
    if (strcmp(comparison, ">=") == 0) return a >= b;
    if (strcmp(comparison, "<=") == 0) return a <= b;
    if (strcmp(comparison, "==") == 0) return a == b;
    return a != b;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_2_res = 0;

    int line_count;
    char **lines = split_lines(file_content, &line_count);
    for (int i = 0; i < line_count; i++) {
        // e.g. "c inc -20 if c == 10"
        char *reg = strtok(lines[i], " ");
        char *action = strtok(NULL, " ");
        int amount = atoi(strtok(NULL, " "));
        strtok(NULL, " "); // the "if"
        char *other = strtok(NULL, " ");
        char *comparison = strtok(NULL, " ");
        int value = atoi(strtok(NULL, " "));

        if (check(*get_register(other), comparison, value)) {
            int *target = get_register(reg);
            *target += strcmp(action, "inc") == 0 ? amount : -amount;
            if (*target > part_2_res) part_2_res = *target;
        }
    }

    int part_1_res = registers[0];
    for (int i = 0; i < register_count; i++) {
        if (registers[i] > part_1_res) part_1_res = registers[i];
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
