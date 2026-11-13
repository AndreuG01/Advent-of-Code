#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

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

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

typedef long long Value;

typedef struct {
    Value x, y, z, r;
} Bot;

static Bot *bots;
static int num_bots;

static Value absolute(Value value) {
    return value < 0 ? -value : value;
}

// Distance from a value to the range [low, low + size - 1]
static Value axis_distance(Value value, Value low, Value size) {
    if (value < low) return low - value;
    if (value > low + size - 1) return value - (low + size - 1);
    return 0;
}

// Bots that reach at least one point of the cube
static Value bots_in_range(Value x, Value y, Value z, Value size) {
    Value count = 0;
    for (int i = 0; i < num_bots; i++) {
        Bot bot = bots[i];
        if (axis_distance(bot.x, x, size) + axis_distance(bot.y, y, size) + axis_distance(bot.z, z, size) <= bot.r) {
            count++;
        }
    }
    return count;
}

static Value origin_distance(Value x, Value y, Value z, Value size) {
    return axis_distance(0, x, size) + axis_distance(0, y, size) + axis_distance(0, z, size);
}

// (minus the bots in range, distance to the origin, size, x, y, z)
typedef struct {
    Value fields[6];
} Cube;

static Cube *heap;
static size_t heap_size = 0;
static size_t heap_capacity = 1024;

static int compare(const Cube *a, const Cube *b) {
    for (int i = 0; i < 6; i++) {
        if (a->fields[i] != b->fields[i]) return a->fields[i] < b->fields[i] ? -1 : 1;
    }
    return 0;
}

static void heap_push(Cube cube) {
    if (heap_size == heap_capacity) {
        heap_capacity *= 2;
        heap = realloc(heap, heap_capacity * sizeof(Cube));
    }
    size_t i = heap_size++;
    while (i > 0 && compare(&heap[(i - 1) / 2], &cube) > 0) {
        heap[i] = heap[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap[i] = cube;
}

static Cube heap_pop(void) {
    Cube top = heap[0];
    Cube last = heap[--heap_size];
    size_t i = 0;
    while (2 * i + 1 < heap_size) {
        size_t child = 2 * i + 1;
        if (child + 1 < heap_size && compare(&heap[child + 1], &heap[child]) < 0) child++;
        if (compare(&heap[child], &last) >= 0) break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return top;
}

static Cube make_cube(Value x, Value y, Value z, Value size) {
    return (Cube){{-bots_in_range(x, y, z, size), origin_distance(x, y, z, size), size, x, y, z}};
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    Value part_1_res = 0;
    Value part_2_res = 0;

    // e.g. "pos=<0,0,0>, r=4"
    char **lines = split_lines(file_content, &num_bots);
    bots = malloc(num_bots * sizeof(Bot));
    for (int i = 0; i < num_bots; i++) {
        sscanf(lines[i], "pos=<%lld,%lld,%lld>, r=%lld", &bots[i].x, &bots[i].y, &bots[i].z, &bots[i].r);
    }

    Bot strongest = bots[0];
    for (int i = 0; i < num_bots; i++) {
        if (bots[i].r > strongest.r) strongest = bots[i];
    }
    for (int i = 0; i < num_bots; i++) {
        Value distance = absolute(bots[i].x - strongest.x) + absolute(bots[i].y - strongest.y)
                       + absolute(bots[i].z - strongest.z);
        if (distance <= strongest.r) part_1_res++;
    }

    // A cube big enough for everything, split in 8 again and again. The queue
    // always takes the cube that could hold the most bots, so the first single
    // point to come out is the best one
    Value largest = 0;
    for (int i = 0; i < num_bots; i++) {
        Value values[4] = {bots[i].x, bots[i].y, bots[i].z, bots[i].r};
        for (int j = 0; j < 4; j++) {
            if (absolute(values[j]) > largest) largest = absolute(values[j]);
        }
    }
    Value size = 1;
    while (size <= largest) size *= 2;
    Value corner = -size;
    size *= 2;

    heap = malloc(heap_capacity * sizeof(Cube));
    heap_push(make_cube(corner, corner, corner, size));
    while (heap_size > 0) {
        Cube cube = heap_pop();
        Value distance = cube.fields[1];
        Value cube_size = cube.fields[2];
        Value x = cube.fields[3], y = cube.fields[4], z = cube.fields[5];
        if (cube_size == 1) {
            part_2_res = distance;
            break;
        }

        Value half = cube_size / 2;
        for (int i = 0; i < 8; i++) {
            heap_push(make_cube(x + (i & 1) * half, y + (i >> 1 & 1) * half, z + (i >> 2 & 1) * half, half));
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
