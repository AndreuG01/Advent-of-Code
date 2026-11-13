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
    text[size] = 0;
    fclose(file);
    return text;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long nums[2];
    int found = 0;
    for (char *pos = file_content; *pos && found < 2; pos++) {
        if (isdigit((unsigned char)*pos)) nums[found++] = strtol(pos, &pos, 10);
    }
    long row = nums[0], col = nums[1];

    // Codes fill the grid by diagonals: (row, col) is on diagonal row + col - 1,
    // and all the diagonals before it hold 1 + 2 + ... + (diagonal - 1) codes
    long diagonal = row + col - 1;
    long position = diagonal * (diagonal - 1) / 2 + col;

    long code = 20151125;
    for (long i = 0; i < position - 1; i++) code = code * 252533 % 33554393;

    printf("Part 1 res: %ld\n", code);
    printf("Part 2 res: %d\n", 0);
    return 0;
}
