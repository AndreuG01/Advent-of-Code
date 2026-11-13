#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

// Cuts the text in place, one string per line
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*count)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

static const char *square_keypad[] = {
    "123",
    "456",
    "789",
};

static const char *diamond_keypad[] = {
    "  1  ",
    " 234 ",
    "56789",
    " ABC ",
    "  D  ",
};

static bool is_key(const char **keypad, int size, int row, int col) {
    return row >= 0 && row < size && col >= 0 && col < size && keypad[row][col] != ' ';
}

static void bathroom_code(const char **keypad, int size, char **lines, int num_lines, char *code) {
    // Both keypads start on the 5
    int row = 0, col = 0;
    for (int i = 0; i < size; i++) {
        const char *five = strchr(keypad[i], '5');
        if (five != NULL) {
            row = i;
            col = five - keypad[i];
        }
    }

    for (int i = 0; i < num_lines; i++) {
        for (char *move = lines[i]; *move; move++) {
            int new_row = row + (*move == 'D') - (*move == 'U');
            int new_col = col + (*move == 'R') - (*move == 'L');
            if (is_key(keypad, size, new_row, new_col)) {  // moves off the keypad are ignored
                row = new_row;
                col = new_col;
            }
        }
        code[i] = keypad[row][col];
    }
    code[num_lines] = '\0';
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_lines;
    char **lines = split_lines(file_content, &num_lines);

    char *part_1_res = malloc(num_lines + 1);
    char *part_2_res = malloc(num_lines + 1);

    bathroom_code(square_keypad, 3, lines, num_lines, part_1_res);
    bathroom_code(diamond_keypad, 5, lines, num_lines, part_2_res);

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
