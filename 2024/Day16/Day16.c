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

#include <limits.h>

typedef struct {
    int score, x, y, direction;
} State;

#define INF INT_MAX

static int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
static char **file_content;
static int num_rows, num_cols;

// A binary heap ordered by score
static State *heap;
static int heap_size;

static void heap_push(State state) {
    int i = heap_size++;
    while (i > 0 && heap[(i - 1) / 2].score > state.score) {
        heap[i] = heap[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap[i] = state;
}

static State heap_pop(void) {
    State top = heap[0];
    State last = heap[--heap_size];
    int i = 0;
    while (true) {
        int child = 2 * i + 1;
        if (child >= heap_size) break;
        if (child + 1 < heap_size && heap[child + 1].score < heap[child].score) child++;
        if (heap[child].score >= last.score) break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return top;
}

static int state_id(int x, int y, int direction) {
    return (x * num_cols + y) * 4 + direction;
}

// Cheapest cost of every (tile, facing) state from the sources. When searching
// backwards from E, moves go against the facing direction.
static int *state_costs(const State *sources, int num_sources, bool backwards) {
    int states = num_rows * num_cols * 4;
    int *costs = malloc(sizeof(int) * states);
    for (int i = 0; i < states; i++) costs[i] = INF;
    heap_size = 0;
    for (int i = 0; i < num_sources; i++) heap_push(sources[i]);
    while (heap_size > 0) {
        State curr = heap_pop();
        int id = state_id(curr.x, curr.y, curr.direction);
        if (costs[id] != INF) continue;
        costs[id] = curr.score;

        // Moving one step, or turning 90 degrees on the spot
        int step = backwards ? -1 : 1;
        int nx = curr.x + step * directions[curr.direction][0], ny = curr.y + step * directions[curr.direction][1];
        if (file_content[nx][ny] != '#') heap_push((State){curr.score + 1, nx, ny, curr.direction});
        heap_push((State){curr.score + 1000, curr.x, curr.y, (curr.direction + 1) % 4});
        heap_push((State){curr.score + 1000, curr.x, curr.y, (curr.direction + 3) % 4});
    }
    return costs;
}

int main(int argc, char **argv) {
    file_content = read_lines(argv[1], &num_rows);
    num_cols = strlen(file_content[0]);
    // Every state is expanded once and pushes three more
    heap = malloc(sizeof(State) * (num_rows * num_cols * 12 + 8));

    int start_x = 0, start_y = 0, end_x = 0, end_y = 0;
    for (int x = 0; x < num_rows; x++) {
        for (int y = 0; y < num_cols; y++) {
            if (file_content[x][y] == 'E') {
                end_x = x;
                end_y = y;
            } else if (file_content[x][y] == 'S') {
                start_x = x;
                start_y = y;
            }
        }
    }

    State start = {0, start_x, start_y, 0};
    int *from_start = state_costs(&start, 1, false);
    State ends[4];
    for (int direction = 0; direction < 4; direction++) ends[direction] = (State){0, end_x, end_y, direction};
    int *from_end = state_costs(ends, 4, true);

    int best_score = INF;
    for (int direction = 0; direction < 4; direction++) {
        int score = from_start[state_id(end_x, end_y, direction)];
        if (score < best_score) best_score = score;
    }
    printf("Part 1 res: %d\n", best_score);

    // A state is on a best path when the cheapest way from S to it plus the
    // cheapest way from it to E adds up to the best score
    int part_2_res = 0;
    for (int x = 0; x < num_rows; x++) {
        for (int y = 0; y < num_cols; y++) {
            bool on_best_path = false;
            for (int direction = 0; direction < 4; direction++) {
                int id = state_id(x, y, direction);
                if (from_start[id] != INF && from_end[id] != INF && from_start[id] + from_end[id] == best_score) on_best_path = true;
            }
            if (on_best_path) part_2_res++;
        }
    }
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
