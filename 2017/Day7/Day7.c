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

#define MAX_CHILDREN 16

typedef struct {
    char *name;
    int weight;
    char *child_names[MAX_CHILDREN];
    int children[MAX_CHILDREN];
    int child_count;
    bool held;
} Program;

static Program *programs;
static int program_count;

static int find_program(const char *name) {
    for (int i = 0; i < program_count; i++) {
        if (strcmp(programs[i].name, name) == 0) return i;
    }
    return -1;
}

static int tower_weight(int program) {
    int total = programs[program].weight;
    for (int i = 0; i < programs[program].child_count; i++) {
        total += tower_weight(programs[program].children[i]);
    }
    return total;
}

static int fixed_weight(int program, int target) {
    int count = programs[program].child_count;
    int towers[MAX_CHILDREN];
    for (int i = 0; i < count; i++) towers[i] = tower_weight(programs[program].children[i]);

    // The odd tower out is the only one with a weight nobody else has
    for (int i = 0; i < count; i++) {
        int same = 0;
        for (int j = 0; j < count; j++) {
            if (towers[j] == towers[i]) same++;
        }
        if (same == 1 && count > 2) {
            for (int j = 0; j < count; j++) {
                if (towers[j] != towers[i]) return fixed_weight(programs[program].children[i], towers[j]);
            }
        }
    }
    // The disc above is balanced, so this program is the wrong one
    return programs[program].weight + target - tower_weight(program);
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    char **lines = split_lines(file_content, &program_count);
    programs = calloc(program_count, sizeof(Program));
    for (int i = 0; i < program_count; i++) {
        // e.g. "fwft (72) -> ktlj, cntj, xhth"
        programs[i].name = strtok(lines[i], " ");
        programs[i].weight = atoi(strtok(NULL, " ") + 1);
        strtok(NULL, " "); // the arrow
        for (char *child = strtok(NULL, ", "); child != NULL; child = strtok(NULL, ", ")) {
            programs[i].child_names[programs[i].child_count++] = child;
        }
    }

    for (int i = 0; i < program_count; i++) {
        for (int j = 0; j < programs[i].child_count; j++) {
            programs[i].children[j] = find_program(programs[i].child_names[j]);
            programs[programs[i].children[j]].held = true;
        }
    }

    // The bottom program is the only one nobody holds
    int bottom = 0;
    while (programs[bottom].held) bottom++;

    int part_2_res = fixed_weight(bottom, tower_weight(bottom));

    printf("Part 1 res: %s\n", programs[bottom].name);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
