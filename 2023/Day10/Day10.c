#include <ctype.h>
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
    int row, col;
} Pos;

// The (row, column) movements of each pipe. Returns how many there are
static int pipe_ends(char tile, Pos *ends) {
    switch (tile) {
        case '|': ends[0] = (Pos){-1, 0}; ends[1] = (Pos){1, 0}; return 2;
        case '-': ends[0] = (Pos){0, -1}; ends[1] = (Pos){0, 1}; return 2;
        case 'L': ends[0] = (Pos){-1, 0}; ends[1] = (Pos){0, 1}; return 2;
        case 'J': ends[0] = (Pos){-1, 0}; ends[1] = (Pos){0, -1}; return 2;
        case '7': ends[0] = (Pos){1, 0}; ends[1] = (Pos){0, -1}; return 2;
        case 'F': ends[0] = (Pos){1, 0}; ends[1] = (Pos){0, 1}; return 2;
    }
    return 0;
}

static int same(Pos a, Pos b) {
    return a.row == b.row && a.col == b.col;
}

int main(int argc, char **argv) {
    int num_rows;
    char **file_content = split_lines(read_file(argv[1]), &num_rows);
    int num_cols = strlen(file_content[0]);

    Pos start = {0, 0};
    for (int i = 0; i < num_rows; i++) {
        char *found = strchr(file_content[i], 'S');
        if (found != NULL) start = (Pos){i, found - file_content[i]};
    }

    // A neighbour is part of the loop if one of its ends points back to S
    Pos direction = {0, 0};
    Pos candidates[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int i = 3; i >= 0; i--) { // Backwards, so the first match is the one that stays
        int row = start.row + candidates[i].row;
        int col = start.col + candidates[i].col;
        if (row < 0 || row >= num_rows || col < 0 || col >= num_cols) continue;
        Pos ends[2];
        int num_ends = pipe_ends(file_content[row][col], ends);
        Pos back = {-candidates[i].row, -candidates[i].col};
        for (int j = 0; j < num_ends; j++) {
            if (same(ends[j], back)) direction = candidates[i];
        }
    }

    // Walk the loop until we are back at S
    Pos *path_loop = malloc(num_rows * num_cols * sizeof(Pos));
    int length = 0;
    path_loop[length++] = start;
    Pos pos = {start.row + direction.row, start.col + direction.col};
    while (!same(pos, start)) {
        path_loop[length++] = pos;
        Pos ends[2];
        pipe_ends(file_content[pos.row][pos.col], ends);
        // Leave through the end we did not come from
        Pos came_from = {-direction.row, -direction.col};
        direction = same(ends[0], came_from) ? ends[1] : ends[0];
        pos = (Pos){pos.row + direction.row, pos.col + direction.col};
    }

    int part_1_res = length / 2;

    // Shoelace formula for the area of the loop, and Pick's theorem to go from the
    // area to the number of tiles inside it
    long long area = 0;
    for (int i = 0; i < length; i++) {
        Pos a = path_loop[i];
        Pos b = path_loop[(i + 1) % length];
        area += (long long)a.row * b.col - (long long)b.row * a.col;
    }
    if (area < 0) area = -area;
    long long part_2_res = area / 2 - length / 2 + 1;

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
