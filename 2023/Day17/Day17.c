#include <ctype.h>
#include <limits.h>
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

typedef struct {
    int heat, row, col, vertical;
} State;

// Binary heap with the lowest heat on top
typedef struct {
    State *items;
    int length, capacity;
} Queue;

static void push(Queue *queue, State state) {
    if (queue->length == queue->capacity) {
        queue->capacity = queue->capacity ? queue->capacity * 2 : 1024;
        queue->items = realloc(queue->items, queue->capacity * sizeof(State));
    }
    int pos = queue->length++;
    while (pos > 0 && queue->items[(pos - 1) / 2].heat > state.heat) {
        queue->items[pos] = queue->items[(pos - 1) / 2];
        pos = (pos - 1) / 2;
    }
    queue->items[pos] = state;
}

static State pop(Queue *queue) {
    State top = queue->items[0];
    State last = queue->items[--queue->length];
    int pos = 0;
    while (pos * 2 + 1 < queue->length) {
        int child = pos * 2 + 1;
        if (child + 1 < queue->length && queue->items[child + 1].heat < queue->items[child].heat) child++;
        if (queue->items[child].heat >= last.heat) break;
        queue->items[pos] = queue->items[child];
        pos = child;
    }
    queue->items[pos] = last;
    return top;
}

// Dijkstra. After each move the crucible must turn, so the state only needs
// the position and whether the last move was horizontal or vertical
static int least_heat_loss(char **grid, int num_rows, int num_cols, int min_straight, int max_straight) {
    Queue queue = {0};
    push(&queue, (State){0, 0, 0, 0});
    push(&queue, (State){0, 0, 0, 1});
    int *best = malloc(num_rows * num_cols * 2 * sizeof(int));
    for (int i = 0; i < num_rows * num_cols * 2; i++) best[i] = INT_MAX;

    int res = -1;
    while (queue.length > 0) {
        State curr = pop(&queue);
        if (curr.row == num_rows - 1 && curr.col == num_cols - 1) {
            res = curr.heat;
            break;
        }
        int key = (curr.row * num_cols + curr.col) * 2 + curr.vertical;
        if (best[key] <= curr.heat) continue;
        best[key] = curr.heat;

        // Turn and go straight for every allowed distance, on both sides
        for (int sign = -1; sign <= 1; sign += 2) {
            int new_heat = curr.heat;
            for (int steps = 1; steps <= max_straight; steps++) {
                int new_row = curr.row + (curr.vertical ? 0 : sign * steps);
                int new_col = curr.col + (curr.vertical ? sign * steps : 0);
                if (new_row < 0 || new_row >= num_rows || new_col < 0 || new_col >= num_cols) break;
                new_heat += grid[new_row][new_col] - '0';
                if (steps >= min_straight) push(&queue, (State){new_heat, new_row, new_col, 1 - curr.vertical});
            }
        }
    }
    free(best);
    free(queue.items);
    return res;
}

int main(int argc, char **argv) {
    int num_rows;
    char **grid = split_lines(read_file(argv[1]), &num_rows);
    int num_cols = strlen(grid[0]);

    printf("Part 1 res: %d\n", least_heat_loss(grid, num_rows, num_cols, 1, 3));
    printf("Part 2 res: %d\n", least_heat_loss(grid, num_rows, num_cols, 4, 10));
    return 0;
}
