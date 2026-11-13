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
    char name[4];
    char x[16];
    char y[16];
} Instruction;

static Instruction *program;
static int program_size;

static long long value_of(const long long *registers, const char *operand) {
    return isalpha((unsigned char)operand[0]) ? registers[operand[0] - 'a'] : atoll(operand);
}

// Fills the registers and returns how many times mul ran
static int run(long long *registers, int a, int stop) {
    memset(registers, 0, 26 * sizeof(long long));
    registers[0] = a;
    int position = 0;
    int mul_count = 0;
    while (position >= 0 && position < program_size && position != stop) {
        const Instruction *instruction = &program[position];
        long long y = value_of(registers, instruction->y);
        long long *x = &registers[instruction->x[0] - 'a'];
        if (strcmp(instruction->name, "set") == 0) {
            *x = y;
        } else if (strcmp(instruction->name, "sub") == 0) {
            *x -= y;
        } else if (strcmp(instruction->name, "mul") == 0) {
            *x *= y;
            mul_count++;
        } else if (strcmp(instruction->name, "jnz") == 0) {
            if (value_of(registers, instruction->x) != 0) {
                position += y;
                continue;
            }
        }
        position++;
    }
    return mul_count;
}

static bool is_prime(long long number) {
    for (long long divisor = 2; divisor * divisor <= number; divisor++) {
        if (number % divisor == 0) return false;
    }
    return true;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    char **lines = split_lines(file_content, &program_size);
    program = calloc(program_size, sizeof(Instruction));
    for (int i = 0; i < program_size; i++) {
        sscanf(lines[i], "%3s %15s %15s", program[i].name, program[i].x, program[i].y);
    }

    int part_2_res = 0;

    long long registers[26];
    int part_1_res = run(registers, 0, -1);

    // Part 2: the first 8 instructions set b and c. The rest is two slow nested loops
    // that set f to 0 when b is not prime, then add 1 to h and move b forward until it
    // reaches c. So h ends as the count of non primes from b to c, in jumps of the
    // value in the instruction before the last ("sub b -17").
    run(registers, 1, 8);
    long long jump = -atoll(program[program_size - 2].y);
    for (long long number = registers['b' - 'a']; number <= registers['c' - 'a']; number += jump) {
        if (!is_prime(number)) part_2_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
