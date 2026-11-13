#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_input(const char *path) {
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
    fclose(file);
    while (size > 0 && isspace((unsigned char)content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

static char **split_lines(char *content, int *count) {
    char **lines = NULL;
    *count = 0;
    for (char *line = strtok(content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        lines = realloc(lines, (*count + 1) * sizeof(char *));
        lines[(*count)++] = line;
    }
    return lines;
}

typedef struct {
    long long position[3], velocity[3], acceleration[3];
} Particle;

// After t ticks a position is p + v * t + a * t * (t + 1) / 2, so jump far ahead
// and compare distances. Comparing |a| alone is not enough: particles can tie.
static long long distance_after(const Particle *particle, long long ticks) {
    long long total = 0;
    for (int i = 0; i < 3; i++) {
        total += llabs(particle->position[i] + particle->velocity[i] * ticks + particle->acceleration[i] * ticks * (ticks + 1) / 2);
    }
    return total;
}

static bool same_place(const Particle *a, const Particle *b) {
    return memcmp(a->position, b->position, sizeof(a->position)) == 0;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int count;
    char **lines = split_lines(file_content, &count);
    Particle *particles = malloc(count * sizeof(Particle));
    for (int i = 0; i < count; i++) {
        // e.g. "p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>"
        long long values[9];
        int found = 0;
        char *text = lines[i];
        while (found < 9) {
            while (*text != '-' && !isdigit((unsigned char)*text)) text++;
            values[found++] = strtoll(text, &text, 10);
        }
        memcpy(particles[i].position, values, sizeof(particles[i].position));
        memcpy(particles[i].velocity, values + 3, sizeof(particles[i].velocity));
        memcpy(particles[i].acceleration, values + 6, sizeof(particles[i].acceleration));
    }

    int part_1_res = 0;
    for (int i = 0; i < count; i++) {
        if (distance_after(&particles[i], 1000000) < distance_after(&particles[part_1_res], 1000000)) {
            part_1_res = i;
        }
    }

    // Part 2: tick until collisions are long over
    int alive = count;
    bool *crashed = malloc(count * sizeof(bool));
    for (int tick = 0; tick < 1000; tick++) {
        for (int p = 0; p < alive; p++) {
            crashed[p] = false;
            for (int i = 0; i < 3; i++) {
                particles[p].velocity[i] += particles[p].acceleration[i];
                particles[p].position[i] += particles[p].velocity[i];
            }
        }
        for (int a = 0; a < alive; a++) {
            for (int b = a + 1; b < alive; b++) {
                if (same_place(&particles[a], &particles[b])) crashed[a] = crashed[b] = true;
            }
        }
        int survivors = 0;
        for (int p = 0; p < alive; p++) {
            if (!crashed[p]) particles[survivors++] = particles[p];
        }
        alive = survivors;
    }

    int part_2_res = alive;

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
