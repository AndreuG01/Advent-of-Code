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

static int points[1000][1000];
static int points_2[1000][1000];

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        char action[8] = "toggle";
        int f_x, f_y, t_x, t_y;
        if (strncmp(line, "toggle", 6) == 0) {
            sscanf(line, "toggle %d,%d through %d,%d", &f_x, &f_y, &t_x, &t_y);
        } else {
            sscanf(line, "turn %7s %d,%d through %d,%d", action, &f_x, &f_y, &t_x, &t_y);
        }

        for (int x = f_x; x <= t_x; x++) {
            for (int y = f_y; y <= t_y; y++) {
                if (strcmp(action, "off") == 0) {
                    points[x][y] = 0;
                    if (points_2[x][y] > 0) points_2[x][y]--;
                } else if (strcmp(action, "on") == 0) {
                    points[x][y] = 1;
                    points_2[x][y]++;
                } else {
                    points[x][y] = 1 - points[x][y];
                    points_2[x][y] += 2;
                }
            }
        }
    }

    int part_1_res = 0;
    int part_2_res = 0;
    for (int x = 0; x < 1000; x++) {
        for (int y = 0; y < 1000; y++) {
            part_1_res += points[x][y];
            part_2_res += points_2[x][y];
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
