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

#define NUM_NAMES (26 * 26 * 26)
#define MAX_WIRES 32

typedef struct {
    int neighbours[MAX_WIRES];
    int length;
} Component;

static Component *graph;
static int num_components = 0;
static int ids[NUM_NAMES];

// Names have 3 lowercase letters, so they fit in a number in base 26
static int component_id(const char *name) {
    int key = (name[0] - 'a') * 26 * 26 + (name[1] - 'a') * 26 + name[2] - 'a';
    if (ids[key] == 0) ids[key] = ++num_components;
    return ids[key] - 1;
}

static void connect(int from, int to) {
    for (int i = 0; i < graph[from].length; i++) {
        if (graph[from].neighbours[i] == to) return;
    }
    graph[from].neighbours[graph[from].length++] = to;
}

// Shortest path that respects the wires already used in that direction. In previous,
// -2 is a component not reached and -1 is the source. Returns how many were reached
static int find_path(int source, int target, const bool *used, int *previous, int *queue) {
    for (int i = 0; i < num_components; i++) previous[i] = -2;
    previous[source] = -1;
    int first = 0;
    int last = 0;
    queue[last++] = source;
    while (first < last) {
        int curr = queue[first++];
        if (curr == target) break;
        for (int i = 0; i < graph[curr].length; i++) {
            int neighbour = graph[curr].neighbours[i];
            if (previous[neighbour] == -2 && !used[curr * num_components + neighbour]) {
                previous[neighbour] = curr;
                queue[last++] = neighbour;
            }
        }
    }
    return last;
}

// Maximum flow with wires of capacity 1. If only 3 paths exist, source and target
// are on different sides of the cut, and the last search can only see the group
// of the source. Returns -1 if they are on the same side
static int group_size(int source, int target) {
    bool *used = calloc((size_t)num_components * num_components, sizeof(bool));
    int *previous = malloc(num_components * sizeof(int));
    int *queue = malloc(num_components * sizeof(int));

    for (int i = 0; i < 3; i++) {
        find_path(source, target, used, previous, queue);
        int curr = target;
        while (previous[curr] >= 0) {
            int before = previous[curr];
            // Going back cancels the flow
            if (used[curr * num_components + before]) used[curr * num_components + before] = false;
            else used[before * num_components + curr] = true;
            curr = before;
        }
    }

    int reached = find_path(source, target, used, previous, queue);
    int res = previous[target] != -2 ? -1 : reached;
    free(used);
    free(previous);
    free(queue);
    return res;
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    // Every name takes 4 characters of the file, so this is more than enough
    int capacity = 0;
    for (int i = 0; i < num_lines; i++) capacity += strlen(lines[i]) / 4 + 1;
    graph = calloc(capacity, sizeof(Component));

    for (int i = 0; i < num_lines; i++) {
        int name = component_id(lines[i]);
        char *other = strtok(strchr(lines[i], ':') + 1, " ");
        while (other != NULL) {
            int other_id = component_id(other);
            connect(name, other_id);
            connect(other_id, name);
            other = strtok(NULL, " ");
        }
    }

    int part_1_res = 0;
    int part_2_res = 0;

    for (int target = 1; target < num_components; target++) {
        int size = group_size(0, target);
        if (size >= 0) {
            part_1_res = size * (num_components - size);
            break;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
