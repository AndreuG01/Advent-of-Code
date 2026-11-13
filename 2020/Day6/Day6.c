#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The whole file, without the whitespace at the end
static char *read_file(const char *path) {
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
    while (size > 0 && isspace((unsigned char) content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

// Cuts the text at every empty line and returns the blocks
static char **split_blocks(char *text, int *count) {
    int capacity = 1;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) capacity++;
    char **blocks = malloc(capacity * sizeof(char *));
    *count = 0;
    blocks[(*count)++] = text;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) {
        c[0] = '\0';
        blocks[(*count)++] = c + 2;
    }
    return blocks;
}

// Cuts the text at every newline and returns the lines
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*count)++] = c + 1;
        }
    }
    return lines;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int num_groups;
    char **groups = split_blocks(file_content, &num_groups);
    for (int i = 0; i < num_groups; i++) {
        // One bit per question
        unsigned int anyone = 0;
        unsigned int everyone = ~0u;

        int num_people;
        char **people = split_lines(groups[i], &num_people);
        for (int j = 0; j < num_people; j++) {
            unsigned int answers = 0;
            for (char *c = people[j]; *c; c++) {
                answers |= 1u << (*c - 'a');
            }
            anyone |= answers;
            everyone &= answers;
        }
        part_1_res += __builtin_popcount(anyone);
        part_2_res += __builtin_popcount(everyone);
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
