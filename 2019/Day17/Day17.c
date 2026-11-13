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

#define MAX_PATH 128

static char *view[256];
static int view_height = 0;

// The path is a list of moves like "L,8". A function is a piece of that path
typedef struct {
    int start;
    int length;
} Function;

static char path[MAX_PATH][8];
static int path_length = 0;
static char routine[11];
static int routine_length = 0;
static Function functions[3];
static int function_count = 0;

static bool is_scaffold(int x, int y) {
    return 0 <= y && y < view_height && 0 <= x && x < (int)strlen(view[y]) && view[y][x] != '.';
}

static void find_path(void) {
    // Walk straight for as long as possible, then turn to the only way left
    int x = 0, y = 0;
    for (int row = 0; row < view_height; row++) {
        char *robot = strchr(view[row], '^');
        if (robot != NULL) {
            x = robot - view[row];
            y = row;
        }
    }
    int dx = 0, dy = -1;
    while (true) {
        // y grows downwards
        char turn;
        int old_dx = dx;
        if (is_scaffold(x + dy, y - dx)) {
            turn = 'L';
            dx = dy;
            dy = -old_dx;
        } else if (is_scaffold(x - dy, y + dx)) {
            turn = 'R';
            dx = -dy;
            dy = old_dx;
        } else {
            return;
        }
        int steps = 0;
        while (is_scaffold(x + dx, y + dy)) {
            x += dx;
            y += dy;
            steps++;
        }
        snprintf(path[path_length++], 8, "%c,%d", turn, steps);
    }
}

static bool matches(Function function, int position) {
    if (position + function.length > path_length) return false;
    for (int i = 0; i < function.length; i++) {
        if (strcmp(path[function.start + i], path[position + i]) != 0) return false;
    }
    return true;
}

static int text_size(int start, int length) {
    int size = length - 1;
    for (int i = 0; i < length; i++) size += strlen(path[start + i]);
    return size;
}

// Tries every way of splitting the path in at most 3 functions of 20 characters
static bool compress(int position) {
    if (position == path_length) return true;
    if (routine_length == 10) return false;
    for (int i = 0; i < function_count; i++) {
        if (matches(functions[i], position)) {
            routine[routine_length++] = 'A' + i;
            if (compress(position + functions[i].length)) return true;
            routine_length--;
        }
    }
    if (function_count < 3) {
        for (int end = position + 1; end <= path_length; end++) {
            if (text_size(position, end - position) > 20) break;
            functions[function_count++] = (Function){position, end - position};
            routine[routine_length++] = 'A' + function_count - 1;
            if (compress(end)) return true;
            routine_length--;
            function_count--;
        }
    }
    return false;
}

int main(int argc, char **argv) {
    int64_t size;
    int64_t *program = read_program(argv[1], &size);

    int64_t part_1_res = 0;

    Intcode camera = new_intcode(program, size);
    run(&camera);
    char *text = malloc(camera.outputs.count + 1);
    for (int64_t i = 0; i < camera.outputs.count; i++) text[i] = camera.outputs.values[i];
    text[camera.outputs.count] = '\0';
    for (char *line = strtok(text, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        view[view_height++] = line;
    }

    for (int y = 0; y < view_height; y++) {
        for (int x = 0; x < (int)strlen(view[y]); x++) {
            if (is_scaffold(x, y) && is_scaffold(x + 1, y) && is_scaffold(x - 1, y) && is_scaffold(x, y + 1) && is_scaffold(x, y - 1)) {
                part_1_res += x * y;
            }
        }
    }

    find_path();
    compress(0);

    Intcode robot = new_intcode(program, size);
    robot.memory[0] = 2;
    for (int i = 0; i < routine_length; i++) {
        if (i > 0) push(&robot.inputs, ',');
        push(&robot.inputs, routine[i]);
    }
    push(&robot.inputs, '\n');
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < functions[i].length; j++) {
            if (j > 0) push(&robot.inputs, ',');
            push_text(&robot, path[functions[i].start + j]);
        }
        push(&robot.inputs, '\n');
    }
    push_text(&robot, "n\n");
    run(&robot);
    int64_t part_2_res = last(&robot.outputs);

    printf("Part 1 res: %" PRId64 "\n", part_1_res);
    printf("Part 2 res: %" PRId64 "\n", part_2_res);
    return 0;
}
