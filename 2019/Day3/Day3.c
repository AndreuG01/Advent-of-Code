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

static uint64_t point_key(int x, int y) {
    return (uint64_t)(uint32_t)x << 32 | (uint32_t)y;
}

static Map wire_points(char *path) {
    // points[(x, y)] = the steps needed to reach that point for the first time
    Map points = new_map(1 << 16);
    int x = 0, y = 0, steps = 0;
    for (char *move = strtok(path, ","); move != NULL; move = strtok(NULL, ",")) {
        int dx = move[0] == 'R' ? 1 : move[0] == 'L' ? -1 : 0;
        int dy = move[0] == 'U' ? 1 : move[0] == 'D' ? -1 : 0;
        int length = atoi(move + 1);
        for (int i = 0; i < length; i++) {
            x += dx;
            y += dy;
            steps++;
            if (!map_has(&points, point_key(x, y))) map_put(&points, point_key(x, y), steps);
        }
    }
    return points;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_1_res = INT32_MAX;
    int part_2_res = INT32_MAX;

    char *second_path = strchr(file_content, '\n');
    *second_path++ = '\0';
    Map first = wire_points(file_content);
    Map second = wire_points(second_path);

    for (size_t i = 0; i < first.capacity; i++) {
        if (!first.used[i] || !map_has(&second, first.keys[i])) continue;
        int x = (int32_t)(first.keys[i] >> 32);
        int y = (int32_t)first.keys[i];
        int distance = abs(x) + abs(y);
        int steps = first.values[i] + map_get(&second, first.keys[i], 0);
        if (distance < part_1_res) part_1_res = distance;
        if (steps < part_2_res) part_2_res = steps;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
