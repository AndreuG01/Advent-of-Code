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

#define MAX_JUNCTIONS 64

typedef struct {
    int row, col;
} Pos;

typedef struct {
    int junction, length;
} Edge;

typedef struct {
    Edge edges[MAX_JUNCTIONS][4];
    int num_edges[MAX_JUNCTIONS];
} Graph;

static char **grid;
static int num_rows, num_cols;
static const Pos all_directions[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

// Writes the neighbours of a position and returns how many there are
static int neighbours(Pos pos, bool use_slopes, Pos *res) {
    Pos directions[4];
    int num_directions = 1;
    char tile = use_slopes ? grid[pos.row][pos.col] : '.';
    switch (tile) {
        case '^': directions[0] = (Pos){-1, 0}; break;
        case 'v': directions[0] = (Pos){1, 0}; break;
        case '<': directions[0] = (Pos){0, -1}; break;
        case '>': directions[0] = (Pos){0, 1}; break;
        default:
            memcpy(directions, all_directions, sizeof(directions));
            num_directions = 4;
    }

    int length = 0;
    for (int i = 0; i < num_directions; i++) {
        int new_row = pos.row + directions[i].row;
        int new_col = pos.col + directions[i].col;
        if (0 <= new_row && new_row < num_rows && 0 <= new_col && new_col < num_cols && grid[new_row][new_col] != '#') {
            res[length++] = (Pos){new_row, new_col};
        }
    }
    return length;
}

// The map is made of long corridors: keep only the junctions and the length of the
// corridors between them. The start is junction 0 and the end is junction 1
static void build_graph(Graph *graph, Pos start, Pos end, bool use_slopes) {
    Pos junctions[MAX_JUNCTIONS] = {start, end};
    int num_junctions = 2;
    int *ids = malloc(num_rows * num_cols * sizeof(int));
    for (int i = 0; i < num_rows * num_cols; i++) ids[i] = -1;

    Pos options[4];
    for (int row = 0; row < num_rows; row++) {
        for (int col = 0; col < num_cols; col++) {
            if (grid[row][col] != '#' && neighbours((Pos){row, col}, false, options) > 2) {
                junctions[num_junctions++] = (Pos){row, col};
            }
        }
    }
    for (int i = 0; i < num_junctions; i++) ids[junctions[i].row * num_cols + junctions[i].col] = i;

    memset(graph->num_edges, 0, sizeof(graph->num_edges));
    for (int i = 0; i < num_junctions; i++) {
        Pos firsts[4];
        int num_firsts = neighbours(junctions[i], use_slopes, firsts);
        for (int j = 0; j < num_firsts; j++) {
            Pos previous = junctions[i];
            Pos pos = firsts[j];
            int length = 1;
            bool blocked = false;
            while (ids[pos.row * num_cols + pos.col] < 0) {
                int num_options = neighbours(pos, use_slopes, options);
                Pos next = {-1, -1};
                for (int k = num_options - 1; k >= 0; k--) {
                    if (options[k].row != previous.row || options[k].col != previous.col) next = options[k];
                }
                if (next.row < 0) {
                    blocked = true; // A slope going against us
                    break;
                }
                previous = pos;
                pos = next;
                length++;
            }
            if (!blocked) {
                graph->edges[i][graph->num_edges[i]++] = (Edge){ids[pos.row * num_cols + pos.col], length};
            }
        }
    }
    free(ids);
}

// Returns -1 when the end can't be reached from pos
static int search(const Graph *graph, int pos, bool *visited) {
    if (pos == 1) return 0;
    int best = -1;
    visited[pos] = true;
    for (int i = 0; i < graph->num_edges[pos]; i++) {
        Edge edge = graph->edges[pos][i];
        if (!visited[edge.junction]) {
            int res = search(graph, edge.junction, visited);
            if (res >= 0 && res + edge.length > best) best = res + edge.length;
        }
    }
    visited[pos] = false;
    return best;
}

static int longest_hike(Pos start, Pos end, bool use_slopes) {
    static Graph graph;
    bool visited[MAX_JUNCTIONS] = {false};
    build_graph(&graph, start, end, use_slopes);
    return search(&graph, 0, visited);
}

int main(int argc, char **argv) {
    grid = split_lines(read_file(argv[1]), &num_rows);
    num_cols = strlen(grid[0]);

    int last = num_rows - 1;
    Pos start = {0, strchr(grid[0], '.') - grid[0]};
    Pos end = {last, strchr(grid[last], '.') - grid[last]};

    printf("Part 1 res: %d\n", longest_hike(start, end, true));
    printf("Part 2 res: %d\n", longest_hike(start, end, false));
    return 0;
}
