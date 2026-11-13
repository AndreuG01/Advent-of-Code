#include <ctype.h>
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

#define MAX_CAVES 32

static char names[MAX_CAVES][16];
static int num_caves = 0;
static int graph[MAX_CAVES][MAX_CAVES];
static int num_children[MAX_CAVES];
static int visited_small[MAX_CAVES];
static int start_cave, end_cave;

static int cave_id(const char *name) {
    for (int i = 0; i < num_caves; i++) {
        if (strcmp(names[i], name) == 0) return i;
    }
    strcpy(names[num_caves], name);
    return num_caves++;
}

static int count_paths(int node, int can_repeat) {
    // Depth first search. visited_small has the small caves of the current path.
    if (node == end_cave) return 1;

    int paths = 0;
    for (int i = 0; i < num_children[node]; i++) {
        int child = graph[node][i];
        if (child == start_cave) continue;
        if (isupper((unsigned char)names[child][0])) {
            paths += count_paths(child, can_repeat);
        } else if (!visited_small[child]) {
            visited_small[child] = 1;
            paths += count_paths(child, can_repeat);
            visited_small[child] = 0;
        } else if (can_repeat) {
            // Second visit to this small cave: it stays in visited_small and no more repeats are allowed
            paths += count_paths(child, 0);
        }
    }
    return paths;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    for (int i = 0; i < num_lines; i++) {
        char *separator = strchr(file_content[i], '-');
        *separator = '\0';
        int first = cave_id(file_content[i]);
        int second = cave_id(separator + 1);
        graph[first][num_children[first]++] = second;
        graph[second][num_children[second]++] = first;
    }
    start_cave = cave_id("start");
    end_cave = cave_id("end");

    int part_1_res = count_paths(start_cave, 0);
    int part_2_res = count_paths(start_cave, 1);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
