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

#define MAX_LIST 32
#define MAX_TEXT 64

typedef struct {
    char values[MAX_LIST][MAX_TEXT];
    int count;
} List;

// Taking any of these ends the game
static const char *DANGEROUS[] = {"infinite loop", "molten lava", "photons", "giant electromagnet", "escape pod"};

static Intcode droid;
static List visited;
static List carried;
static List checkpoint_path;
static char floor_direction[MAX_TEXT];

static void add(List *list, const char *value) {
    strcpy(list->values[list->count++], value);
}

static bool contains(const List *list, const char *value) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->values[i], value) == 0) return true;
    }
    return false;
}

static bool is_dangerous(const char *item) {
    for (size_t i = 0; i < sizeof(DANGEROUS) / sizeof(DANGEROUS[0]); i++) {
        if (strcmp(DANGEROUS[i], item) == 0) return true;
    }
    return false;
}

static const char *opposite(const char *door) {
    if (strcmp(door, "north") == 0) return "south";
    if (strcmp(door, "south") == 0) return "north";
    if (strcmp(door, "east") == 0) return "west";
    return "east";
}

static char *send(const char *command) {
    if (command[0] != '\0') {
        push_text(&droid, command);
        push(&droid.inputs, '\n');
    }
    run(&droid);
    char *text = malloc(droid.outputs.count + 1);
    for (int64_t i = 0; i < droid.outputs.count; i++) text[i] = droid.outputs.values[i];
    text[droid.outputs.count] = '\0';
    clear(&droid.outputs);
    return text;
}

static void send_action(const char *action, const char *item) {
    char command[MAX_TEXT + 8];
    snprintf(command, sizeof(command), "%s %s", action, item);
    free(send(command));
}

static void parse_room(const char *text, char *name, List *doors, List *items) {
    char *copy = strdup(text);
    List *section = doors;
    doors->count = 0;
    items->count = 0;
    for (char *line = strtok(copy, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        size_t length = strlen(line);
        if (strncmp(line, "== ", 3) == 0 && length > 6 && strcmp(line + length - 3, " ==") == 0) {
            memcpy(name, line + 3, length - 6);
            name[length - 6] = '\0';
        } else if (strcmp(line, "Doors here lead:") == 0) {
            section = doors;
        } else if (strcmp(line, "Items here:") == 0) {
            section = items;
        } else if (strncmp(line, "- ", 2) == 0) {
            add(section, line + 2);
        }
    }
    free(copy);
}

static void explore(const char *text, List *path) {
    // Walks every room picking up everything safe, and comes back
    char name[MAX_TEXT];
    List doors, items;
    parse_room(text, name, &doors, &items);
    add(&visited, name);
    for (int i = 0; i < items.count; i++) {
        if (!is_dangerous(items.values[i])) {
            send_action("take", items.values[i]);
            add(&carried, items.values[i]);
        }
    }
    const char *way_back = path->count > 0 ? opposite(path->values[path->count - 1]) : "";
    if (strcmp(name, "Security Checkpoint") == 0) {
        // The only door that isn't the way back goes to the floor that weighs us
        checkpoint_path = *path;
        for (int i = 0; i < doors.count; i++) {
            if (strcmp(doors.values[i], way_back) != 0) {
                strcpy(floor_direction, doors.values[i]);
                break;
            }
        }
        return;
    }
    for (int i = 0; i < doors.count; i++) {
        if (strcmp(doors.values[i], way_back) == 0) continue;
        char *next_room = send(doors.values[i]);
        char next_name[MAX_TEXT];
        List next_doors, next_items;
        parse_room(next_room, next_name, &next_doors, &next_items);
        if (!contains(&visited, next_name)) {
            add(path, doors.values[i]);
            explore(next_room, path);
            path->count--;
        }
        free(next_room);
        free(send(opposite(doors.values[i])));
    }
}

// The passcode comes after the word "typing", or 0 if it isn't there
static int64_t find_passcode(const char *text) {
    for (const char *found = strstr(text, "typing "); found != NULL; found = strstr(found + 1, "typing ")) {
        if (isdigit((unsigned char)found[7])) return strtoll(found + 7, NULL, 10);
    }
    return 0;
}

int main(int argc, char **argv) {
    int64_t size;
    int64_t *program = read_program(argv[1], &size);
    droid = new_intcode(program, size);

    int64_t part_1_res = 0;

    static List path;
    char *first_room = send("");
    explore(first_room, &path);
    free(first_room);
    for (int i = 0; i < checkpoint_path.count; i++) free(send(checkpoint_path.values[i]));

    // Try every combination of items on the floor
    for (int i = 0; i < carried.count; i++) send_action("drop", carried.values[i]);
    int holding = 0;
    for (int combination = 0; combination < 1 << carried.count; combination++) {
        for (int i = 0; i < carried.count; i++) {
            int bit = 1 << i;
            if (holding & bit && !(combination & bit)) send_action("drop", carried.values[i]);
            else if (!(holding & bit) && combination & bit) send_action("take", carried.values[i]);
        }
        holding = combination;
        char *answer = send(floor_direction);
        part_1_res = find_passcode(answer);
        free(answer);
        if (part_1_res != 0) break;
    }

    // Part 2 has no puzzle: its star only needs the other 49 stars
    const char *part_2_res = "Merry Christmas";

    printf("Part 1 res: %" PRId64 "\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
