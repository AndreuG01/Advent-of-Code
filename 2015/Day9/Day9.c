#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CITIES 16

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

static char cities[MAX_CITIES][32];
static int num_cities = 0;
static int distances[MAX_CITIES][MAX_CITIES];
static int shortest = INT_MAX;
static int longest = 0;

static int city_index(const char *name) {
    for (int i = 0; i < num_cities; i++) {
        if (strcmp(cities[i], name) == 0) return i;
    }
    strcpy(cities[num_cities], name);
    return num_cities++;
}

static void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Few cities (8! = 40320 orders), so trying every order is fast enough
static void try_routes(int *route, int start) {
    if (start == num_cities) {
        int length = 0;
        for (int i = 0; i + 1 < num_cities; i++) length += distances[route[i]][route[i + 1]];
        if (length < shortest) shortest = length;
        if (length > longest) longest = length;
        return;
    }
    for (int i = start; i < num_cities; i++) {
        swap(&route[start], &route[i]);
        try_routes(route, start + 1);
        swap(&route[start], &route[i]);
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    // Distances work both ways, so store each pair in both directions
    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        char a[32], b[32];
        int dist;
        sscanf(line, "%31s to %31s = %d", a, b, &dist);
        int i = city_index(a), j = city_index(b);
        distances[i][j] = dist;
        distances[j][i] = dist;
    }

    int route[MAX_CITIES];
    for (int i = 0; i < num_cities; i++) route[i] = i;
    try_routes(route, 0);

    printf("Part 1 res: %d\n", shortest);
    printf("Part 2 res: %d\n", longest);
    return 0;
}
