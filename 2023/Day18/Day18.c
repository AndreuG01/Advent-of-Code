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
    char direction;
    long long meters;
} Step;

// Shoelace formula for the area inside the path, and Pick's theorem to add the
// outer half of the trench
static long long lagoon_size(const Step *plan, int length) {
    long long row = 0, col = 0, area = 0, perimeter = 0;
    for (int i = 0; i < length; i++) {
        int row_dir = -1, col_dir = 0;
        if (plan[i].direction == 'R') { row_dir = 0; col_dir = 1; }
        if (plan[i].direction == 'D') { row_dir = 1; col_dir = 0; }
        if (plan[i].direction == 'L') { row_dir = 0; col_dir = -1; }
        long long new_row = row + row_dir * plan[i].meters;
        long long new_col = col + col_dir * plan[i].meters;
        area += row * new_col - new_row * col;
        perimeter += plan[i].meters;
        row = new_row;
        col = new_col;
    }
    if (area < 0) area = -area;
    return area / 2 + perimeter / 2 + 1;
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    Step *plan = malloc(num_lines * sizeof(Step));
    Step *hex_plan = malloc(num_lines * sizeof(Step));
    for (int i = 0; i < num_lines; i++) {
        char color[16];
        sscanf(lines[i], "%c %lld %15s", &plan[i].direction, &plan[i].meters, color);

        // Part 2: (#70c710) means 0x70c71 meters in direction 0
        hex_plan[i].direction = "RDLU"[color[7] - '0'];
        color[7] = '\0';
        hex_plan[i].meters = strtoll(color + 2, NULL, 16);
    }

    printf("Part 1 res: %lld\n", lagoon_size(plan, num_lines));
    printf("Part 2 res: %lld\n", lagoon_size(hex_plan, num_lines));
    return 0;
}
