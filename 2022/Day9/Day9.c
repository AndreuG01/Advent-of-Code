#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads the whole file, without the last line breaks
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
    while (size > 0 && (text[size - 1] == '\n' || text[size - 1] == '\r')) size--;
    text[size] = '\0';
    return text;
}

// Splits the text into its lines, in place
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (true) {
        lines[(*count)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

typedef struct {
    int x, y;
} Position;

static char **moves;
static int num_moves;

static int sign(int n) {
    return (n > 0) - (n < 0);
}

// Moves tail one step towards head, if they are no longer touching
static void follow(const Position *head, Position *tail) {
    int dx = head->x - tail->x;
    int dy = head->y - tail->y;
    if (abs(dx) > 1 || abs(dy) > 1) {
        tail->x += sign(dx);
        tail->y += sign(dy);
    }
}

static int compare_positions(const void *a, const void *b) {
    const Position *p = a;
    const Position *q = b;
    if (p->x != q->x) return p->x - q->x;
    return p->y - q->y;
}

static int simulate(int num_knots) {
    Position positions[10] = {{0, 0}};

    int total_steps = 1;
    for (int i = 0; i < num_moves; i++) total_steps += atoi(moves[i] + 2);

    // No sets here: keep every position of the tail and count the different ones at the end
    Position *tail_pos = malloc(total_steps * sizeof(Position));
    int num_pos = 0;
    tail_pos[num_pos++] = positions[0];

    for (int i = 0; i < num_moves; i++) {
        char direction = moves[i][0];
        int steps = atoi(moves[i] + 2);
        for (int k = 0; k < steps; k++) {
            if (direction == 'U') positions[0].y++;
            else if (direction == 'D') positions[0].y--;
            else if (direction == 'R') positions[0].x++;
            else positions[0].x--;

            for (int j = 1; j < num_knots; j++) follow(&positions[j - 1], &positions[j]);
            tail_pos[num_pos++] = positions[num_knots - 1];
        }
    }

    qsort(tail_pos, num_pos, sizeof(Position), compare_positions);
    int different = 1;
    for (int i = 1; i < num_pos; i++) {
        if (compare_positions(&tail_pos[i - 1], &tail_pos[i]) != 0) different++;
    }
    free(tail_pos);
    return different;
}

int main(int argc, char **argv) {
    moves = split_lines(read_file(argv[1]), &num_moves);

    int part_1_res = simulate(2);
    int part_2_res = simulate(10);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
