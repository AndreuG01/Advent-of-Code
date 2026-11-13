#include <ctype.h>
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

static int *numbers;

// Returns the position after the node, and fills its metadata sum and value
static int read_node(int pos, int *metadata_sum, int *value) {
    int num_children = numbers[pos];
    int num_metadata = numbers[pos + 1];
    pos += 2;

    *metadata_sum = 0;
    *value = 0;
    int *child_values = malloc((num_children + 1) * sizeof(int));
    for (int i = 0; i < num_children; i++) {
        int child_sum;
        pos = read_node(pos, &child_sum, &child_values[i]);
        *metadata_sum += child_sum;
    }

    for (int i = 0; i < num_metadata; i++) {
        int m = numbers[pos + i];
        *metadata_sum += m;
        if (num_children == 0) {
            *value += m;
        } else if (1 <= m && m <= num_children) {
            // Metadata entries are 1-based indexes; the ones out of range count as 0
            *value += child_values[m - 1];
        }
    }
    free(child_values);

    return pos + num_metadata;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    numbers = malloc((strlen(file_content) + 1) * sizeof(int));
    int count = 0;
    for (char *text = strtok(file_content, " "); text != NULL; text = strtok(NULL, " ")) {
        numbers[count++] = atoi(text);
    }

    read_node(0, &part_1_res, &part_2_res);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
