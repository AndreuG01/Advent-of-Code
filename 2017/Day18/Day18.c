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
    bool has_y;
} Instruction;

typedef struct {
    long long registers[26];
    int position;
    long long *queue;
    int queue_start, queue_end;
    int sent;
} Program;

static Instruction *program;
static int program_size;

static long long value_of(long long *registers, const char *operand) {
    return isalpha((unsigned char)operand[0]) ? registers[operand[0] - 'a'] : atoll(operand);
}

// Python's %: the result takes the sign of the divisor
static long long floor_mod(long long a, long long b) {
    return ((a % b) + b) % b;
}

static void arithmetic(long long *registers, const Instruction *instruction, long long y) {
    long long *x = &registers[instruction->x[0] - 'a'];
    if (strcmp(instruction->name, "set") == 0) *x = y;
    else if (strcmp(instruction->name, "add") == 0) *x += y;
    else if (strcmp(instruction->name, "mul") == 0) *x *= y;
    else if (strcmp(instruction->name, "mod") == 0) *x = floor_mod(*x, y);
}

static long long recover_frequency(void) {
    long long registers[26] = {0};
    int position = 0;
    long long last_sound = 0;
    while (position >= 0 && position < program_size) {
        const Instruction *instruction = &program[position];
        long long y = instruction->has_y ? value_of(registers, instruction->y) : 0;
        if (strcmp(instruction->name, "snd") == 0) {
            last_sound = value_of(registers, instruction->x);
        } else if (strcmp(instruction->name, "rcv") == 0) {
            if (value_of(registers, instruction->x) != 0) return last_sound;
        } else if (strcmp(instruction->name, "jgz") == 0) {
            if (value_of(registers, instruction->x) > 0) {
                position += y;
                continue;
            }
        } else {
            arithmetic(registers, instruction, y);
        }
        position++;
    }
    return last_sound;
}

static void push(Program *program_state, long long value) {
    program_state->queue = realloc(program_state->queue, (program_state->queue_end + 1) * sizeof(long long));
    program_state->queue[program_state->queue_end++] = value;
}

static int run_until_blocked(Program *me, Program *other) {
    int executed = 0;
    while (me->position >= 0 && me->position < program_size) {
        const Instruction *instruction = &program[me->position];
        long long y = instruction->has_y ? value_of(me->registers, instruction->y) : 0;
        if (strcmp(instruction->name, "snd") == 0) {
            push(other, value_of(me->registers, instruction->x));
            me->sent++;
        } else if (strcmp(instruction->name, "rcv") == 0) {
            if (me->queue_start == me->queue_end) return executed; // wait for the other program
            me->registers[instruction->x[0] - 'a'] = me->queue[me->queue_start++];
        } else if (strcmp(instruction->name, "jgz") == 0) {
            if (value_of(me->registers, instruction->x) > 0) {
                me->position += y;
                executed++;
                continue;
            }
        } else {
            arithmetic(me->registers, instruction, y);
        }
        me->position++;
        executed++;
    }
    return executed;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    char **lines = split_lines(file_content, &program_size);
    program = calloc(program_size, sizeof(Instruction));
    for (int i = 0; i < program_size; i++) {
        Instruction *instruction = &program[i];
        instruction->has_y = sscanf(lines[i], "%3s %15s %15s", instruction->name, instruction->x, instruction->y) == 3;
    }

    long long part_1_res = recover_frequency();

    // Take turns until neither program can move: that is the deadlock
    Program program_0 = {0};
    Program program_1 = {0};
    program_0.registers['p' - 'a'] = 0;
    program_1.registers['p' - 'a'] = 1;
    while (run_until_blocked(&program_0, &program_1) + run_until_blocked(&program_1, &program_0) > 0) {
    }
    int part_2_res = program_1.sent;

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
