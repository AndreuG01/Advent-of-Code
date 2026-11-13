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

typedef struct {
    int risk, row, column;
} State;

// A binary heap of the states, with the lowest risk on top
static State *queue;
static int queue_size, queue_capacity;

static void push(State state) {
    if (queue_size == queue_capacity) {
        queue_capacity = queue_capacity == 0 ? 1024 : queue_capacity * 2;
        queue = realloc(queue, queue_capacity * sizeof(State));
    }
    int i = queue_size++;
    while (i > 0 && queue[(i - 1) / 2].risk > state.risk) {
        queue[i] = queue[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    queue[i] = state;
}

static State pop(void) {
    State top = queue[0];
    State last = queue[--queue_size];
    int i = 0;
    while (2 * i + 1 < queue_size) {
        int child = 2 * i + 1;
        if (child + 1 < queue_size && queue[child + 1].risk < queue[child].risk) child++;
        if (queue[child].risk >= last.risk) break;
        queue[i] = queue[child];
        i = child;
    }
    queue[i] = last;
    return top;
}

static int lowest_risk(const int *risk_matrix, int num_rows, int num_columns) {
    // Dijkstra: always continue from the cheapest point reached so far
    static const int STEPS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int *best_risk = malloc((size_t)num_rows * num_columns * sizeof(int));
    for (int i = 0; i < num_rows * num_columns; i++) best_risk[i] = -1;
    best_risk[0] = 0;
    queue_size = 0;
    push((State){0, 0, 0});
    int result = -1;
    while (queue_size > 0) {
        State current = pop();
        if (current.row == num_rows - 1 && current.column == num_columns - 1) {
            result = current.risk;
            break;
        }
        if (current.risk > best_risk[current.row * num_columns + current.column]) continue;
        for (int step = 0; step < 4; step++) {
            int i = current.row + STEPS[step][0];
            int j = current.column + STEPS[step][1];
            if (i >= 0 && i < num_rows && j >= 0 && j < num_columns) {
                int new_risk = current.risk + risk_matrix[i * num_columns + j];
                if (best_risk[i * num_columns + j] == -1 || new_risk < best_risk[i * num_columns + j]) {
                    best_risk[i * num_columns + j] = new_risk;
                    push((State){new_risk, i, j});
                }
            }
        }
    }
    free(best_risk);
    return result;
}

int main(int argc, char **argv) {
    int num_rows;
    char **file_content = read_lines(argv[1], &num_rows);
    int num_columns = strlen(file_content[0]);

    int *risk_matrix = malloc((size_t)num_rows * num_columns * sizeof(int));
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_columns; j++) risk_matrix[i * num_columns + j] = file_content[i][j] - '0';
    }

    // The real cave is the map repeated 5 times in each direction, with risks going up by one each time
    int full_rows = num_rows * 5;
    int full_columns = num_columns * 5;
    int *full_matrix = malloc((size_t)full_rows * full_columns * sizeof(int));
    for (int i = 0; i < full_rows; i++) {
        for (int j = 0; j < full_columns; j++) {
            int risk = risk_matrix[i % num_rows * num_columns + j % num_columns];
            full_matrix[i * full_columns + j] = (risk + i / num_rows + j / num_columns - 1) % 9 + 1;
        }
    }

    int part_1_res = lowest_risk(risk_matrix, num_rows, num_columns);
    int part_2_res = lowest_risk(full_matrix, full_rows, full_columns);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
