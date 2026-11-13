#include <ctype.h>
#include <inttypes.h>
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
    char *content = malloc(size + 1);
    size = fread(content, 1, size, file);
    content[size] = '\0';
    fclose(file);
    return content;
}

static char *read_input(const char *path) {
    char *content = read_file(path);
    size_t size = strlen(content);
    while (size > 0 && isspace((unsigned char)content[size - 1])) content[--size] = '\0';
    return content;
}

static int64_t *read_program(const char *path, int64_t *size) {
    char *content = read_input(path);
    int64_t capacity = 1024;
    int64_t *program = malloc(capacity * sizeof(int64_t));
    *size = 0;
    for (char *value = strtok(content, ","); value != NULL; value = strtok(NULL, ",")) {
        if (*size == capacity) {
            capacity *= 2;
            program = realloc(program, capacity * sizeof(int64_t));
        }
        program[(*size)++] = strtoll(value, NULL, 10);
    }
    free(content);
    return program;
}

static int64_t run(int64_t *memory) {
    int64_t ip = 0;
    while (memory[ip] != 99) {
        int64_t opcode = memory[ip];
        int64_t a = memory[ip + 1];
        int64_t b = memory[ip + 2];
        int64_t target = memory[ip + 3];
        if (opcode == 1) memory[target] = memory[a] + memory[b];
        else memory[target] = memory[a] * memory[b];
        ip += 4;
    }
    return memory[0];
}

static int64_t run_with(const int64_t *program, int64_t size, int64_t noun, int64_t verb) {
    int64_t *memory = malloc(size * sizeof(int64_t));
    memcpy(memory, program, size * sizeof(int64_t));
    memory[1] = noun;
    memory[2] = verb;
    int64_t result = run(memory);
    free(memory);
    return result;
}

int main(int argc, char **argv) {
    int64_t size;
    int64_t *program = read_program(argv[1], &size);

    int64_t part_1_res = 0;
    int64_t part_2_res = 0;

    // The example is too short for the noun and verb of the puzzle: it runs as it is
    if (size <= 12) {
        part_1_res = run(program);
    } else {
        part_1_res = run_with(program, size, 12, 2);

        for (int noun = 0; noun < 100; noun++) {
            for (int verb = 0; verb < 100; verb++) {
                if (run_with(program, size, noun, verb) == 19690720) part_2_res = 100 * noun + verb;
            }
        }
    }

    printf("Part 1 res: %" PRId64 "\n", part_1_res);
    printf("Part 2 res: %" PRId64 "\n", part_2_res);
    return 0;
}
