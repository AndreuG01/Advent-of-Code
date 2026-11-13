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

// parents[x] = the object that x orbits. Names are short: their bytes are the key
static Map parents;

static uint64_t name_key(const char *name) {
    uint64_t key = 0;
    for (; *name != '\0'; name++) key = key << 8 | (unsigned char)*name;
    return key;
}

static int path_to_com(uint64_t name, uint64_t *path) {
    int length = 0;
    while (map_has(&parents, name)) {
        name = map_get(&parents, name, 0);
        if (path != NULL) path[length] = name;
        length++;
    }
    return length;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    parents = new_map(1 << 12);
    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        char *satellite = strchr(line, ')');
        *satellite++ = '\0';
        map_put(&parents, name_key(satellite), name_key(line));
    }

    for (size_t i = 0; i < parents.capacity; i++) {
        if (parents.used[i]) part_1_res += path_to_com(parents.keys[i], NULL);
    }

    // The transfers go up to the first common object and back down
    uint64_t you_name = name_key("YOU");
    uint64_t santa_name = name_key("SAN");
    if (map_has(&parents, you_name) && map_has(&parents, santa_name)) {
        uint64_t *you = malloc(parents.count * sizeof(uint64_t));
        uint64_t *santa = malloc(parents.count * sizeof(uint64_t));
        int you_length = path_to_com(you_name, you);
        int santa_length = path_to_com(santa_name, santa);
        int common = 0;
        for (int i = 0; i < you_length; i++) {
            for (int j = 0; j < santa_length; j++) {
                if (you[i] == santa[j]) common++;
            }
        }
        part_2_res = you_length + santa_length - 2 * common;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
