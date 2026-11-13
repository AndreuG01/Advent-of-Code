#include <ctype.h>
#include <stdbool.h>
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

// Cuts the text into lines, in place
static char **split_lines(char *text, int *num_lines) {
    int capacity = 2;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*num_lines)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

typedef struct {
    long long px, py, pz, vx, vy, vz;
} Hailstone;

// From the rock's point of view it stands still and every hailstone flies straight
// at it. So, for the right velocity, all the hailstones cross at the same point in
// the x-y plane. Velocities are small, so try all of them
static long long throw_position(const Hailstone *hailstones, int num_hailstones) {
    long long limit = 500;
    Hailstone first = hailstones[0];
    Hailstone second = hailstones[1];
    for (long long rock_vx = -limit; rock_vx <= limit; rock_vx++) {
        for (long long rock_vy = -limit; rock_vy <= limit; rock_vy++) {
            long long dx1 = first.vx - rock_vx, dy1 = first.vy - rock_vy;
            long long dx2 = second.vx - rock_vx, dy2 = second.vy - rock_vy;
            long long determinant = dx1 * dy2 - dy1 * dx2;
            if (determinant == 0) continue;

            long long numerator_1 = (second.px - first.px) * dy2 - (second.py - first.py) * dx2;
            long long numerator_2 = (second.px - first.px) * dy1 - (second.py - first.py) * dx1;
            if (numerator_1 % determinant != 0 || numerator_2 % determinant != 0) continue;
            long long time_1 = numerator_1 / determinant;
            long long time_2 = numerator_2 / determinant;
            if (time_1 < 0 || time_2 < 0 || time_1 == time_2) continue;

            long long x = first.px + time_1 * dx1;
            long long y = first.py + time_1 * dy1;
            bool all_cross = true;
            for (int i = 0; i < num_hailstones; i++) {
                const Hailstone *stone = &hailstones[i];
                all_cross = all_cross && (x - stone->px) * (stone->vy - rock_vy) == (y - stone->py) * (stone->vx - rock_vx);
            }
            if (all_cross) {
                // Both hailstones are hit, which gives the velocity in z
                long long rock_vz = (first.pz + time_1 * first.vz - second.pz - time_2 * second.vz) / (time_1 - time_2);
                long long z = first.pz + time_1 * (first.vz - rock_vz);
                return x + y + z;
            }
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    int num_hailstones;
    char **lines = split_lines(read_file(argv[1]), &num_hailstones);

    Hailstone *hailstones = malloc(num_hailstones * sizeof(Hailstone));
    for (int i = 0; i < num_hailstones; i++) {
        Hailstone *stone = &hailstones[i];
        sscanf(lines[i], "%lld, %lld, %lld @ %lld, %lld, %lld", &stone->px, &stone->py, &stone->pz, &stone->vx, &stone->vy, &stone->vz);
    }

    // The example uses a smaller test area
    bool example = strstr(argv[1], "example") != NULL;
    double area_min = example ? 7.0 : 200000000000000.0;
    double area_max = example ? 27.0 : 400000000000000.0;

    int part_1_res = 0;
    for (int i = 0; i < num_hailstones; i++) {
        for (int j = i + 1; j < num_hailstones; j++) {
            Hailstone a = hailstones[i];
            Hailstone b = hailstones[j];

            long long determinant = a.vx * b.vy - a.vy * b.vx;
            if (determinant == 0) continue; // Parallel paths

            // Times at which each hailstone goes through the crossing point
            double time_1 = (double)((b.px - a.px) * b.vy - (b.py - a.py) * b.vx) / (double)determinant;
            double time_2 = (double)((b.px - a.px) * a.vy - (b.py - a.py) * a.vx) / (double)determinant;
            if (time_1 < 0 || time_2 < 0) continue; // The crossing is in the past

            double x = (double)a.px + time_1 * (double)a.vx;
            double y = (double)a.py + time_1 * (double)a.vy;
            if (area_min <= x && x <= area_max && area_min <= y && y <= area_max) part_1_res++;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %lld\n", throw_position(hailstones, num_hailstones));
    return 0;
}
