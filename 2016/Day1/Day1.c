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

typedef struct {
    int x, y;
} Point;

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    // North, east, south, west: turning right moves one place forward in this list
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

    int x = 0, y = 0, facing = 0;
    int num_visited = 1, capacity = 1024;
    Point *visited = calloc(capacity, sizeof(Point));

    for (char *instruction = strtok(file_content, ", "); instruction != NULL; instruction = strtok(NULL, ", ")) {
        int blocks = atoi(instruction + 1);
        facing = (facing + (instruction[0] == 'R' ? 1 : 3)) % 4;
        // Walk block by block: part 2 also counts the corners we only pass through
        for (int i = 0; i < blocks; i++) {
            x += directions[facing][0];
            y += directions[facing][1];
            for (int j = 0; j < num_visited && part_2_res == 0; j++) {
                if (visited[j].x == x && visited[j].y == y) part_2_res = abs(x) + abs(y);
            }
            if (num_visited == capacity) visited = realloc(visited, (capacity *= 2) * sizeof(Point));
            visited[num_visited++] = (Point){x, y};
        }
    }

    part_1_res = abs(x) + abs(y);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
