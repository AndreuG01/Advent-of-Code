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
    fclose(file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// distances[room] = fewest doors from the start. Every letter of the regex
// reaches at most one new room, so the table never needs to grow
typedef struct {
    int x, y, doors;
    bool used;
} Room;

static Room *rooms;
static size_t capacity;

static Room *find_room(int x, int y) {
    uint64_t key = (uint64_t)(uint32_t)x << 32 | (uint32_t)y;
    size_t slot = key * 0x9E3779B97F4A7C15ULL % capacity;
    while (rooms[slot].used && (rooms[slot].x != x || rooms[slot].y != y)) slot = (slot + 1) % capacity;
    return &rooms[slot];
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    size_t length = strlen(file_content);
    capacity = 2 * length + 16;
    rooms = calloc(capacity, sizeof(Room));
    *find_room(0, 0) = (Room){0, 0, 0, true};

    // Walk the regex once
    int (*positions)[2] = malloc((length + 1) * sizeof(*positions));  // where each open group started
    int depth = 0;
    int x = 0;
    int y = 0;
    for (size_t i = 1; i + 1 < length; i++) {
        char c = file_content[i];
        if (c == '(') {
            positions[depth][0] = x;
            positions[depth++][1] = y;
        } else if (c == ')') {
            depth--;
            x = positions[depth][0];
            y = positions[depth][1];
        } else if (c == '|') {
            x = positions[depth - 1][0];
            y = positions[depth - 1][1];
        } else {
            int doors = find_room(x, y)->doors + 1;
            if (c == 'N') y--;
            else if (c == 'S') y++;
            else if (c == 'E') x++;
            else x--;
            Room *room = find_room(x, y);
            if (!room->used) *room = (Room){x, y, doors, true};
            else if (doors < room->doors) room->doors = doors;
        }
    }

    for (size_t i = 0; i < capacity; i++) {
        if (!rooms[i].used) continue;
        if (rooms[i].doors > part_1_res) part_1_res = rooms[i].doors;
        part_2_res += rooms[i].doors >= 1000;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
