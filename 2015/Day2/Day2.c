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

static int min3(int a, int b, int c) {
    int res = a < b ? a : b;
    return res < c ? res : c;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (char *elem = strtok(file_content, "\n"); elem != NULL; elem = strtok(NULL, "\n")) {
        int l, w, h;
        if (sscanf(elem, "%dx%dx%d", &l, &w, &h) != 3) {
            fprintf(stderr, "Invalid line: %s\n", elem);
            return 1;
        }

        int a_side_1 = l * w;
        int a_side_2 = w * h;
        int a_side_3 = h * l;

        int p_side_1 = 2 * l + 2 * w;
        int p_side_2 = 2 * w + 2 * h;
        int p_side_3 = 2 * h + 2 * l;

        part_1_res += 2 * a_side_1 + 2 * a_side_2 + 2 * a_side_3 + min3(a_side_2, a_side_1, a_side_3);
        part_2_res += min3(p_side_1, p_side_2, p_side_3) + l * w * h;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
