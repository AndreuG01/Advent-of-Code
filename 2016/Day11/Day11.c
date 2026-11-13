#include <ctype.h>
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
    char *text = malloc(size + 1);
    size = fread(text, 1, size, file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

// Cuts the text in place, one string per line
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*count)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

#define MAX_PAIRS 7

// Elements are interchangeable, so the state only keeps the sorted pairs of
// floors: this is what makes the search small enough. A pair is the generator's
// floor * 16 + the chip's floor, and a state packs them all with the elevator
static int num_floors;

static uint64_t pack(int elevator, const int *pairs, int count) {
    uint64_t state = elevator;
    for (int i = 0; i < count; i++) state = state << 8 | pairs[i];
    return state;
}

static void unpack(uint64_t state, int *elevator, int *pairs, int count) {
    for (int i = count - 1; i >= 0; i--) {
        pairs[i] = state & 255;
        state >>= 8;
    }
    *elevator = state;
}

static void sort_pairs(int *pairs, int count) {
    for (int i = 1; i < count; i++) {
        int pair = pairs[i], j = i;
        for (; j > 0 && pairs[j - 1] > pair; j--) pairs[j] = pairs[j - 1];
        pairs[j] = pair;
    }
}

static bool is_safe(const int *pairs, int count) {
    int generator_floors = 0;
    for (int i = 0; i < count; i++) generator_floors |= 1 << (pairs[i] >> 4);
    // A chip away from its generator is fried if any other generator is there
    for (int i = 0; i < count; i++) {
        int generator = pairs[i] >> 4, chip = pairs[i] & 15;
        if (generator != chip && generator_floors >> chip & 1) return false;
    }
    return true;
}

// The states already seen: a hash set where 0 marks a free place
static uint64_t *seen;
static size_t seen_capacity, seen_size;

static bool seen_insert(uint64_t state) {
    uint64_t key = state + 1;
    size_t place = key * 0x9E3779B97F4A7C15ULL >> 20 & (seen_capacity - 1);
    while (seen[place] != 0) {
        if (seen[place] == key) return false;
        place = (place + 1) & (seen_capacity - 1);
    }
    seen[place] = key;
    seen_size++;
    return true;
}

static void seen_grow(void) {
    uint64_t *old = seen;
    size_t old_capacity = seen_capacity;
    seen_capacity *= 2;
    seen = calloc(seen_capacity, sizeof(uint64_t));
    seen_size = 0;
    for (size_t i = 0; i < old_capacity; i++) {
        if (old[i] != 0) seen_insert(old[i] - 1);
    }
    free(old);
}

static int min_steps(const int *start_pairs, int count) {
    int pairs[MAX_PAIRS];
    memcpy(pairs, start_pairs, count * sizeof(int));
    sort_pairs(pairs, count);
    uint64_t start = pack(0, pairs, count);

    int top = num_floors - 1;
    for (int i = 0; i < count; i++) pairs[i] = top * 16 + top;
    uint64_t goal = pack(top, pairs, count);

    seen_capacity = 1 << 16;
    seen_size = 0;
    seen = calloc(seen_capacity, sizeof(uint64_t));
    seen_insert(start);

    size_t queue_capacity = 1 << 16, head = 0, tail = 0;
    uint64_t *queue = malloc(queue_capacity * sizeof(uint64_t));
    int *steps = malloc(queue_capacity * sizeof(int));
    queue[tail] = start;
    steps[tail++] = 0;

    int res = -1;
    while (head < tail) {
        uint64_t state = queue[head];
        int current_steps = steps[head++];
        if (state == goal) {
            res = current_steps;
            break;
        }

        int elevator;
        unpack(state, &elevator, pairs, count);

        // Items on this floor: the index of the pair and 0 for generator or 1 for chip
        int items[MAX_PAIRS * 2][2];
        int num_items = 0;
        for (int i = 0; i < count; i++) {
            if (pairs[i] >> 4 == elevator) {
                items[num_items][0] = i;
                items[num_items++][1] = 0;
            }
            if ((pairs[i] & 15) == elevator) {
                items[num_items][0] = i;
                items[num_items++][1] = 1;
            }
        }

        for (int new_floor = elevator - 1; new_floor <= elevator + 1; new_floor += 2) {
            if (new_floor < 0 || new_floor >= num_floors) continue;
            for (int a = 0; a < num_items; a++) {
                for (int b = a; b < num_items; b++) {  // a == b carries a single item
                    int new_pairs[MAX_PAIRS];
                    memcpy(new_pairs, pairs, count * sizeof(int));
                    for (int i = 0; i < 2; i++) {
                        int *item = items[i == 0 ? a : b];
                        int *pair = &new_pairs[item[0]];
                        *pair = item[1] == 0 ? new_floor * 16 + (*pair & 15) : (*pair & ~15) + new_floor;
                    }
                    sort_pairs(new_pairs, count);
                    if (!is_safe(new_pairs, count)) continue;

                    uint64_t new_state = pack(new_floor, new_pairs, count);
                    if (seen_size * 2 >= seen_capacity) seen_grow();
                    if (seen_insert(new_state)) {
                        if (tail == queue_capacity) {
                            queue_capacity *= 2;
                            queue = realloc(queue, queue_capacity * sizeof(uint64_t));
                            steps = realloc(steps, queue_capacity * sizeof(int));
                        }
                        queue[tail] = new_state;
                        steps[tail++] = current_steps + 1;
                    }
                }
            }
        }
    }
    free(queue);
    free(steps);
    free(seen);
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    char **lines = split_lines(file_content, &num_floors);

    // For each element, its name and the floor of its generator and of its microchip
    char names[MAX_PAIRS][32];
    int pairs[MAX_PAIRS] = {0};
    int count = 0;

    for (int floor = 0; floor < num_floors; floor++) {
        char *previous = NULL;
        for (char *word = strtok(lines[floor], " ,."); word != NULL; word = strtok(NULL, " ,.")) {
            bool is_generator = strcmp(word, "generator") == 0 && previous != NULL;
            bool is_chip = strcmp(word, "microchip") == 0 && previous != NULL;
            if (is_generator || is_chip) {
                char name[32];
                snprintf(name, sizeof(name), "%s", previous);
                name[strcspn(name, "-")] = '\0';

                int element = 0;
                while (element < count && strcmp(names[element], name) != 0) element++;
                if (element == count) strcpy(names[count++], name);

                if (is_generator) pairs[element] += floor * 16;
                else pairs[element] += floor;
            }
            previous = word;
        }
    }

    int part_1_res = min_steps(pairs, count);
    // Part 2: two more elements, with generator and chip on the first floor
    pairs[count] = 0;
    pairs[count + 1] = 0;
    int part_2_res = min_steps(pairs, count + 2);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
