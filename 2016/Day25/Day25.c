#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

// Cuts the text in place, one string per line
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*count)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

typedef struct {
    int length;  // number of words, the name included
    char name[4], x[16], y[16];
} Instruction;

static bool is_register(const char *operand) {
    return operand[0] >= 'a' && operand[0] <= 'd' && operand[1] == '\0';
}

static long long value(const long long *registers, const char *operand) {
    return is_register(operand) ? registers[operand[0] - 'a'] : atoll(operand);
}

static long long *reg(long long *registers, const char *operand) {
    return &registers[operand[0] - 'a'];
}

static Instruction *parse_program(char *text, int *count) {
    char **lines = split_lines(text, count);
    Instruction *program = malloc(*count * sizeof(Instruction));
    for (int i = 0; i < *count; i++) {
        Instruction *instruction = &program[i];
        instruction->y[0] = '\0';
        instruction->length = sscanf(lines[i], "%3s %15s %15s", instruction->name, instruction->x, instruction->y);
    }
    return program;
}

static bool is_name(const Instruction *instruction, const char *name) {
    return strcmp(instruction->name, name) == 0;
}

static bool is_add_loop(const Instruction *program, int length, int i) {
    // "inc x, dec y, jnz y -2" adds y to x one by one
    if (i + 2 >= length) return false;
    const Instruction *first = &program[i], *second = &program[i + 1], *third = &program[i + 2];
    return is_name(first, "inc") && is_name(second, "dec") && is_name(third, "jnz") &&
           strcmp(third->x, second->x) == 0 && strcmp(third->y, "-2") == 0;
}

typedef struct {
    long long values[6];
} State;

static bool is_clock(const Instruction *program, int length, long long a) {
    long long registers[4] = {a, 0, 0, 0};
    long long expected = 0;
    int num_seen = 0, capacity = 64;
    State *seen = malloc(capacity * sizeof(State));  // program states right after each output
    bool res = false;

    int i = 0;
    while (i < length) {
        if (is_add_loop(program, length, i)) {
            long long *counter = reg(registers, program[i + 1].x);
            *reg(registers, program[i].x) += *counter;
            *counter = 0;
            i += 3;
            continue;
        }

        const Instruction *instruction = &program[i];
        if (is_name(instruction, "cpy")) {
            *reg(registers, instruction->y) = value(registers, instruction->x);
        } else if (is_name(instruction, "inc")) {
            (*reg(registers, instruction->x))++;
        } else if (is_name(instruction, "dec")) {
            (*reg(registers, instruction->x))--;
        } else if (is_name(instruction, "jnz")) {
            if (value(registers, instruction->x) != 0) {
                i += value(registers, instruction->y);
                continue;
            }
        } else if (is_name(instruction, "out")) {
            if (value(registers, instruction->x) != expected) break;
            expected = 1 - expected;

            // Back in a state already seen: the signal repeats forever
            State state = {{i, expected, registers[0], registers[1], registers[2], registers[3]}};
            for (int j = 0; j < num_seen && !res; j++) {
                res = memcmp(&seen[j], &state, sizeof(State)) == 0;
            }
            if (res) break;
            if (num_seen == capacity) seen = realloc(seen, (capacity *= 2) * sizeof(State));
            seen[num_seen++] = state;
        }
        i++;
    }
    free(seen);
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int length;
    Instruction *program = parse_program(file_content, &length);

    long long a = 1;
    while (!is_clock(program, length, a)) a++;
    long long part_1_res = a;
    const char *part_2_res = "Merry Christmas!";

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
