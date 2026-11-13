#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

#define DIMS 71

typedef struct {
    int x, y;
} Pos;

// Number of tiles of the shortest path, or 0 if there is no path
static int bfs_path(const Pos *blocked_positions, int count) {
    int tiles[DIMS][DIMS] = {{0}};  // Tiles on the way here, -1 if blocked
    for (int i = 0; i < count; i++) tiles[blocked_positions[i].x][blocked_positions[i].y] = -1;

    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    Pos queue[DIMS * DIMS];
    int queue_start = 0, queue_end = 0;
    queue[queue_end++] = (Pos){0, 0};
    tiles[0][0] = 1;
    while (queue_start < queue_end) {
        Pos curr = queue[queue_start++];
        if (curr.x == DIMS - 1 && curr.y == DIMS - 1) return tiles[curr.x][curr.y];
        for (int d = 0; d < 4; d++) {
            int nx = curr.x + directions[d][0], ny = curr.y + directions[d][1];
            if (nx >= 0 && nx < DIMS && ny >= 0 && ny < DIMS && tiles[nx][ny] == 0) {
                tiles[nx][ny] = tiles[curr.x][curr.y] + 1;
                queue[queue_end++] = (Pos){nx, ny};
            }
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int num_bytes = 1024;
    Pos *blocked_positions = malloc(sizeof(Pos) * num_lines);
    for (int i = 0; i < num_lines; i++) {
        int x, y;
        sscanf(file_content[i], "%d,%d", &y, &x);
        blocked_positions[i] = (Pos){x, y};
    }

    int part_1_count = num_bytes + 1 < num_lines ? num_bytes + 1 : num_lines;
    int part_1_res = bfs_path(blocked_positions, part_1_count) - 1;

    // Binary search for part 2, to do a "speeded up brute force approach"
    int left = 0, right = num_lines - 1;
    int first_failure = -1;
    while (left <= right) {
        int idx = left + (right - left) / 2;
        if (bfs_path(blocked_positions, idx) > 0) {
            left = idx + 1;
        } else {
            first_failure = idx;
            right = idx - 1;
        }
    }

    // Without any failure the index counts from the end, as a negative index does in Python
    int last = first_failure - 1;
    if (last < 0) last += num_lines;
    Pos first_pos = blocked_positions[last];

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d,%d\n", first_pos.y, first_pos.x);
    return 0;
}
