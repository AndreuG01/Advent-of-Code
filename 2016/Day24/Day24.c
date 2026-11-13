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

#define MAX_LOCATIONS 10

static char **grid;
static int width, height;
static int distances[MAX_LOCATIONS][MAX_LOCATIONS];
static int others[MAX_LOCATIONS];
static int num_others;
static int part_1_res = -1;
static int part_2_res = -1;

static void distances_from(int name, const int *positions) {
    int *steps = malloc(width * height * sizeof(int));
    memset(steps, -1, width * height * sizeof(int));
    int *queue = malloc(width * height * sizeof(int));
    int head = 0, tail = 0;
    steps[positions[name]] = 0;
    queue[tail++] = positions[name];

    int moves[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (head < tail) {
        int current = queue[head++];
        int x = current % width, y = current / width;
        for (int i = 0; i < 4; i++) {
            int new_x = x + moves[i][0], new_y = y + moves[i][1];
            int next = new_y * width + new_x;
            if (grid[new_y][new_x] != '#' && steps[next] == -1) {
                steps[next] = steps[current] + 1;
                queue[tail++] = next;
            }
        }
    }

    for (int other = 0; other < MAX_LOCATIONS; other++) {
        if (positions[other] != -1) distances[name][other] = steps[positions[other]];
    }
    free(steps);
    free(queue);
}

// Tries every order of the places left, from the place we are in
static void visit(int current, int length, int used) {
    if (used == num_others) {
        if (part_1_res == -1 || length < part_1_res) part_1_res = length;
        int total = length + distances[current][0];
        if (part_2_res == -1 || total < part_2_res) part_2_res = total;
        return;
    }
    for (int i = used; i < num_others; i++) {
        int next = others[i];
        others[i] = others[used];
        others[used] = next;
        visit(next, length + distances[current][next], used + 1);
        others[used] = others[i];
        others[i] = next;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    grid = split_lines(file_content, &height);
    width = strlen(grid[0]);

    int positions[MAX_LOCATIONS];
    for (int i = 0; i < MAX_LOCATIONS; i++) positions[i] = -1;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (isdigit((unsigned char)grid[y][x])) positions[grid[y][x] - '0'] = y * width + x;
        }
    }

    // Walk the maze once per location, and the rest is the travelling salesman
    // problem with only a few places
    for (int name = 0; name < MAX_LOCATIONS; name++) {
        if (positions[name] == -1) continue;
        distances_from(name, positions);
        if (name != 0) others[num_others++] = name;
    }

    visit(0, 0, 0);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
