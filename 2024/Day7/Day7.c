#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

#define MAX_VALUES 32

static ll concatenate(ll a, ll b) {
    ll shift = 1;
    while (shift <= b) shift *= 10;
    return a * shift + b;
}

// No operation makes the value smaller, so stop as soon as it passes the target
static bool better_alternative(ll target, const ll *values, int count, int idx, ll current, bool extra_op) {
    if (current > target) return false;
    if (idx == count) return current == target;
    if (better_alternative(target, values, count, idx + 1, current + values[idx], extra_op)) return true;
    if (better_alternative(target, values, count, idx + 1, current * values[idx], extra_op)) return true;
    return extra_op && better_alternative(target, values, count, idx + 1, concatenate(current, values[idx]), extra_op);
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (int line = 0; line < num_lines; line++) {
        char *rest;
        ll target = strtoll(file_content[line], &rest, 10);
        rest++;  // The ':'
        ll vals[MAX_VALUES];
        int count = 0;
        for (char *num = strtok(rest, " "); num != NULL; num = strtok(NULL, " ")) {
            vals[count++] = atoll(num);
        }
        if (better_alternative(target, vals, count, 1, vals[0], false)) part_1_res += target;
        if (better_alternative(target, vals, count, 1, vals[0], true)) part_2_res += target;
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
