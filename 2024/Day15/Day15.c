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

#define WALL -2
#define EMPTY -1

typedef struct {
    int x[2], y[2];  // The cells of the box, only the first `width` are used
} Box;

// Runs the robot on the map with every tile `width` cells wide, and returns the sum of the box coordinates
static ll simulate(char **grid, int rows, const char *movements, int width) {
    int cols = strlen(grid[0]) * width;
    // cells[x * cols + y] is a wall, empty, or the index of the box on it
    int *cells = malloc(sizeof(int) * rows * cols);
    for (int i = 0; i < rows * cols; i++) cells[i] = EMPTY;
    Box *boxes = malloc(sizeof(Box) * rows * cols);
    int num_boxes = 0;
    int curr_x = 0, curr_y = 0;
    for (int x = 0; x < rows; x++) {
        for (int y = 0; grid[x][y]; y++) {
            char tile = grid[x][y];
            if (tile == '@') {
                curr_x = x;
                curr_y = y * width;
            } else if (tile == '#') {
                for (int i = 0; i < width; i++) cells[x * cols + y * width + i] = WALL;
            } else if (tile == 'O') {
                for (int i = 0; i < width; i++) {
                    boxes[num_boxes].x[i] = x;
                    boxes[num_boxes].y[i] = y * width + i;
                    cells[x * cols + y * width + i] = num_boxes;
                }
                num_boxes++;
            }
        }
    }

    int *update_boxes = malloc(sizeof(int) * (num_boxes + 1));
    bool *updating = calloc(num_boxes + 1, sizeof(bool));
    for (const char *direction = movements; *direction; direction++) {
        int dx = *direction == '^' ? -1 : *direction == 'v' ? 1 : 0;
        int dy = *direction == '<' ? -1 : *direction == '>' ? 1 : 0;
        int new_x = curr_x + dx, new_y = curr_y + dy;
        if (cells[new_x * cols + new_y] == WALL) continue;

        // Every box pushed by the robot or by another pushed box moves, unless one of them hits a wall
        bool can_move = true;
        int num_updates = 0;
        if (cells[new_x * cols + new_y] != EMPTY) {
            update_boxes[num_updates++] = cells[new_x * cols + new_y];
            updating[cells[new_x * cols + new_y]] = true;
        }
        for (int i = 0; i < num_updates && can_move; i++) {
            Box *box = &boxes[update_boxes[i]];
            for (int cell = 0; cell < width; cell++) {
                int touching = cells[(box->x[cell] + dx) * cols + box->y[cell] + dy];
                if (touching == WALL) {
                    can_move = false;
                } else if (touching != EMPTY && !updating[touching]) {
                    updating[touching] = true;
                    update_boxes[num_updates++] = touching;
                }
            }
        }
        for (int i = 0; i < num_updates; i++) updating[update_boxes[i]] = false;
        if (!can_move) continue;

        for (int i = 0; i < num_updates; i++) {
            Box *box = &boxes[update_boxes[i]];
            for (int cell = 0; cell < width; cell++) cells[box->x[cell] * cols + box->y[cell]] = EMPTY;
        }
        for (int i = 0; i < num_updates; i++) {
            Box *box = &boxes[update_boxes[i]];
            for (int cell = 0; cell < width; cell++) {
                box->x[cell] += dx;
                box->y[cell] += dy;
                cells[box->x[cell] * cols + box->y[cell]] = update_boxes[i];
            }
        }
        curr_x = new_x;
        curr_y = new_y;
    }

    ll res = 0;
    for (int i = 0; i < num_boxes; i++) res += boxes[i].x[0] * 100 + boxes[i].y[0];
    free(cells);
    free(boxes);
    free(update_boxes);
    free(updating);
    return res;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int rows = 0;
    while (file_content[rows][0] != '\0') rows++;

    size_t total = 1;
    for (int i = rows + 1; i < num_lines; i++) total += strlen(file_content[i]);
    char *movements = calloc(total, sizeof(char));
    for (int i = rows + 1; i < num_lines; i++) strcat(movements, file_content[i]);

    printf("Part 1 res: %lld\n", simulate(file_content, rows, movements, 1));
    printf("Part 2 res: %lld\n", simulate(file_content, rows, movements, 2));
    return 0;
}
