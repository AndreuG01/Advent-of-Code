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

// The elves stop spreading long before leaving this grid, with the input in the middle of it
#define SIZE 1024
#define OFFSET 400

typedef struct {
    int row, column;
} Elf;

// N, S, W, E, each with the three positions it needs free
static const Elf DIRECTIONS[4][3] = {
    {{-1, -1}, {-1, 0}, {-1, 1}},
    {{1, -1}, {1, 0}, {1, 1}},
    {{-1, -1}, {0, -1}, {1, -1}},
    {{-1, 1}, {0, 1}, {1, 1}},
};
static const Elf AROUND[8] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

static bool occupied[SIZE][SIZE];
static int proposals[SIZE][SIZE];  // how many elves want to go to each position
static Elf *elves;
static Elf *targets;
static int num_elves = 0;

static bool any_elf(Elf elf, const Elf *positions, int count) {
    for (int i = 0; i < count; i++) {
        if (occupied[elf.row + positions[i].row][elf.column + positions[i].column]) return true;
    }
    return false;
}

// Plays one round. Returns if any elf moved.
static bool play_round(int round_num) {
    for (int e = 0; e < num_elves; e++) {
        Elf elf = elves[e];
        targets[e].row = -1;
        if (!any_elf(elf, AROUND, 8)) continue;

        for (int k = 0; k < 4; k++) {
            const Elf *direction = DIRECTIONS[(round_num + k) % 4];
            if (!any_elf(elf, direction, 3)) {
                targets[e] = (Elf){elf.row + direction[1].row, elf.column + direction[1].column};
                proposals[targets[e].row][targets[e].column]++;
                break;
            }
        }
    }

    bool moved = false;
    for (int e = 0; e < num_elves; e++) {
        if (targets[e].row >= 0 && proposals[targets[e].row][targets[e].column] == 1) {
            occupied[elves[e].row][elves[e].column] = false;
            occupied[targets[e].row][targets[e].column] = true;
            moved = true;
        }
    }
    for (int e = 0; e < num_elves; e++) {
        if (targets[e].row < 0) continue;
        Elf target = targets[e];
        if (proposals[target.row][target.column] == 1) elves[e] = target;
    }
    for (int e = 0; e < num_elves; e++) {
        if (targets[e].row >= 0) proposals[targets[e].row][targets[e].column] = 0;
    }
    return moved;
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    int capacity = 0;
    for (int i = 0; i < count; i++) capacity += strlen(lines[i]);
    elves = malloc(capacity * sizeof(Elf));
    targets = malloc(capacity * sizeof(Elf));
    for (int row = 0; row < count; row++) {
        for (int column = 0; lines[row][column]; column++) {
            if (lines[row][column] == '#') {
                elves[num_elves++] = (Elf){row + OFFSET, column + OFFSET};
                occupied[row + OFFSET][column + OFFSET] = true;
            }
        }
    }

    int part_1_res = 0;
    int round_num = 0;
    while (play_round(round_num)) {
        round_num++;
        if (round_num == 10) {
            int min_row = SIZE, max_row = 0, min_column = SIZE, max_column = 0;
            for (int e = 0; e < num_elves; e++) {
                if (elves[e].row < min_row) min_row = elves[e].row;
                if (elves[e].row > max_row) max_row = elves[e].row;
                if (elves[e].column < min_column) min_column = elves[e].column;
                if (elves[e].column > max_column) max_column = elves[e].column;
            }
            part_1_res = (max_row - min_row + 1) * (max_column - min_column + 1) - num_elves;
        }
    }

    int part_2_res = round_num + 1;

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
