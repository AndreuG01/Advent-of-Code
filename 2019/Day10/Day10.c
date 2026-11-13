#include <ctype.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static char *read_file(const char *path) {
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
    content[size] = '\0';
    fclose(file);
    return content;
}

static char *read_input(const char *path) {
    char *content = read_file(path);
    size_t size = strlen(content);
    while (size > 0 && isspace((unsigned char)content[size - 1])) content[--size] = '\0';
    return content;
}

typedef struct {
    int x;
    int y;
} Point;

// Everything the laser needs to know about one asteroid
typedef struct {
    Point asteroid;
    Point direction;
    double angle;
    int distance;
    int turn;
} Target;

static Point asteroids[4096];
static int asteroid_count = 0;

static int gcd(int a, int b) {
    a = abs(a);
    b = abs(b);
    while (b != 0) {
        int rest = a % b;
        a = b;
        b = rest;
    }
    return a;
}

static Point direction_to(Point station, Point asteroid) {
    int dx = asteroid.x - station.x;
    int dy = asteroid.y - station.y;
    int divisor = gcd(dx, dy);
    return (Point){dx / divisor, dy / divisor};
}

static int visible_from(Point station) {
    // Asteroids in the same direction hide each other: only the closest is visible
    Point directions[4096];
    int count = 0;
    for (int i = 0; i < asteroid_count; i++) {
        if (asteroids[i].x == station.x && asteroids[i].y == station.y) continue;
        Point direction = direction_to(station, asteroids[i]);
        bool known = false;
        for (int j = 0; j < count && !known; j++) {
            known = directions[j].x == direction.x && directions[j].y == direction.y;
        }
        if (!known) directions[count++] = direction;
    }
    return count;
}

static double clockwise_angle(Point direction) {
    // 0 is straight up, and y grows downwards
    double angle = atan2(direction.x, -direction.y);
    return angle >= 0 ? angle : angle + 2 * M_PI;
}

static int by_angle_and_distance(const void *first, const void *second) {
    const Target *a = first;
    const Target *b = second;
    if (a->angle != b->angle) return a->angle < b->angle ? -1 : 1;
    return a->distance - b->distance;
}

static int by_turn_and_angle(const void *first, const void *second) {
    const Target *a = first;
    const Target *b = second;
    if (a->turn != b->turn) return a->turn - b->turn;
    return a->angle < b->angle ? -1 : a->angle > b->angle;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int x = 0, y = 0;
    for (char *char_at = file_content; *char_at != '\0'; char_at++) {
        if (*char_at == '\n') {
            x = 0;
            y++;
            continue;
        }
        if (*char_at == '#') asteroids[asteroid_count++] = (Point){x, y};
        x++;
    }

    Point station = {0, 0};
    for (int i = 0; i < asteroid_count; i++) {
        int visible = visible_from(asteroids[i]);
        if (visible > part_1_res) {
            part_1_res = visible;
            station = asteroids[i];
        }
    }

    Target vaporized[4096];
    int count = 0;
    for (int i = 0; i < asteroid_count; i++) {
        if (asteroids[i].x == station.x && asteroids[i].y == station.y) continue;
        Point direction = direction_to(station, asteroids[i]);
        int distance = abs(asteroids[i].x - station.x) + abs(asteroids[i].y - station.y);
        vaporized[count++] = (Target){asteroids[i], direction, clockwise_angle(direction), distance, 0};
    }

    // The n-th asteroid in a direction is vaporized on the n-th turn of the laser
    qsort(vaporized, count, sizeof(Target), by_angle_and_distance);
    for (int i = 1; i < count; i++) {
        bool same = vaporized[i].direction.x == vaporized[i - 1].direction.x && vaporized[i].direction.y == vaporized[i - 1].direction.y;
        if (same) vaporized[i].turn = vaporized[i - 1].turn + 1;
    }
    qsort(vaporized, count, sizeof(Target), by_turn_and_angle);

    if (count >= 200) part_2_res = vaporized[199].asteroid.x * 100 + vaporized[199].asteroid.y;

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
