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

static int64_t *program;
static int64_t program_size;

static bool in_beam(int x, int y) {
    Intcode drone = new_intcode(program, program_size);
    push(&drone.inputs, x);
    push(&drone.inputs, y);
    run(&drone);
    bool result = last(&drone.outputs) == 1;
    free_intcode(&drone);
    return result;
}

int main(int argc, char **argv) {
    program = read_program(argv[1], &program_size);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int x = 0; x < 50; x++) {
        for (int y = 0; y < 50; y++) {
            if (in_beam(x, y)) part_1_res++;
        }
    }

    // Follow the lower edge of the beam. The square fits when the corner 99 to the
    // right and 99 up from that edge is still in the beam
    int x = 0;
    int y = 100;
    while (true) {
        while (!in_beam(x, y)) x++;
        if (in_beam(x + 99, y - 99)) {
            part_2_res = x * 10000 + y - 99;
            break;
        }
        y++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
