#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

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
    fclose(file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// Each region type forbids the tool with its same number
#define TORCH 1

// A map from number to number: open addressing, doubling when half full
typedef struct {
    uint64_t *keys;
    int *values;
    bool *used;
    size_t capacity;
    size_t count;
} Map;

static size_t map_slot(const Map *map, uint64_t key) {
    size_t slot = key * 0x9E3779B97F4A7C15ULL % map->capacity;
    while (map->used[slot] && map->keys[slot] != key) slot = (slot + 1) % map->capacity;
    return slot;
}

static void map_init(Map *map, size_t capacity) {
    map->keys = malloc(capacity * sizeof(uint64_t));
    map->values = malloc(capacity * sizeof(int));
    map->used = calloc(capacity, sizeof(bool));
    map->capacity = capacity;
    map->count = 0;
}

static void map_set(Map *map, uint64_t key, int value) {
    if (2 * (map->count + 1) > map->capacity) {
        Map old = *map;
        map_init(map, old.capacity * 2);
        for (size_t i = 0; i < old.capacity; i++) {
            if (old.used[i]) map_set(map, old.keys[i], old.values[i]);
        }
        free(old.keys);
        free(old.values);
        free(old.used);
    }
    size_t slot = map_slot(map, key);
    if (!map->used[slot]) {
        map->used[slot] = true;
        map->keys[slot] = key;
        map->count++;
    }
    map->values[slot] = value;
}

static bool map_get(const Map *map, uint64_t key, int *value) {
    size_t slot = map_slot(map, key);
    if (!map->used[slot]) return false;
    *value = map->values[slot];
    return true;
}

static long long depth;
static int target_x, target_y;
static Map erosion_levels;

static uint64_t region_key(int x, int y) {
    return (uint64_t)x << 32 | (uint32_t)y;
}

static int erosion(int x, int y) {
    int level;
    if (map_get(&erosion_levels, region_key(x, y), &level)) return level;

    long long geologic;
    if ((x == 0 && y == 0) || (x == target_x && y == target_y)) geologic = 0;
    else if (y == 0) geologic = x * 16807LL;
    else if (x == 0) geologic = y * 48271LL;
    else geologic = (long long)erosion(x - 1, y) * erosion(x, y - 1);

    level = (geologic + depth) % 20183;
    map_set(&erosion_levels, region_key(x, y), level);
    return level;
}

static int region(int x, int y) {
    return erosion(x, y) % 3;
}

typedef struct {
    int time, x, y, tool;
} Item;

static Item *heap;
static size_t heap_size = 0;
static size_t heap_capacity = 1024;

static void heap_push(Item item) {
    if (heap_size == heap_capacity) {
        heap_capacity *= 2;
        heap = realloc(heap, heap_capacity * sizeof(Item));
    }
    size_t i = heap_size++;
    while (i > 0 && heap[(i - 1) / 2].time > item.time) {
        heap[i] = heap[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap[i] = item;
}

static Item heap_pop(void) {
    Item top = heap[0];
    Item last = heap[--heap_size];
    size_t i = 0;
    while (2 * i + 1 < heap_size) {
        size_t child = 2 * i + 1;
        if (child + 1 < heap_size && heap[child + 1].time < heap[child].time) child++;
        if (heap[child].time >= last.time) break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return top;
}

static uint64_t state_key(int x, int y, int tool) {
    return ((uint64_t)x << 32 | (uint32_t)y << 2) | (uint32_t)tool;
}

static Map times;

static void try_move(int new_time, int x, int y, int tool) {
    int known;
    if (!map_get(&times, state_key(x, y, tool), &known) || new_time < known) {
        map_set(&times, state_key(x, y, tool), new_time);
        heap_push((Item){new_time, x, y, tool});
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    sscanf(file_content, "depth: %lld target: %d,%d", &depth, &target_x, &target_y);

    map_init(&erosion_levels, 1 << 16);
    map_init(&times, 1 << 16);
    heap = malloc(heap_capacity * sizeof(Item));

    // Build the map row by row, so the recursion above stays shallow
    for (int y = 0; y <= target_y; y++) {
        for (int x = 0; x <= target_x; x++) {
            part_1_res += region(x, y);
        }
    }

    // Dijkstra over (x, y, tool)
    map_set(&times, state_key(0, 0, TORCH), 0);
    heap_push((Item){0, 0, 0, TORCH});
    while (heap_size > 0) {
        Item item = heap_pop();
        int time = item.time, x = item.x, y = item.y, tool = item.tool;
        if (x == target_x && y == target_y && tool == TORCH) {
            part_2_res = time;
            break;
        }
        int known;
        map_get(&times, state_key(x, y, tool), &known);
        if (time > known) continue;

        // Change to the other tool allowed here
        try_move(time + 7, x, y, 3 - region(x, y) - tool);

        int around[4][2] = {{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}};
        for (int i = 0; i < 4; i++) {
            int nx = around[i][0];
            int ny = around[i][1];
            if (nx >= 0 && ny >= 0 && region(nx, ny) != tool) try_move(time + 1, nx, ny, tool);
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
