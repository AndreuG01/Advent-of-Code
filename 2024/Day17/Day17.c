#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

#define MAX_PROGRAM 64
#define MAX_OUTPUTS 256
#define MAX_CANDIDATES 65536

static ll program[MAX_PROGRAM];
static int program_size;

static ll combo(ll operand, ll register_a, ll register_b, ll register_c) {
    if (operand == 4) return register_a;
    if (operand == 5) return register_b;
    if (operand == 6) return register_c;
    return operand;
}

static ll divide(ll operand, ll register_a, ll register_b, ll register_c) {
    ll shift = combo(operand, register_a, register_b, register_c);
    return shift >= 63 ? 0 : register_a >> shift;
}

// Fills outputs and returns how many values the program printed
static int run(ll register_a, ll register_b, ll register_c, ll *outputs) {
    int instruction_counter = 0;
    int num_outputs = 0;
    while (instruction_counter < program_size && num_outputs < MAX_OUTPUTS) {
        ll opcode = program[instruction_counter];
        ll operand = program[instruction_counter + 1];
        if (opcode == 0) {
            register_a = divide(operand, register_a, register_b, register_c);
        } else if (opcode == 1) {
            register_b ^= operand;
        } else if (opcode == 2) {
            register_b = combo(operand, register_a, register_b, register_c) % 8;
        } else if (opcode == 3) {
            if (register_a != 0) {
                instruction_counter = operand;
                continue;
            }
        } else if (opcode == 4) {
            register_b ^= register_c;
        } else if (opcode == 5) {
            outputs[num_outputs++] = combo(operand, register_a, register_b, register_c) % 8;
        } else if (opcode == 6) {
            register_b = divide(operand, register_a, register_b, register_c);
        } else if (opcode == 7) {
            register_c = divide(operand, register_a, register_b, register_c);
        }
        instruction_counter += 2;
    }
    return num_outputs;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    ll register_a, register_b, register_c;
    sscanf(file_content[0], "Register A: %lld", &register_a);
    sscanf(file_content[1], "Register B: %lld", &register_b);
    sscanf(file_content[2], "Register C: %lld", &register_c);
    for (char *num = strtok(strchr(file_content[4], ':') + 2, ","); num != NULL; num = strtok(NULL, ",")) {
        program[program_size++] = atoll(num);
    }

    ll outputs[MAX_OUTPUTS];
    int num_outputs = run(register_a, register_b, register_c, outputs);
    printf("Part 1 res: ");
    for (int i = 0; i < num_outputs; i++) printf(i > 0 ? ",%lld" : "%lld", outputs[i]);
    printf("\n");

    // Part 2: the program is a loop that outputs one value and then divides A by
    // 8 (adv 3) until A is 0. So the last output only depends on the highest 3
    // bits of A, the one before it on the next 3 bits, and so on. Build A from
    // the end of the program backwards, 3 bits at a time, keeping every value
    // whose output matches the tail of the program seen so far.
    static ll candidates[MAX_CANDIDATES], next_candidates[MAX_CANDIDATES];
    int num_candidates = 1;
    candidates[0] = 0;
    for (int i = program_size - 1; i >= 0; i--) {
        int tail_size = program_size - i;
        int num_next = 0;
        for (int c = 0; c < num_candidates; c++) {
            for (ll bits = 0; bits < 8; bits++) {
                ll value = candidates[c] * 8 + bits;
                int printed = run(value, register_b, register_c, outputs);
                if (printed == tail_size && memcmp(outputs, program + i, sizeof(ll) * tail_size) == 0) {
                    next_candidates[num_next++] = value;
                }
            }
        }
        memcpy(candidates, next_candidates, sizeof(ll) * num_next);
        num_candidates = num_next;
    }

    ll part_2_res = 0;
    for (int c = 0; c < num_candidates; c++) {
        if (candidates[c] > 0 && (part_2_res == 0 || candidates[c] < part_2_res)) part_2_res = candidates[c];
    }
    if (part_2_res > 0) {
        printf("Part 2 res: %lld\n", part_2_res);
    } else {
        printf("Part 2: no value of A makes this program output itself\n");
    }
    return 0;
}
