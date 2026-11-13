#include <ctype.h>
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

static int distance(int q, int r) {
    return (abs(q) + abs(r) + abs(q + r)) / 2;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_2_res = 0;

    // Axial coordinates for a hex grid
    int q = 0;
    int r = 0;
    for (char *step = strtok(file_content, ","); step != NULL; step = strtok(NULL, ",")) {
        if (strcmp(step, "n") == 0) r -= 1;
        else if (strcmp(step, "ne") == 0) q += 1, r -= 1;
        else if (strcmp(step, "se") == 0) q += 1;
        else if (strcmp(step, "s") == 0) r += 1;
        else if (strcmp(step, "sw") == 0) q -= 1, r += 1;
        else q -= 1; // nw
        if (distance(q, r) > part_2_res) part_2_res = distance(q, r);
    }

    int part_1_res = distance(q, r);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
