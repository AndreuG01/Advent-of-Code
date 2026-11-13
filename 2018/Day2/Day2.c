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

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

static void common_letters(const char *a, const char *b, char *common) {
    int length = 0;
    for (int i = 0; a[i] && b[i]; i++) {
        if (a[i] == b[i]) common[length++] = a[i];
    }
    common[length] = '\0';
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    char *part_2_res = "0";

    int num_ids;
    char **box_ids = split_lines(file_content, &num_ids);

    int twos = 0;
    int threes = 0;
    for (int i = 0; i < num_ids; i++) {
        int counts[256] = {0};
        for (char *letter = box_ids[i]; *letter; letter++) counts[(unsigned char)*letter]++;
        bool has_two = false;
        bool has_three = false;
        for (int c = 0; c < 256; c++) {
            has_two = has_two || counts[c] == 2;
            has_three = has_three || counts[c] == 3;
        }
        twos += has_two;
        threes += has_three;
    }
    part_1_res = twos * threes;

    // Two ids that differ in exactly one position
    char *common = malloc(strlen(box_ids[0]) + 1024);
    bool found = false;
    for (int i = 0; i < num_ids && !found; i++) {
        for (int j = i + 1; j < num_ids && !found; j++) {
            common_letters(box_ids[i], box_ids[j], common);
            if (strlen(common) == strlen(box_ids[i]) - 1) {
                part_2_res = common;
                found = true;
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
