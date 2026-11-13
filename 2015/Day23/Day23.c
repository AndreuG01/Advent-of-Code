#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INSTRUCTIONS 128

typedef struct {
    char action[4];
    int reg; // 0 for a, 1 for b
    int offset;
} Instruction;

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
    text[size] = 0;
    fclose(file);
    return text;
}

static Instruction instructions[MAX_INSTRUCTIONS];
static int count = 0;

static void run(long *registers) {
    int pc = 0;
    while (pc >= 0 && pc < count) {
        Instruction *instruction = &instructions[pc];
        const char *action = instruction->action;
        long *reg = &registers[instruction->reg];
        if (strcmp(action, "hlf") == 0) {
            *reg /= 2;
        } else if (strcmp(action, "tpl") == 0) {
            *reg *= 3;
        } else if (strcmp(action, "inc") == 0) {
            (*reg)++;
        } else if (strcmp(action, "jmp") == 0) {
            pc += instruction->offset;
            continue;
        } else if (strcmp(action, "jie") == 0 && *reg % 2 == 0) {
            pc += instruction->offset;
            continue;
        } else if (strcmp(action, "jio") == 0 && *reg == 1) { // jump if ONE, not if odd
            pc += instruction->offset;
            continue;
        }
        pc++;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        Instruction *instruction = &instructions[count++];
        char reg = 'a';
        sscanf(line, "%3s", instruction->action);
        if (strcmp(instruction->action, "jmp") == 0) sscanf(line + 4, "%d", &instruction->offset);
        else sscanf(line + 4, "%c, %d", &reg, &instruction->offset);
        instruction->reg = reg - 'a';
    }

    long registers[2] = {0, 0};
    run(registers);
    // The puzzle's example asks for register a
    long part_1_res = strstr(argv[1], "example") ? registers[0] : registers[1];

    // Part 2: same program, but register a starts at 1
    long registers_2[2] = {1, 0};
    run(registers_2);
    long part_2_res = registers_2[1];

    printf("Part 1 res: %ld\n", part_1_res);
    printf("Part 2 res: %ld\n", part_2_res);
    return 0;
}
