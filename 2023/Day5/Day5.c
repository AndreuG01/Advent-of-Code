#include <ctype.h>
#include <stdbool.h>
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
    fclose(file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// Cuts the text into lines, in place
static char **split_lines(char *text, int *num_lines) {
    int capacity = 2;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*num_lines)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

#define MAX_MAPS 16
#define MAX_MAPPINGS 64
#define MAX_SEEDS 64

typedef struct {
    long long destination, source, length;
} Mapping;

typedef struct {
    Mapping mappings[MAX_MAPPINGS];
    int length;
} Map;

typedef struct {
    long long start, end; // [start, end)
} Range;

typedef struct {
    Range *items;
    int length, capacity;
} RangeList;

static void push(RangeList *list, long long start, long long end) {
    if (list->length == list->capacity) {
        list->capacity = list->capacity ? list->capacity * 2 : 16;
        list->items = realloc(list->items, list->capacity * sizeof(Range));
    }
    list->items[list->length++] = (Range){start, end};
}

static long long seed_location(long long seed, Map *maps, int num_maps) {
    for (int i = 0; i < num_maps; i++) {
        for (int j = 0; j < maps[i].length; j++) {
            Mapping *mapping = &maps[i].mappings[j];
            if (mapping->source <= seed && seed < mapping->source + mapping->length) {
                seed += mapping->destination - mapping->source;
                break;
            }
        }
    }
    return seed;
}

// Cut every range into the pieces each mapping moves. Whatever no mapping
// touches stays where it is
static RangeList map_ranges(RangeList ranges, Map *curr_map) {
    RangeList moved = {0};
    for (int i = 0; i < curr_map->length; i++) {
        Mapping *mapping = &curr_map->mappings[i];
        long long shift = mapping->destination - mapping->source;
        RangeList remaining = {0};
        for (int j = 0; j < ranges.length; j++) {
            long long start = ranges.items[j].start;
            long long end = ranges.items[j].end;
            long long overlap_start = start > mapping->source ? start : mapping->source;
            long long source_end = mapping->source + mapping->length;
            long long overlap_end = end < source_end ? end : source_end;
            if (overlap_start >= overlap_end) {
                push(&remaining, start, end);
                continue;
            }
            push(&moved, overlap_start + shift, overlap_end + shift);
            if (start < overlap_start) push(&remaining, start, overlap_start);
            if (overlap_end < end) push(&remaining, overlap_end, end);
        }
        free(ranges.items);
        ranges = remaining;
    }
    for (int j = 0; j < ranges.length; j++) push(&moved, ranges.items[j].start, ranges.items[j].end);
    free(ranges.items);
    return moved;
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    long long seeds[MAX_SEEDS];
    int num_seeds = 0;
    char *text = strchr(lines[0], ':') + 1;
    char *end;
    while (true) {
        long long seed = strtoll(text, &end, 10);
        if (end == text) break;
        seeds[num_seeds++] = seed;
        text = end;
    }

    static Map maps[MAX_MAPS];
    int num_maps = 0;
    for (int i = 1; i < num_lines; i++) {
        if (lines[i][0] == '\0') continue;
        if (!isdigit((unsigned char)lines[i][0])) {
            num_maps++; // The title of a new map
            continue;
        }
        Map *curr_map = &maps[num_maps - 1];
        Mapping *mapping = &curr_map->mappings[curr_map->length++];
        sscanf(lines[i], "%lld %lld %lld", &mapping->destination, &mapping->source, &mapping->length);
    }

    long long part_1_res = seed_location(seeds[0], maps, num_maps);
    for (int i = 1; i < num_seeds; i++) {
        long long location = seed_location(seeds[i], maps, num_maps);
        if (location < part_1_res) part_1_res = location;
    }

    // Part 2: the seeds line is made of (start, length) pairs
    RangeList ranges = {0};
    for (int i = 0; i < num_seeds; i += 2) push(&ranges, seeds[i], seeds[i] + seeds[i + 1]);
    for (int i = 0; i < num_maps; i++) ranges = map_ranges(ranges, &maps[i]);

    long long part_2_res = ranges.items[0].start;
    for (int i = 1; i < ranges.length; i++) {
        if (ranges.items[i].start < part_2_res) part_2_res = ranges.items[i].start;
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
