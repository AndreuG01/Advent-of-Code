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
    fclose(file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

#define NUM_OPERATIONS 16

// In order: addr addi mulr muli banr bani borr bori setr seti gtir gtri gtrr eqir eqri eqrr
static int operate(int operation, const int *r, int a, int b) {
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

static void run(int operation, const int *registers, int a, int b, int c, int *result) {
    int value = operate(operation, registers, a, b);
    memmove(result, registers, 4 * sizeof(int));
    result[c] = value;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    // The samples and the test program are separated by a few empty lines
    char *program = strstr(file_content, "\n\n\n\n");
    if (program != NULL) {
        *program = '\0';
        program += 4;
    }

    // possible[opcode] = the operations that fit every sample seen with that
    // opcode, as a bit mask over the list of operations
    uint32_t possible[NUM_OPERATIONS];
    bool pending[NUM_OPERATIONS] = {false};

    char *sample = file_content;
    while (*sample) {
        int before[4], after[4];
        int opcode, a, b, c, length;
        sscanf(sample, "Before: [%d, %d, %d, %d] %d %d %d %d After: [%d, %d, %d, %d]%n",
               &before[0], &before[1], &before[2], &before[3], &opcode, &a, &b, &c,
               &after[0], &after[1], &after[2], &after[3], &length);
        sample += length;
        while (isspace((unsigned char)*sample)) sample++;

        uint32_t matching = 0;
        for (int operation = 0; operation < NUM_OPERATIONS; operation++) {
            int result[4];
            run(operation, before, a, b, c, result);
            if (memcmp(result, after, sizeof(result)) == 0) matching |= (uint32_t)1 << operation;
        }
        if (__builtin_popcount(matching) >= 3) part_1_res++;
        if (!pending[opcode]) {
            pending[opcode] = true;
            possible[opcode] = (1 << NUM_OPERATIONS) - 1;
        }
        possible[opcode] &= matching;
    }

    // An opcode with a single option takes that option away from the others
    int opcodes[NUM_OPERATIONS] = {0};
    while (true) {
        int single = -1;
        for (int opcode = 0; opcode < NUM_OPERATIONS; opcode++) {
            if (pending[opcode] && __builtin_popcount(possible[opcode]) == 1) single = opcode;
        }
        if (single < 0) break;
        uint32_t name = possible[single];
        pending[single] = false;
        opcodes[single] = __builtin_ctz(name);
        for (int opcode = 0; opcode < NUM_OPERATIONS; opcode++) possible[opcode] &= ~name;
    }

    int registers[4] = {0, 0, 0, 0};
    if (program != NULL) {
        char *line = strtok(program, "\n");
        while (line != NULL) {
            int opcode, a, b, c;
            sscanf(line, "%d %d %d %d", &opcode, &a, &b, &c);
            run(opcodes[opcode], registers, a, b, c, registers);
            line = strtok(NULL, "\n");
        }
    }
    part_2_res = registers[0];

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
