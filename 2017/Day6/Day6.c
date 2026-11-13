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

#define MAX_BANKS 32

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int banks[MAX_BANKS];
    int size = 0;
    for (char *word = strtok(file_content, " \t"); word != NULL; word = strtok(NULL, " \t")) {
        banks[size++] = atoi(word);
    }

    int part_1_res = 0;
    int part_2_res = 0;

    // seen[cycle] = configuration of that cycle
    int (*seen)[MAX_BANKS] = NULL;
    while (1) {
        int first_seen = -1;
        for (int cycle = 0; cycle < part_1_res && first_seen < 0; cycle++) {
            if (memcmp(seen[cycle], banks, size * sizeof(int)) == 0) first_seen = cycle;
        }
        if (first_seen >= 0) {
            part_2_res = part_1_res - first_seen;
            break;
        }
        seen = realloc(seen, (part_1_res + 1) * sizeof(*seen));
        memcpy(seen[part_1_res], banks, size * sizeof(int));

        int position = 0;
        for (int i = 0; i < size; i++) {
            if (banks[i] > banks[position]) position = i; // strict: the lowest bank wins ties
        }
        int blocks = banks[position];
        banks[position] = 0;
        for (int i = 0; i < blocks; i++) {
            position = (position + 1) % size;
            banks[position]++;
        }
        part_1_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
