#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

#define SIZE 512

static int favourite;
static int steps[SIZE][SIZE];

static bool is_open(int x, int y) {
    int number = x * x + 3 * x + 2 * x * y + y + y * y + favourite;
    return __builtin_popcount(number) % 2 == 0;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    favourite = atoi(file_content);

    int part_1_res = 0;
    int part_2_res = 0;

    // The example walks to another place
    bool is_example = strstr(argv[1], "example") != NULL;
    int target_x = is_example ? 7 : 31;
    int target_y = is_example ? 4 : 39;

    memset(steps, -1, sizeof(steps));
    steps[1][1] = 0;
    int (*queue)[2] = malloc(SIZE * SIZE * sizeof(int[2]));
    int head = 0, tail = 0;
    queue[tail][0] = 1;
    queue[tail++][1] = 1;

    int moves[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    while (head < tail) {
        int x = queue[head][0], y = queue[head++][1];
        if (x == target_x && y == target_y) part_1_res = steps[x][y];
        // Stop once the target is found and every place within 50 steps is seen
        if (part_1_res != 0 && steps[x][y] > 50) break;
        for (int i = 0; i < 4; i++) {
            int new_x = x + moves[i][0], new_y = y + moves[i][1];
            if (new_x >= 0 && new_y >= 0 && new_x < SIZE && new_y < SIZE && steps[new_x][new_y] == -1 && is_open(new_x, new_y)) {
                steps[new_x][new_y] = steps[x][y] + 1;
                queue[tail][0] = new_x;
                queue[tail++][1] = new_y;
            }
        }
    }

    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {
            if (steps[x][y] != -1 && steps[x][y] <= 50) part_2_res++;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
