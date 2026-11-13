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

// The screen shows letters 4 wide and 6 tall, with 1 empty column between them
static const char *FONT[][2] = {
    {".##.#..##..######..##..#", "A"}, {"###.#..####.#..##..####.", "B"},
    {".##.#..##...#...#..#.##.", "C"}, {"#####...###.#...#...####", "E"},
    {"#####...###.#...#...#...", "F"}, {".##.#..##...#.###..#.###", "G"},
    {"#..##..######..##..##..#", "H"}, {"..##...#...#...##..#.##.", "J"},
    {"#..##.#.##..#.#.#.#.#..#", "K"}, {"#...#...#...#...#...####", "L"},
    {".##.#..##..##..##..#.##.", "O"}, {"###.#..##..####.#...#...", "P"},
    {"###.#..##..####.#.#.#..#", "R"}, {".####...#....##....####.", "S"},
    {"#..##..##..##..##..#.##.", "U"}, {"####...#..#..#..#...####", "Z"},
};

static char screen[6][40];
static int cycles = 0;
static int target_cycles = 20;
static int num_register = 1;
static int part_1_res = 0;

static void read_letters(char *letters) {
    int found = 0;
    for (int start = 0; start < 40; start += 5) {
        char shape[25];
        for (int row = 0; row < 6; row++) memcpy(shape + row * 4, &screen[row][start], 4);
        shape[24] = '\0';

        char letter = '?';
        for (size_t i = 0; i < sizeof(FONT) / sizeof(FONT[0]); i++) {
            if (strcmp(FONT[i][0], shape) == 0) letter = FONT[i][1][0];
        }
        letters[found++] = letter;
    }
    letters[found] = '\0';
}

static void tick(void) {
    cycles++;
    int row = (cycles - 1) / 40 % 6;
    int column = (cycles - 1) % 40;
    if (abs(column - num_register) <= 1) screen[row][column] = '#';
    if (cycles == target_cycles) {
        part_1_res += cycles * num_register;
        target_cycles += 40;
    }
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);
    memset(screen, '.', sizeof(screen));

    for (int i = 0; i < count; i++) {
        if (strncmp(lines[i], "addx", 4) == 0) {
            tick();
            tick();
            num_register += atoi(lines[i] + 5);
        } else {
            tick();
        }
    }

    char part_2_res[9];
    read_letters(part_2_res);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
