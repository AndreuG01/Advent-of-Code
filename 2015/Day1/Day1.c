#include <stdbool.h>
#include <stdio.h>

int main(int argc, char **argv) {
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("The file could not be found\n");
        return 1;
    }

    int part_1_res = 0;
    int part_2_res = 0;
    bool part_2_done = false;

    int i = 0;
    int c;
    while ((c = fgetc(file)) != EOF) {
        if (c != '(' && c != ')') continue;
        i++;
        if (c == '(') part_1_res++;
        else part_1_res--;
        if (part_1_res == -1 && !part_2_done) {
            part_2_res = i;
            part_2_done = true;
        }
    }
    fclose(file);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
