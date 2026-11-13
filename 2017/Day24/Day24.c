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

static int (*components)[2];
static bool *used;
static int component_count;
static int part_1_res = 0;
static int part_2_res = 0;
static int longest = 0;

static void build(int port, int length, int strength) {
    if (strength > part_1_res) part_1_res = strength;
    if (length > longest || (length == longest && strength > part_2_res)) {
        longest = length;
        part_2_res = strength;
    }

    for (int i = 0; i < component_count; i++) {
        int a = components[i][0];
        int b = components[i][1];
        if (used[i] || (port != a && port != b)) continue;
        used[i] = true;
        build(port == a ? b : a, length + 1, strength + a + b);
        used[i] = false;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    char **lines = split_lines(file_content, &component_count);
    components = malloc(component_count * sizeof(*components));
    used = calloc(component_count, sizeof(bool));
    for (int i = 0; i < component_count; i++) {
        sscanf(lines[i], "%d/%d", &components[i][0], &components[i][1]);
    }

    build(0, 0, 0);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
