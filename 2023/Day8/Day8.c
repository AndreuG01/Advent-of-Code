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

#define NUM_NAMES (36 * 36 * 36)

// Names have 3 letters or digits, so they fit in a number in base 36
static int node_id(const char *name) {
    int res = 0;
    for (int i = 0; i < 3; i++) {
        res = res * 36 + (isdigit((unsigned char)name[i]) ? name[i] - '0' : name[i] - 'A' + 10);
    }
    return res;
}

static int left[NUM_NAMES], right[NUM_NAMES];
static bool exists[NUM_NAMES];

static long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

static bool ends_with(int node, int letter) {
    return node % 36 == letter - 'A' + 10;
}

static long long steps_from(int node, const char *instructions) {
    int length = strlen(instructions);
    long long num_steps = 0;
    while (!ends_with(node, 'Z')) {
        node = instructions[num_steps % length] == 'L' ? left[node] : right[node];
        num_steps++;
    }
    return num_steps;
}

int main(int argc, char **argv) {
    int num_lines;
    char **lines = split_lines(read_file(argv[1]), &num_lines);

    const char *instructions = lines[0];
    for (int i = 2; i < num_lines; i++) {
        int node = node_id(lines[i]);
        exists[node] = true;
        left[node] = node_id(lines[i] + 7);
        right[node] = node_id(lines[i] + 12);
    }

    // The second example has no AAA node, so part 1 only runs when it exists
    long long part1_res = 0;
    if (exists[node_id("AAA")]) part1_res = steps_from(node_id("AAA"), instructions);

    long long part2_res = 1;
    for (int node = 0; node < NUM_NAMES; node++) {
        if (exists[node] && ends_with(node, 'A')) {
            long long num_steps = steps_from(node, instructions);
            part2_res = part2_res / gcd(part2_res, num_steps) * num_steps;
        }
    }

    printf("Part 1 res: %lld\n", part1_res);
    printf("Part 2 res: %lld\n", part2_res);
    return 0;
}
