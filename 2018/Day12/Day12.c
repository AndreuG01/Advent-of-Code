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

#define GENERATIONS 50000000000LL

// A pattern of five pots is a number, one bit per pot.
// Only the rules that grow a plant matter
static bool rules[32];

typedef struct {
    int *pots;  // the pots with a plant, in order
    int count;
} Plants;

static Plants next_generation(Plants plants) {
    int first = plants.pots[0];
    int last = plants.pots[plants.count - 1];

    // Room for the 4 empty pots on each side that a pattern can look at
    int length = last - first + 9;
    bool *has_plant = calloc(length, sizeof(bool));
    for (int i = 0; i < plants.count; i++) has_plant[plants.pots[i] - first + 4] = true;

    Plants new_plants = {malloc(length * sizeof(int)), 0};
    for (int pot = first - 2; pot <= last + 2; pot++) {
        int pattern = 0;
        for (int i = -2; i <= 2; i++) pattern = pattern * 2 + has_plant[pot + i - first + 4];
        if (rules[pattern]) new_plants.pots[new_plants.count++] = pot;
    }
    free(has_plant);
    return new_plants;
}

// Same plants, ignoring their position
static bool same_shape(Plants a, Plants b) {
    if (a.count != b.count) return false;
    for (int i = 0; i < a.count; i++) {
        if (a.pots[i] - a.pots[0] != b.pots[i] - b.pots[0]) return false;
    }
    return true;
}

static long long sum(Plants plants) {
    long long res = 0;
    for (int i = 0; i < plants.count; i++) res += plants.pots[i];
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long long part_1_res = 0;
    long long part_2_res = 0;

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    char *initial = strstr(lines[0], ": ") + 2;

    for (int i = 2; i < num_lines; i++) {
        // e.g. "...## => #"
        if (lines[i][9] == '#') {
            int pattern = 0;
            for (int j = 0; j < 5; j++) pattern = pattern * 2 + (lines[i][j] == '#');
            rules[pattern] = true;
        }
    }

    Plants plants = {malloc(strlen(initial) * sizeof(int)), 0};
    for (int i = 0; initial[i]; i++) {
        if (initial[i] == '#') plants.pots[plants.count++] = i;
    }

    long long generation = 0;
    while (true) {
        Plants new_plants = next_generation(plants);
        generation++;

        if (generation == 20) part_1_res = sum(new_plants);

        // Once the shape stops changing it only slides sideways every generation
        if (generation > 20 && same_shape(new_plants, plants)) {
            long long shift = new_plants.pots[0] - plants.pots[0];
            part_2_res = sum(new_plants) + (GENERATIONS - generation) * shift * new_plants.count;
            break;
        }
        free(plants.pots);
        plants = new_plants;
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
