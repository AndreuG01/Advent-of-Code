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

typedef struct {
    int64_t *values;
    int64_t head;
    int64_t count;
    int64_t capacity;
} Queue;

static void push(Queue *queue, int64_t value) {
    if (queue->count == queue->capacity) {
        queue->capacity = queue->capacity == 0 ? 64 : queue->capacity * 2;
        queue->values = realloc(queue->values, queue->capacity * sizeof(int64_t));
    }
    queue->values[queue->count++] = value;
}

static bool is_empty(const Queue *queue) {
    return queue->head == queue->count;
}

static int64_t pop_front(Queue *queue) {
    return queue->values[queue->head++];
}

static int64_t last(const Queue *queue) {
    return queue->values[queue->count - 1];
}

static void clear(Queue *queue) {
    queue->head = 0;
    queue->count = 0;
}

typedef struct {
    int64_t *memory;
    int64_t size;
    int64_t ip;
    int64_t base;
    Queue inputs;
    Queue outputs;
    bool halted;
} Intcode;

static Intcode new_intcode(const int64_t *program, int64_t size) {
    Intcode computer = {0};
    computer.memory = malloc(size * sizeof(int64_t));
    memcpy(computer.memory, program, size * sizeof(int64_t));
    computer.size = size;
    return computer;
}

static void free_intcode(Intcode *computer) {
    free(computer->memory);
    free(computer->inputs.values);
    free(computer->outputs.values);
}

static int64_t get(const Intcode *computer, int64_t address) {
    return address < computer->size ? computer->memory[address] : 0;
}

static void set(Intcode *computer, int64_t address, int64_t value) {
    if (address >= computer->size) {
        computer->memory = realloc(computer->memory, (address + 1) * sizeof(int64_t));
        memset(computer->memory + computer->size, 0, (address + 1 - computer->size) * sizeof(int64_t));
        computer->size = address + 1;
    }
    computer->memory[address] = value;
}

static int64_t address_of(const Intcode *computer, int offset) {
    // The digits above the opcode give the mode of each parameter
    int64_t divisor = 10;
    for (int i = 0; i < offset; i++) divisor *= 10;
    int64_t mode = get(computer, computer->ip) / divisor % 10;
    if (mode == 0) return get(computer, computer->ip + offset);
    if (mode == 1) return computer->ip + offset;
    return computer->base + get(computer, computer->ip + offset);
}

// Runs until the program halts, or until it needs an input it doesn't have
static void run(Intcode *computer) {
    while (true) {
        int64_t opcode = get(computer, computer->ip) % 100;
        if (opcode == 99) {
            computer->halted = true;
            return;
        }
        if (opcode == 3 && is_empty(&computer->inputs)) return;
        if (opcode == 1 || opcode == 2 || opcode == 7 || opcode == 8) {
            int64_t a = get(computer, address_of(computer, 1));
            int64_t b = get(computer, address_of(computer, 2));
            int64_t value;
            if (opcode == 1) value = a + b;
            else if (opcode == 2) value = a * b;
            else if (opcode == 7) value = a < b;
            else value = a == b;
            set(computer, address_of(computer, 3), value);
            computer->ip += 4;
        } else if (opcode == 3) {
            set(computer, address_of(computer, 1), pop_front(&computer->inputs));
            computer->ip += 2;
        } else if (opcode == 4) {
            push(&computer->outputs, get(computer, address_of(computer, 1)));
            computer->ip += 2;
        } else if (opcode == 5 || opcode == 6) {
            bool condition = get(computer, address_of(computer, 1)) != 0;
            if (condition == (opcode == 5)) computer->ip = get(computer, address_of(computer, 2));
            else computer->ip += 3;
        } else if (opcode == 9) {
            computer->base += get(computer, address_of(computer, 1));
            computer->ip += 2;
        }
    }
}

static void push_text(Intcode *computer, const char *text) {
    for (; *text != '\0'; text++) push(&computer->inputs, *text);
}

int main(int argc, char **argv) {
    int64_t size;
    int64_t *program = read_program(argv[1], &size);

    int64_t part_1_res = 0;
    int64_t part_2_res = 0;

    Intcode computers[50];
    for (int address = 0; address < 50; address++) {
        computers[address] = new_intcode(program, size);
        push(&computers[address].inputs, address);
    }

    bool nat_full = false;
    int64_t nat_x = 0, nat_y = 0;
    bool last_set = false;
    int64_t last_y = 0;
    while (part_2_res == 0) {
        bool idle = true;
        for (int i = 0; i < 50; i++) {
            Intcode *computer = &computers[i];
            if (!is_empty(&computer->inputs)) idle = false;
            else push(&computer->inputs, -1);
            run(computer);
            for (int64_t j = 0; j + 2 < computer->outputs.count; j += 3) {
                idle = false;
                int64_t destination = computer->outputs.values[j];
                int64_t x = computer->outputs.values[j + 1];
                int64_t y = computer->outputs.values[j + 2];
                if (destination == 255) {
                    if (!nat_full) part_1_res = y;
                    nat_full = true;
                    nat_x = x;
                    nat_y = y;
                } else {
                    push(&computers[destination].inputs, x);
                    push(&computers[destination].inputs, y);
                }
            }
            clear(&computer->outputs);
        }

        if (idle && nat_full) {
            if (last_set && nat_y == last_y) part_2_res = last_y;
            last_set = true;
            last_y = nat_y;
            push(&computers[0].inputs, nat_x);
            push(&computers[0].inputs, nat_y);
        }
    }

    printf("Part 1 res: %" PRId64 "\n", part_1_res);
    printf("Part 2 res: %" PRId64 "\n", part_2_res);
    return 0;
}
