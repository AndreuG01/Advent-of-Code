#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **read_lines(const char *path, int *num_lines) {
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
    while (size > 0 && content[size - 1] == '\n') size--;
    content[size] = '\0';

    int capacity = 1;
    for (long i = 0; i < size; i++) {
        if (content[i] == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = content;
    while (1) {
        lines[(*num_lines)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

#define HALLWAY 11
#define BURROW_LENGTH 32
#define TABLE_SIZE (1 << 21)

static const int ROOM_COLUMNS[4] = {2, 4, 6, 8};
static const int STEP_ENERGY[4] = {1, 10, 100, 1000};

typedef struct {
    int energy;
    char burrow[BURROW_LENGTH];
} State;

// A binary heap of the burrows, with the least energy on top
static State *queue;
static int queue_size, queue_capacity;

static void push(const State *state) {
    if (queue_size == queue_capacity) {
        queue_capacity = queue_capacity == 0 ? 4096 : queue_capacity * 2;
        queue = realloc(queue, queue_capacity * sizeof(State));
    }
    int i = queue_size++;
    while (i > 0 && queue[(i - 1) / 2].energy > state->energy) {
        queue[i] = queue[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    queue[i] = *state;
}

static State pop(void) {
    State top = queue[0];
    State last = queue[--queue_size];
    int i = 0;
    while (2 * i + 1 < queue_size) {
        int child = 2 * i + 1;
        if (child + 1 < queue_size && queue[child + 1].energy < queue[child].energy) child++;
        if (queue[child].energy >= last.energy) break;
        queue[i] = queue[child];
        i = child;
    }
    queue[i] = last;
    return top;
}

// A hash table from burrow to its best energy. An empty burrow marks a free slot.
static State *best_energy;

static State *find_burrow(const char *burrow) {
    uint32_t hash = 2166136261u;
    for (const char *character = burrow; *character != '\0'; character++) {
        hash = (hash ^ (unsigned char)*character) * 16777619u;
    }
    uint32_t slot = hash % TABLE_SIZE;
    while (best_energy[slot].burrow[0] != '\0' && strcmp(best_energy[slot].burrow, burrow) != 0) {
        slot = (slot + 1) % TABLE_SIZE;
    }
    return &best_energy[slot];
}

static int hallway_clear(const char *burrow, int start, int end) {
    // start itself is not checked, as the amphipod moving can be there
    int step = start < end ? 1 : -1;
    for (int i = start + step; i != end + step; i += step) {
        if (burrow[i] != '.') return 0;
    }
    return 1;
}

static void add_move(State *moves, int *amount, const char *burrow, int energy, int first, int second) {
    State *move = &moves[(*amount)++];
    strcpy(move->burrow, burrow);
    move->burrow[first] = burrow[second];
    move->burrow[second] = burrow[first];
    move->energy = energy;
}

static int is_room_column(int position) {
    return position == 2 || position == 4 || position == 6 || position == 8;
}

static int next_moves(const char *burrow, int energy, int depth, State *moves) {
    // The burrow is the 11 hallway positions and then each room from top to bottom
    int amount = 0;

    // From the hallway into its room, only if the room has no strangers
    for (int position = 0; position < HALLWAY; position++) {
        char amphipod = burrow[position];
        if (amphipod == '.') continue;
        int room = amphipod - 'A';
        int room_start = HALLWAY + room * depth;
        int strangers = 0;
        int spot = -1;
        for (int i = 0; i < depth; i++) {
            char occupant = burrow[room_start + i];
            if (occupant == '.') spot = i;
            else if (occupant != amphipod) strangers = 1;
        }
        if (strangers || !hallway_clear(burrow, position, ROOM_COLUMNS[room])) continue;
        int steps = abs(position - ROOM_COLUMNS[room]) + spot + 1;
        add_move(moves, &amount, burrow, energy + steps * STEP_ENERGY[room], position, room_start + spot);
    }

    // From the top of a room to the hallway, unless everybody there is already home
    for (int room = 0; room < 4; room++) {
        int room_start = HALLWAY + room * depth;
        int top = depth;
        int strangers = 0;
        for (int i = depth - 1; i >= 0; i--) {
            char occupant = burrow[room_start + i];
            if (occupant == '.') continue;
            top = i;
            if (occupant != 'A' + room) strangers = 1;
        }
        if (!strangers) continue;
        char amphipod = burrow[room_start + top];
        for (int position = 0; position < HALLWAY; position++) {
            if (is_room_column(position)) continue;
            if (burrow[ROOM_COLUMNS[room]] != '.' || !hallway_clear(burrow, ROOM_COLUMNS[room], position)) continue;
            int steps = abs(position - ROOM_COLUMNS[room]) + top + 1;
            add_move(moves, &amount, burrow, energy + steps * STEP_ENERGY[amphipod - 'A'], room_start + top, position);
        }
    }

    return amount;
}

static int least_energy(char **rows, int depth) {
    // Dijkstra: always continue from the burrow that has spent the least energy so far
    State start = {.energy = 0};
    char goal[BURROW_LENGTH];
    memset(start.burrow, '.', HALLWAY);
    memset(goal, '.', HALLWAY);
    for (int room = 0; room < 4; room++) {
        for (int i = 0; i < depth; i++) {
            start.burrow[HALLWAY + room * depth + i] = rows[i][3 + 2 * room];
            goal[HALLWAY + room * depth + i] = 'A' + room;
        }
    }
    goal[HALLWAY + 4 * depth] = '\0';

    memset(best_energy, 0, (size_t)TABLE_SIZE * sizeof(State));
    *find_burrow(start.burrow) = start;
    queue_size = 0;
    push(&start);

    while (queue_size > 0) {
        State current = pop();
        if (strcmp(current.burrow, goal) == 0) return current.energy;
        if (current.energy > find_burrow(current.burrow)->energy) continue;

        State moves[64];
        int amount = next_moves(current.burrow, current.energy, depth, moves);
        for (int i = 0; i < amount; i++) {
            State *known = find_burrow(moves[i].burrow);
            if (known->burrow[0] == '\0' || moves[i].energy < known->energy) {
                *known = moves[i];
                push(&moves[i]);
            }
        }
    }
    return -1;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);
    best_energy = malloc((size_t)TABLE_SIZE * sizeof(State));

    char *rows[4];
    int amount = 0;
    for (int i = 0; i < num_lines; i++) {
        int letters = 0;
        for (char *character = file_content[i]; *character != '\0'; character++) {
            if (*character >= 'A' && *character <= 'D') letters++;
        }
        if (letters == 4) rows[amount++] = file_content[i];
    }

    int part_1_res = least_energy(rows, 2);
    // The two folded lines of the diagram go between the two rows of the input
    char *unfolded[4] = {rows[0], "  #D#C#B#A#", "  #D#B#A#C#", rows[1]};
    int part_2_res = least_energy(unfolded, 4);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
