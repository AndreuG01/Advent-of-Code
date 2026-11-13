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

// A small hash map from numbers to numbers, with open addressing
typedef struct {
    uint64_t *keys;
    int64_t *values;
    bool *used;
    size_t capacity;
    size_t count;
} Map;

static Map new_map(size_t capacity) {
    Map map = {0};
    map.keys = malloc(capacity * sizeof(uint64_t));
    map.values = malloc(capacity * sizeof(int64_t));
    map.used = calloc(capacity, sizeof(bool));
    map.capacity = capacity;
    return map;
}

static void free_map(Map *map) {
    free(map->keys);
    free(map->values);
    free(map->used);
}

static size_t map_slot(const Map *map, uint64_t key) {
    // The capacity is a power of 2
    size_t slot = (key * 0x9E3779B97F4A7C15ULL >> 20) & (map->capacity - 1);
    while (map->used[slot] && map->keys[slot] != key) slot = (slot + 1) & (map->capacity - 1);
    return slot;
}

static bool map_has(const Map *map, uint64_t key) {
    return map->used[map_slot(map, key)];
}

static int64_t map_get(const Map *map, uint64_t key, int64_t fallback) {
    size_t slot = map_slot(map, key);
    return map->used[slot] ? map->values[slot] : fallback;
}

static void map_put(Map *map, uint64_t key, int64_t value) {
    if (map->count * 2 >= map->capacity) {
        Map bigger = new_map(map->capacity * 2);
        for (size_t i = 0; i < map->capacity; i++) {
            if (map->used[i]) map_put(&bigger, map->keys[i], map->values[i]);
        }
        free_map(map);
        *map = bigger;
    }
    size_t slot = map_slot(map, key);
    if (!map->used[slot]) {
        map->used[slot] = true;
        map->keys[slot] = key;
        map->count++;
    }
    map->values[slot] = value;
}

static const char *FONT[][2] = {
    {".##.#..##..######..##..#", "A"}, {"###.#..####.#..##..####.", "B"}, {".##.#..##...#...#..#.##.", "C"},
    {"#####...###.#...#...####", "E"}, {"#####...###.#...#...#...", "F"}, {".##.#..##...#.###..#.###", "G"},
    {"#..##..######..##..##..#", "H"}, {".###..#...#...#...#..###", "I"}, {"..##...#...#...##..#.##.", "J"},
    {"#..##.#.##..#.#.#.#.#..#", "K"}, {"#...#...#...#...#...####", "L"}, {".##.#..##..##..##..#.##.", "O"},
    {"###.#..##..####.#...#...", "P"}, {"###.#..##..####.#.#.#..#", "R"}, {".####...#....##....####.", "S"},
    {"#..##..##..##..##..#.##.", "U"}, {"#...#....#.#..#...#...#.", "Y"}, {"####...#..#..#..#...####", "Z"},
};

// The image is 6 rows of the given width
static void read_letters(char image[6][128], int width, char *letters) {
    // Letters are 4 wide and 6 tall, with 1 empty column between them
    int count = 0;
    for (int start = 0; start < width; start += 5) {
        char shape[25];
        for (int row = 0; row < 6; row++) {
            for (int i = 0; i < 4; i++) {
                shape[row * 4 + i] = start + i < width ? image[row][start + i] : '.';
            }
        }
        shape[24] = '\0';
        if (strchr(shape, '#') == NULL) continue;
        char letter = '?';
        for (size_t i = 0; i < sizeof(FONT) / sizeof(FONT[0]); i++) {
            if (strcmp(FONT[i][0], shape) == 0) letter = FONT[i][1][0];
        }
        letters[count++] = letter;
    }
    letters[count] = '\0';
}

static uint64_t panel_key(int x, int y) {
    return (uint64_t)(uint32_t)x << 32 | (uint32_t)y;
}

static Map paint(const int64_t *program, int64_t size, int start_colour) {
    Intcode robot = new_intcode(program, size);
    Map panels = new_map(1 << 14);
    map_put(&panels, panel_key(0, 0), start_colour);
    int x = 0, y = 0;
    int dx = 0, dy = -1;
    while (!robot.halted) {
        push(&robot.inputs, map_get(&panels, panel_key(x, y), 0));
        run(&robot);
        int colour = robot.outputs.values[robot.outputs.count - 2];
        int turn = robot.outputs.values[robot.outputs.count - 1];
        map_put(&panels, panel_key(x, y), colour);
        // y grows downwards
        int old_dx = dx;
        if (turn == 1) {
            dx = -dy;
            dy = old_dx;
        } else {
            dx = dy;
            dy = -old_dx;
        }
        x += dx;
        y += dy;
    }
    free_intcode(&robot);
    return panels;
}

int main(int argc, char **argv) {
    int64_t size;
    int64_t *program = read_program(argv[1], &size);

    Map first_run = paint(program, size, 0);
    size_t part_1_res = first_run.count;

    Map panels = paint(program, size, 1);
    int min_x = INT32_MAX, min_y = INT32_MAX, max_x = INT32_MIN;
    for (size_t i = 0; i < panels.capacity; i++) {
        if (!panels.used[i] || panels.values[i] != 1) continue;
        int x = (int32_t)(panels.keys[i] >> 32);
        int y = (int32_t)panels.keys[i];
        if (x < min_x) min_x = x;
        if (y < min_y) min_y = y;
        if (x > max_x) max_x = x;
    }
    char image[6][128];
    int width = max_x - min_x + 1;
    for (int y = 0; y < 6; y++) {
        for (int x = 0; x < width; x++) {
            image[y][x] = map_get(&panels, panel_key(min_x + x, min_y + y), 0) == 1 ? '#' : '.';
        }
    }
    char part_2_res[32];
    read_letters(image, width, part_2_res);

    printf("Part 1 res: %zu\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
