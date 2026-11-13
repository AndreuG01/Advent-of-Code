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

int main(int argc, char **argv) {
    int steps = atoi(read_input(argv[1]));

    int part_2_res = 0;

    int buffer[2018] = {0};
    int size = 1;
    int position = 0;
    for (int value = 1; value < 2018; value++) {
        position = (position + steps) % size + 1;
        memmove(&buffer[position + 1], &buffer[position], (size - position) * sizeof(int));
        buffer[position] = value;
        size++;
    }

    int part_1_res = buffer[(position + 1) % size];

    // Part 2: 0 never moves from the front, so only inserts at position 1 matter
    // and the buffer itself is not needed
    position = 0;
    for (int value = 1; value <= 50000000; value++) {
        position = (position + steps) % value + 1;
        if (position == 1) part_2_res = value;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
