#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_input(const char *path) {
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
    while (size > 0 && isspace((unsigned char)content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

static char **split_lines(char *content, int *count) {
    char **lines = NULL;
    *count = 0;
    for (char *line = strtok(content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        lines = realloc(lines, (*count + 1) * sizeof(char *));
        lines[(*count)++] = line;
    }
    return lines;
}

#define MAX_PROGRAMS 4096
#define MAX_PIPES 16

static int pipes[MAX_PROGRAMS][MAX_PIPES];
static int pipe_count[MAX_PROGRAMS];
static bool exists[MAX_PROGRAMS];

// Marks the group of start in group, and returns its size
static int find_group(int start, bool *group) {
    int size = 1;
    int pending[MAX_PROGRAMS];
    int pending_count = 1;
    pending[0] = start;
    group[start] = true;
    while (pending_count > 0) {
        int current = pending[--pending_count];
        for (int i = 0; i < pipe_count[current]; i++) {
            int other = pipes[current][i];
            if (!group[other]) {
                group[other] = true;
                pending[pending_count++] = other;
                size++;
            }
        }
    }
    return size;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int line_count;
    char **lines = split_lines(file_content, &line_count);
    for (int i = 0; i < line_count; i++) {
        // e.g. "2 <-> 0, 3, 4"
        int program = atoi(strtok(lines[i], " "));
        exists[program] = true;
        strtok(NULL, " "); // the arrow
        for (char *other = strtok(NULL, ", "); other != NULL; other = strtok(NULL, ", ")) {
            pipes[program][pipe_count[program]++] = atoi(other);
        }
    }

    static bool group[MAX_PROGRAMS];
    int part_1_res = find_group(0, group);

    // Groups don't overlap, so one array can collect all of them
    int part_2_res = 0;
    memset(group, 0, sizeof(group));
    for (int program = 0; program < MAX_PROGRAMS; program++) {
        if (exists[program] && !group[program]) {
            find_group(program, group);
            part_2_res++;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
