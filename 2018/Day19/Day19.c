#include <ctype.h>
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
    fclose(file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

static const char *NAMES[] = {"addr", "addi", "mulr", "muli", "banr", "bani", "borr", "bori",
                              "setr", "seti", "gtir", "gtri", "gtrr", "eqir", "eqri", "eqrr"};

static long long operate(int operation, const long long *r, long long a, long long b) {
    switch (operation) {
        case 0: return r[a] + r[b];
        case 1: return r[a] + b;
        case 2: return r[a] * r[b];
        case 3: return r[a] * b;
        case 4: return r[a] & r[b];
        case 5: return r[a] & b;
        case 6: return r[a] | r[b];
        case 7: return r[a] | b;
        case 8: return r[a];
        case 9: return a;
        case 10: return a > r[b];
        case 11: return r[a] > b;
        case 12: return r[a] > r[b];
        case 13: return a == r[b];
        case 14: return r[a] == b;
        default: return r[a] == r[b];
    }
}

typedef struct {
    int operation;
    long long a, b, c;
} Instruction;

static int ip_register;
static Instruction *program;
static int program_length;

static long long sum_of_divisors(long long number) {
    long long res = 0;
    for (long long i = 1; i <= number; i++) {
        if (number % i == 0) res += i;
    }
    return res;
}

static long long run(long long first_register) {
    long long registers[6] = {first_register, 0, 0, 0, 0, 0};
    long long ip = 0;
    long long steps = 0;
    while (0 <= ip && ip < program_length) {
        // The program jumps to the end to prepare a number, comes back to
        // instruction 1 and then adds up the divisors of that number with two
        // nested loops: far too slow to run, so do it directly
        if (ip == 1 && steps > 1) {
            long long largest = registers[0];
            for (int i = 1; i < 6; i++) {
                if (registers[i] > largest) largest = registers[i];
            }
            return sum_of_divisors(largest);
        }

        registers[ip_register] = ip;
        Instruction instruction = program[ip];
        registers[instruction.c] = operate(instruction.operation, registers, instruction.a, instruction.b);
        ip = registers[ip_register] + 1;
        steps++;
    }
    return registers[0];
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    sscanf(lines[0], "#ip %d", &ip_register);
    program_length = num_lines - 1;
    program = malloc(program_length * sizeof(Instruction));
    for (int i = 0; i < program_length; i++) {
        char name[8];
        Instruction *instruction = &program[i];
        sscanf(lines[i + 1], "%7s %lld %lld %lld", name, &instruction->a, &instruction->b, &instruction->c);
        for (int operation = 0; operation < 16; operation++) {
            if (strcmp(NAMES[operation], name) == 0) instruction->operation = operation;
        }
    }

    long long part_1_res = run(0);
    long long part_2_res = run(1);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
