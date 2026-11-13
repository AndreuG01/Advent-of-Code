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

#define MAX_VALVES 128

static int flows[MAX_VALVES];
static int dist[MAX_VALVES][MAX_VALVES];
static int useful[MAX_VALVES];  // the valves with flow
static int num_useful = 0;

// Tries every order of opening valves, keeping the best pressure for each set of opened valves.
// best has one place for each set, with -1 for the sets never reached
static void search(int valve, int time_left, int opened, int pressure, int *best) {
    if (pressure > best[opened]) best[opened] = pressure;
    for (int i = 0; i < num_useful; i++) {
        if (opened & (1 << i)) continue;
        int target = useful[i];
        int remaining = time_left - dist[valve][target] - 1;
        if (remaining <= 0) continue;
        search(target, remaining, opened | (1 << i), pressure + remaining * flows[target], best);
    }
}

static int index_of(char names[][3], int n, const char *name) {
    for (int i = 0; i < n; i++) {
        if (strncmp(names[i], name, 2) == 0) return i;
    }
    return -1;
}

static bool is_name(const char *c) {
    return c[0] >= 'A' && c[0] <= 'Z' && c[1] >= 'A' && c[1] <= 'Z';
}

int main(int argc, char **argv) {
    int n;
    char **lines = split_lines(read_file(argv[1]), &n);

    static char names[MAX_VALVES][3];
    for (int i = 0; i < n; i++) {
        memcpy(names[i], lines[i] + 6, 2);
        flows[i] = atoi(strchr(lines[i], '=') + 1);
    }

    // Floyd-Warshall: time from every valve to every other one
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) dist[i][j] = 1000000;
        dist[i][i] = 0;
        for (char *c = lines[i] + 8; *c; c++) {
            if (is_name(c)) dist[i][index_of(names, n, c)] = 1;
        }
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j]) dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (flows[i] > 0) useful[num_useful++] = i;
    }

    int sets = 1 << num_useful;
    int *best = malloc(sets * sizeof(int));
    for (int i = 0; i < sets; i++) best[i] = -1;
    search(index_of(names, n, "AA"), 30, 0, 0, best);
    int part_1_res = 0;
    for (int i = 0; i < sets; i++) {
        if (best[i] > part_1_res) part_1_res = best[i];
    }

    // Part 2: you and the elephant open different valves, so look for two sets with nothing in common
    for (int i = 0; i < sets; i++) best[i] = -1;
    search(index_of(names, n, "AA"), 26, 0, 0, best);
    int *options = malloc(sets * sizeof(int));
    int num_options = 0;
    for (int i = 0; i < sets; i++) {
        if (best[i] >= 0) options[num_options++] = i;
    }
    int part_2_res = 0;
    for (int i = 0; i < num_options; i++) {
        for (int j = i; j < num_options; j++) {
            if ((options[i] & options[j]) == 0 && best[options[i]] + best[options[j]] > part_2_res) {
                part_2_res = best[options[i]] + best[options[j]];
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
