#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **read_lines(const char *path, int *num_lines) {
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
    while (size > 0 && content[size - 1] == '\n') size--;
    content[size] = '\0';

    int capacity = 1;
    for (long i = 0; i < size; i++) {
        if (content[i] == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = content;
    while (1) {
        lines[(*num_lines)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

static int count_lit(const char *image, int size) {
    int count = 0;
    for (int i = 0; i < size; i++) count += image[i];
    return count;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    // The algorithm can be split over several lines, up to the first empty line
    char algorithm[1024] = "";
    int separator = 0;
    while (file_content[separator][0] != '\0') strcat(algorithm, file_content[separator++]);

    int rows = num_lines - separator - 1;
    int columns = strlen(file_content[separator + 1]);
    char *image = malloc((size_t)rows * columns);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) image[i * columns + j] = file_content[separator + 1 + i][j] == '#';
    }

    // The infinite outside is all the same pixel, but it can change on every step
    int outside = 0;

    int part_1_res = 0;
    for (int step = 0; step < 50; step++) {
        int new_columns = columns + 2;
        char *enhanced = malloc((size_t)(rows + 2) * new_columns);
        for (int i = 0; i < rows + 2; i++) {
            for (int j = 0; j < new_columns; j++) {
                int index = 0;
                for (int row = i - 2; row <= i; row++) {
                    for (int column = j - 2; column <= j; column++) {
                        int inside = row >= 0 && row < rows && column >= 0 && column < columns;
                        index = index * 2 + (inside ? image[row * columns + column] : outside);
                    }
                }
                enhanced[i * new_columns + j] = algorithm[index] == '#';
            }
        }
        outside = algorithm[outside ? 511 : 0] == '#';
        free(image);
        image = enhanced;
        rows += 2;
        columns = new_columns;
        if (step == 1) part_1_res = count_lit(image, rows * columns);
    }

    int part_2_res = count_lit(image, rows * columns);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
