#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads the whole file, without the last line breaks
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
    while (size > 0 && (text[size - 1] == '\n' || text[size - 1] == '\r')) size--;
    text[size] = '\0';
    return text;
}

// Splits the text into its lines, in place
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (true) {
        lines[(*count)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

typedef struct {
    long long x, y, bx, by, radius;
} Sensor;

typedef struct {
    long long start, end;
} Range;

static Sensor *sensors;
static int num_sensors = 0;

static long long distance(long long a, long long b) {
    return a > b ? a - b : b - a;
}

static bool covered(long long x, long long y) {
    for (int i = 0; i < num_sensors; i++) {
        if (distance(sensors[i].x, x) + distance(sensors[i].y, y) <= sensors[i].radius) return true;
    }
    return false;
}

static int compare_ranges(const void *a, const void *b) {
    const Range *p = a;
    const Range *q = b;
    if (p->start != q->start) return p->start < q->start ? -1 : 1;
    if (p->end != q->end) return p->end < q->end ? -1 : 1;
    return 0;
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    sensors = malloc(count * sizeof(Sensor));
    for (int i = 0; i < count; i++) {
        Sensor *s = &sensors[num_sensors++];
        sscanf(lines[i], "Sensor at x=%lld, y=%lld: closest beacon is at x=%lld, y=%lld", &s->x, &s->y, &s->bx, &s->by);
        s->radius = distance(s->x, s->bx) + distance(s->y, s->by);
    }

    bool is_example = strstr(argv[1], "example") != NULL;
    long long target_y = is_example ? 10 : 2000000;
    long long limit = is_example ? 20 : 4000000;

    // Part 1: join the ranges each sensor covers in the row
    Range *ranges = malloc(num_sensors * sizeof(Range));
    int num_ranges = 0;
    for (int i = 0; i < num_sensors; i++) {
        long long reach = sensors[i].radius - distance(sensors[i].y, target_y);
        if (reach >= 0) ranges[num_ranges++] = (Range){sensors[i].x - reach, sensors[i].x + reach};
    }
    qsort(ranges, num_ranges, sizeof(Range), compare_ranges);

    long long part_1_res = 0;
    long long covered_to = -(1LL << 60);
    for (int i = 0; i < num_ranges; i++) {
        long long start = ranges[i].start > covered_to + 1 ? ranges[i].start : covered_to + 1;
        if (start <= ranges[i].end) {
            part_1_res += ranges[i].end - start + 1;
            covered_to = ranges[i].end;
        }
    }
    for (int i = 0; i < num_sensors; i++) {
        if (sensors[i].by != target_y) continue;
        bool repeated = false;
        for (int j = 0; j < i; j++) {
            if (sensors[j].by == target_y && sensors[j].bx == sensors[i].bx) repeated = true;
        }
        if (!repeated) part_1_res--;
    }

    // Part 2: there is only one free spot, so it touches the outside edge of several sensors.
    // Those edges are diagonals, y = x + a or y = -x + b, so try where they cross.
    long long *rising = malloc(2 * num_sensors * sizeof(long long));
    long long *falling = malloc(2 * num_sensors * sizeof(long long));
    for (int i = 0; i < num_sensors; i++) {
        long long edge = sensors[i].radius + 1;
        rising[2 * i] = sensors[i].y - sensors[i].x + edge;
        rising[2 * i + 1] = sensors[i].y - sensors[i].x - edge;
        falling[2 * i] = sensors[i].y + sensors[i].x + edge;
        falling[2 * i + 1] = sensors[i].y + sensors[i].x - edge;
    }

    long long part_2_res = 0;
    for (int i = 0; i < 2 * num_sensors; i++) {
        for (int j = 0; j < 2 * num_sensors; j++) {
            long long a = rising[i];
            long long b = falling[j];
            if ((b - a) % 2 != 0) continue;
            long long x = (b - a) / 2;
            long long y = (a + b) / 2;
            if (x >= 0 && x <= limit && y >= 0 && y <= limit && !covered(x, y)) {
                part_2_res = x * 4000000 + y;
            }
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
