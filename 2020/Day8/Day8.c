#include <ctype.h>
#include <stdbool.h>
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

// Cuts the text at every newline and returns the lines
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*count)++] = c + 1;
        }
    }
    return lines;
}

typedef struct {
    char operation[4];
    int argument;
} Instruction;

// Returns the accumulator, and sets whether the program reached its end
static int run(const Instruction *program, int size, bool *finished) {
    int acc = 0;
    int pos = 0;
    bool *visited = calloc(size, sizeof(bool));
    while (pos < size && !visited[pos]) {
        visited[pos] = true;
        if (strcmp(program[pos].operation, "acc") == 0) acc += program[pos].argument;
        pos += strcmp(program[pos].operation, "jmp") == 0 ? program[pos].argument : 1;
    }
    free(visited);
    *finished = pos >= size;
    return acc;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_2_res = 0;

    int size;
    char **lines = split_lines(file_content, &size);
    Instruction *program = malloc(size * sizeof(Instruction));
    for (int i = 0; i < size; i++) {
        sscanf(lines[i], "%3s %d", program[i].operation, &program[i].argument);
    }

    bool finished;
    int part_1_res = run(program, size, &finished);

    // Part 2: try swapping each jmp and nop until the program ends
    for (int i = 0; i < size; i++) {
        char original[4];
        strcpy(original, program[i].operation);
        if (strcmp(original, "acc") == 0) continue;

        strcpy(program[i].operation, strcmp(original, "jmp") == 0 ? "nop" : "jmp");
        int acc = run(program, size, &finished);
        strcpy(program[i].operation, original);
        if (finished) {
            part_2_res = acc;
            break;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
