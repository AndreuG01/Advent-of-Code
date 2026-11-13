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

typedef struct {
    int x, y, size, used;
} Node;

typedef struct {
    int hole, data, steps;
} State;

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_lines;
    char **lines = split_lines(file_content, &num_lines);

    int part_1_res = 0;
    int part_2_res = 0;

    Node *nodes = malloc(num_lines * sizeof(Node));
    int num_nodes = 0;
    int width = 0, height = 0;
    for (int i = 0; i < num_lines; i++) {
        Node node;
        // e.g. "/dev/grid/node-x0-y0   10T    8T     2T   80%"
        if (sscanf(lines[i], "/dev/grid/node-x%d-y%d %dT %dT", &node.x, &node.y, &node.size, &node.used) == 4) {
            nodes[num_nodes++] = node;
            if (node.x >= width) width = node.x + 1;
            if (node.y >= height) height = node.y + 1;
        }
    }

    for (int a = 0; a < num_nodes; a++) {
        for (int b = 0; b < num_nodes; b++) {
            if (a != b && nodes[a].used != 0 && nodes[a].used <= nodes[b].size - nodes[b].used) part_1_res++;
        }
    }

    // Part 2: there's only one empty node, and data can only move into it, so moving
    // data is the same as moving the hole. Nodes with more data than the hole's size
    // never fit anywhere: they are walls
    int cells = width * height;
    int *used = malloc(cells * sizeof(int));  // the data of each place, -1 without a node
    for (int i = 0; i < cells; i++) used[i] = -1;

    int empty = 0, hole_size = 0, goal_x = 0;
    for (int i = 0; i < num_nodes; i++) {
        used[nodes[i].y * width + nodes[i].x] = nodes[i].used;
        if (nodes[i].used == 0) {
            empty = nodes[i].y * width + nodes[i].x;
            hole_size = nodes[i].size;
        }
        if (nodes[i].y == 0 && nodes[i].x > goal_x) goal_x = nodes[i].x;
    }

    bool *seen = calloc((size_t)cells * cells, sizeof(bool));
    State *queue = malloc((size_t)cells * cells * sizeof(State));
    int head = 0, tail = 0;
    seen[(size_t)empty * cells + goal_x] = true;
    queue[tail++] = (State){empty, goal_x, 0};

    int moves[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (head < tail) {
        State current = queue[head++];
        if (current.data == 0) {
            part_2_res = current.steps;
            break;
        }
        int x = current.hole % width, y = current.hole / width;
        for (int i = 0; i < 4; i++) {
            int new_x = x + moves[i][0], new_y = y + moves[i][1];
            if (new_x < 0 || new_x >= width || new_y < 0 || new_y >= height) continue;
            int next = new_y * width + new_x;
            if (used[next] != -1 && used[next] <= hole_size) {
                // The data of next goes to the hole: if it's the goal data, it moves too
                int new_data = next == current.data ? current.hole : current.data;
                if (!seen[(size_t)next * cells + new_data]) {
                    seen[(size_t)next * cells + new_data] = true;
                    queue[tail++] = (State){next, new_data, current.steps + 1};
                }
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
