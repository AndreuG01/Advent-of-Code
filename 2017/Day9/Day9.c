#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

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
    char *file_content = read_input(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int depth = 0;
    bool in_garbage = false;
    for (int i = 0; file_content[i] != '\0'; i++) {
        char c = file_content[i];
        if (in_garbage) {
            if (c == '!') i++; // skip the canceled character
            else if (c == '>') in_garbage = false;
            else part_2_res++;
        } else if (c == '<') {
            in_garbage = true;
        } else if (c == '{') {
            depth++;
            part_1_res += depth;
        } else if (c == '}') {
            depth--;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
