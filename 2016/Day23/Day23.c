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

static bool is_multiply_loop(const Instruction *program, int length, int i) {
    // "cpy b c, inc a, dec c, jnz c -2, dec d, jnz d -5" adds b to a, d times
    if (i + 5 >= length) return false;
    const char *names[6] = {"cpy", "inc", "dec", "jnz", "dec", "jnz"};
    for (int j = 0; j < 6; j++) {
        if (!is_name(&program[i + j], names[j])) return false;
    }
    const Instruction *copy = &program[i], *inner = &program[i + 2], *inner_jump = &program[i + 3];
    const Instruction *outer = &program[i + 4], *outer_jump = &program[i + 5];
    return strcmp(copy->y, inner->x) == 0 && strcmp(inner->x, inner_jump->x) == 0 && strcmp(inner_jump->y, "-2") == 0 &&
           strcmp(outer->x, outer_jump->x) == 0 && strcmp(outer_jump->y, "-5") == 0;
}

static void toggle(Instruction *instruction) {
    if (instruction->length == 2) {
        strcpy(instruction->name, is_name(instruction, "inc") ? "dec" : "inc");
    } else {
        strcpy(instruction->name, is_name(instruction, "jnz") ? "cpy" : "jnz");
    }
}

static long long run(const Instruction *original, int length, long long a) {
    // tgl changes the program
    Instruction *program = malloc(length * sizeof(Instruction));
    memcpy(program, original, length * sizeof(Instruction));

    long long registers[4] = {a, 0, 0, 0};
    int i = 0;
    while (i < length) {
        if (is_multiply_loop(program, length, i)) {
            long long *inner = reg(registers, program[i].y), *outer = reg(registers, program[i + 4].x);
            *reg(registers, program[i + 1].x) += value(registers, program[i].x) * *outer;
            *inner = 0;
            *outer = 0;
            i += 6;
            continue;
        }

        if (is_add_loop(program, length, i)) {
            long long *counter = reg(registers, program[i + 1].x);
            *reg(registers, program[i].x) += *counter;
            *counter = 0;
            i += 3;
            continue;
        }

        const Instruction *instruction = &program[i];
        if (is_name(instruction, "cpy")) {
            if (is_register(instruction->y)) {  // a toggled instruction can be invalid
                *reg(registers, instruction->y) = value(registers, instruction->x);
            }
        } else if (is_name(instruction, "inc")) {
            (*reg(registers, instruction->x))++;
        } else if (is_name(instruction, "dec")) {
            (*reg(registers, instruction->x))--;
        } else if (is_name(instruction, "jnz")) {
            if (value(registers, instruction->x) != 0) {
                i += value(registers, instruction->y);
                continue;
            }
        } else if (is_name(instruction, "tgl")) {
            long long target = i + value(registers, instruction->x);
            if (target >= 0 && target < length) toggle(&program[target]);
        }
        i++;
    }
    free(program);
    return registers[0];
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int length;
    Instruction *program = parse_program(file_content, &length);

    long long part_1_res = run(program, length, 7);
    long long part_2_res = run(program, length, 12);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
