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

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int i = 0; i < num_lines; i++) {
        int game_id = atoi(lines[i] + strlen("Game "));
        char *sets = strchr(lines[i], ':') + 1;

        int red = 0, green = 0, blue = 0;
        bool valid = true;
        int num_balls, used;
        char color[16];
        while (sscanf(sets, "%d %15[a-z]%n", &num_balls, color, &used) == 2) {
            sets += used;
            if (*sets) sets++; // The ; or the , after the colour

            if (strcmp(color, "red") == 0) {
                if (num_balls > red) red = num_balls;
                if (num_balls > 12) valid = false;
            } else if (strcmp(color, "green") == 0) {
                if (num_balls > green) green = num_balls;
                if (num_balls > 13) valid = false;
            } else {
                if (num_balls > blue) blue = num_balls;
                if (num_balls > 14) valid = false;
            }
        }

        if (valid) part_1_res += game_id;
        part_2_res += blue * green * red;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
