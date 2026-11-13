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

// Places are numbers: 0 to 25 are the keys, 26 onwards the robots
#define FIRST_ROBOT 26
#define PLACES (FIRST_ROBOT + 4)

// A state keeps the keys in the low 26 bits and 5 bits per robot above them
#define PLACE_BITS 5
#define KEY_MASK ((1ULL << 26) - 1)

typedef struct {
    int key;
    int distance;
    uint32_t doors;
} Edge;

typedef struct {
    int x;
    int y;
    int steps;
    uint32_t doors;
} Step;

typedef struct {
    int64_t steps;
    uint64_t state;
} Item;

// A binary heap: the item with the fewest steps is always first
typedef struct {
    Item *items;
    size_t count;
    size_t capacity;
} Heap;

static void heap_push(Heap *heap, Item item) {
    if (heap->count == heap->capacity) {
        heap->capacity = heap->capacity == 0 ? 1024 : heap->capacity * 2;
        heap->items = realloc(heap->items, heap->capacity * sizeof(Item));
    }
    size_t i = heap->count++;
    while (i > 0 && heap->items[(i - 1) / 2].steps > item.steps) {
        heap->items[i] = heap->items[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap->items[i] = item;
}

static Item heap_pop(Heap *heap) {
    Item first = heap->items[0];
    Item moved = heap->items[--heap->count];
    size_t i = 0;
    while (true) {
        size_t child = 2 * i + 1;
        if (child >= heap->count) break;
        if (child + 1 < heap->count && heap->items[child + 1].steps < heap->items[child].steps) child++;
        if (heap->items[child].steps >= moved.steps) break;
        heap->items[i] = heap->items[child];
        i = child;
    }
    heap->items[i] = moved;
    return first;
}

static char *grid[128];
static int height = 0;
static int width = 0;

static Edge edges[PLACES][32];
static int edge_counts[PLACES];

static void edges_from(int place, int start_x, int start_y) {
    // One edge per key: steps to the key, and the doors in the way as a bit mask
    bool *seen = calloc(width * height, sizeof(bool));
    Step *queue = malloc(width * height * sizeof(Step));
    int head = 0, tail = 0;
    const int MOVES[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    edge_counts[place] = 0;
    seen[start_y * width + start_x] = true;
    queue[tail++] = (Step){start_x, start_y, 0, 0};
    while (head < tail) {
        Step current = queue[head++];
        for (int i = 0; i < 4; i++) {
            int x = current.x + MOVES[i][0];
            int y = current.y + MOVES[i][1];
            char cell = grid[y][x];
            if (cell == '#' || seen[y * width + x]) continue;
            seen[y * width + x] = true;
            uint32_t new_doors = current.doors;
            if (isupper((unsigned char)cell)) new_doors |= 1u << (cell - 'A');
            if (islower((unsigned char)cell)) {
                edges[place][edge_counts[place]++] = (Edge){cell - 'a', current.steps + 1, new_doors};
            }
            queue[tail++] = (Step){x, y, current.steps + 1, new_doors};
        }
    }
    free(seen);
    free(queue);
}

static int64_t shortest_path(void) {
    int robots = 0;
    uint64_t all_keys = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (grid[y][x] == '@') {
                edges_from(FIRST_ROBOT + robots, x, y);
                robots++;
            } else if (islower((unsigned char)grid[y][x])) {
                all_keys |= 1ULL << (grid[y][x] - 'a');
                edges_from(grid[y][x] - 'a', x, y);
            }
        }
    }

    // Dijkstra over (where every robot is, which keys we have)
    uint64_t start = 0;
    for (int i = 0; i < robots; i++) start |= (uint64_t)(FIRST_ROBOT + i) << (26 + PLACE_BITS * i);
    Heap queue = {0};
    Map best = new_map(1 << 16);
    heap_push(&queue, (Item){0, start});
    map_put(&best, start, 0);
    int64_t result = 0;
    while (queue.count > 0) {
        Item current = heap_pop(&queue);
        uint64_t keys = current.state & KEY_MASK;
        if (keys == all_keys) {
            result = current.steps;
            break;
        }
        if (current.steps > map_get(&best, current.state, INT64_MAX)) continue;
        for (int i = 0; i < robots; i++) {
            int shift = 26 + PLACE_BITS * i;
            int place = current.state >> shift & 31;
            for (int j = 0; j < edge_counts[place]; j++) {
                Edge *edge = &edges[place][j];
                uint64_t bit = 1ULL << edge->key;
                if (keys & bit || edge->doors & ~keys) continue;
                uint64_t state = (current.state & ~(31ULL << shift)) | (uint64_t)edge->key << shift | bit;
                int64_t steps = current.steps + edge->distance;
                if (steps < map_get(&best, state, INT64_MAX)) {
                    map_put(&best, state, steps);
                    heap_push(&queue, (Item){steps, state});
                }
            }
        }
    }
    free(queue.items);
    free_map(&best);
    return result;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int64_t part_2_res = 0;

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        grid[height++] = line;
    }
    width = strlen(grid[0]);
    int64_t part_1_res = shortest_path();

    // Part 2 splits the entrance in four, if the 3x3 around it is open
    int entrances = 0, x = 0, y = 0;
    for (int row = height - 1; row >= 0; row--) {
        for (int column = width - 1; column >= 0; column--) {
            if (grid[row][column] == '@') {
                entrances++;
                x = column;
                y = row;
            }
        }
    }
    int open = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (grid[y + dy][x + dx] == '.') open++;
        }
    }
    if (entrances == 1 && open == 8) {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                grid[y + dy][x + dx] = dx != 0 && dy != 0 ? '@' : '#';
            }
        }
        part_2_res = shortest_path();
    }

    printf("Part 1 res: %" PRId64 "\n", part_1_res);
    printf("Part 2 res: %" PRId64 "\n", part_2_res);
    return 0;
}
