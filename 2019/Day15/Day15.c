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

// The droid starts in the middle of a map much larger than the real one
#define SIDE 512
#define CENTRE (SIDE / 2)

static const int MOVES[5][2] = {{0, 0}, {0, -1}, {0, 1}, {-1, 0}, {1, 0}};
static const int OPPOSITE[5] = {0, 2, 1, 4, 3};

static Intcode droid;
static bool open_cells[SIDE][SIDE];
static int oxygen_x, oxygen_y;
static int distances[SIDE][SIDE];

static int send(int command) {
    push(&droid.inputs, command);
    run(&droid);
    return last(&droid.outputs);
}

static void explore(int x, int y) {
    // Depth first, walking back after every open cell, to know the whole map
    for (int command = 1; command <= 4; command++) {
        int cell_x = x + MOVES[command][0];
        int cell_y = y + MOVES[command][1];
        if (open_cells[cell_y][cell_x]) continue;
        int status = send(command);
        if (status == 0) continue;
        open_cells[cell_y][cell_x] = true;
        if (status == 2) {
            oxygen_x = cell_x;
            oxygen_y = cell_y;
        }
        explore(cell_x, cell_y);
        send(OPPOSITE[command]);
    }
}

// Fills distances, and returns the largest one
static int distances_from(int start_x, int start_y) {
    static int queue[SIDE * SIDE][2];
    memset(distances, -1, sizeof(distances));
    distances[start_y][start_x] = 0;
    queue[0][0] = start_x;
    queue[0][1] = start_y;
    int head = 0, tail = 1, farthest = 0;
    while (head < tail) {
        int x = queue[head][0];
        int y = queue[head][1];
        head++;
        if (distances[y][x] > farthest) farthest = distances[y][x];
        for (int command = 1; command <= 4; command++) {
            int cell_x = x + MOVES[command][0];
            int cell_y = y + MOVES[command][1];
            if (open_cells[cell_y][cell_x] && distances[cell_y][cell_x] < 0) {
                distances[cell_y][cell_x] = distances[y][x] + 1;
                queue[tail][0] = cell_x;
                queue[tail][1] = cell_y;
                tail++;
            }
        }
    }
    return farthest;
}

int main(int argc, char **argv) {
    int64_t size;
    int64_t *program = read_program(argv[1], &size);
    droid = new_intcode(program, size);

    open_cells[CENTRE][CENTRE] = true;
    explore(CENTRE, CENTRE);
    distances_from(CENTRE, CENTRE);
    int part_1_res = distances[oxygen_y][oxygen_x];
    int part_2_res = distances_from(oxygen_x, oxygen_y);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
