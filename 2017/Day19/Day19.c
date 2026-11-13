#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **diagram;
static int row_count = 0;

static char tile(int row, int col) {
    if (row >= 0 && row < row_count && col >= 0 && col < (int)strlen(diagram[row])) {
        return diagram[row][col];
    }
    return ' ';
}

int main(int argc, char **argv) {
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("The file could not be found\n");
        return 1;
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    char *file_content = malloc(size + 1);
    size = fread(file_content, 1, size, file);
    fclose(file);
    file_content[size] = '\0'; // no trimming here: the spaces at the start of the first line matter

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        diagram = realloc(diagram, (row_count + 1) * sizeof(char *));
        diagram[row_count++] = line;
    }

    int part_2_res = 0;

    int row = 0;
    int col = strchr(diagram[0], '|') - diagram[0];
    int d_row = 1;
    int d_col = 0;
    char part_1_res[64] = {0};
    int letters = 0;
    while (tile(row, col) != ' ') {
        char current = tile(row, col);
        if (isalpha((unsigned char)current)) {
            part_1_res[letters++] = current;
        } else if (current == '+') {
            // Turn left or right, whichever side has a line
            int old_row = d_row;
            if (tile(row + d_col, col + d_row) != ' ') {
                d_row = d_col;
                d_col = old_row;
            } else {
                d_row = -d_col;
                d_col = -old_row;
            }
        }
        row += d_row;
        col += d_col;
        part_2_res++;
    }

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
