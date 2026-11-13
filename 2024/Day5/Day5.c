#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

// Page numbers have two digits, so the rules fit in a table
#define MAX_PAGE 100
#define MAX_LINE 64

static bool rules_after[MAX_PAGE][MAX_PAGE];
static bool rules_before[MAX_PAGE][MAX_PAGE];

static int part_2(const int *line, int count) {
    int good_sorting[MAX_LINE];  // Reversed
    int sorted_count = 0;
    int queue[MAX_LINE];
    int queue_start = 0, queue_end = 0;
    int mapping[MAX_PAGE] = {0};
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            if (rules_before[line[i]][line[j]]) mapping[line[i]]++;
        }
    }
    for (int i = 0; i < count; i++) {
        if (mapping[line[i]] == 0) queue[queue_end++] = line[i];
    }
    while (queue_start < queue_end) {
        int curr = queue[queue_start++];
        good_sorting[sorted_count++] = curr;
        for (int i = 0; i < count; i++) {
            if (rules_after[curr][line[i]]) {
                mapping[line[i]]--;
                if (mapping[line[i]] == 0) queue[queue_end++] = line[i];
            }
        }
    }
    return good_sorting[sorted_count / 2];
}

static int part_1(const int *line, int count) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < i; j++) {
            if (rules_before[line[i]][line[j]]) return 0;
        }
    }
    return line[count / 2];
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int part_1_res = 0;
    int part_2_res = 0;
    bool adding_rules = true;
    for (int i = 0; i < num_lines; i++) {
        if (file_content[i][0] == '\0') {
            adding_rules = false;
        } else if (adding_rules) {
            int x, y;
            sscanf(file_content[i], "%d|%d", &x, &y);
            rules_before[x][y] = true;
            rules_after[y][x] = true;
        } else {
            int pages[MAX_LINE];
            int count = 0;
            for (char *page = strtok(file_content[i], ","); page != NULL; page = strtok(NULL, ",")) {
                pages[count++] = atoi(page);
            }
            int res = part_1(pages, count);
            part_1_res += res;
            if (res == 0) part_2_res += part_2(pages, count);
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
