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

// Open addressing hash table: (stone, times) --> stones generated if the stone is split that many times
#define TABLE_SIZE (1 << 21)

typedef struct {
    ll stone;
    int num_times;  // 0 marks a free entry, nothing needs storing for 0 splits
    ll stones;
} Split;

static Split *all_splits;

static Split *find_split(ll stone, int num_times) {
    unsigned long long hash = ((unsigned long long)stone * 31 + num_times) * 0x9E3779B97F4A7C15ULL;
    size_t i = hash >> 43;
    while (all_splits[i].num_times != 0 && (all_splits[i].stone != stone || all_splits[i].num_times != num_times)) {
        i = (i + 1) % TABLE_SIZE;
    }
    return &all_splits[i];
}

static ll recursive_solve(ll stone, int num_times) {
    if (num_times == 0) return 1;
    Split *found = find_split(stone, num_times);
    if (found->num_times != 0) return found->stones;

    char digits[32];
    int length = sprintf(digits, "%lld", stone);
    ll res;
    if (stone == 0) {
        res = recursive_solve(1, num_times - 1);
    } else if (length % 2 == 0) {
        ll power = 1;
        for (int i = 0; i < length / 2; i++) power *= 10;
        res = recursive_solve(stone / power, num_times - 1) + recursive_solve(stone % power, num_times - 1);
    } else {
        res = recursive_solve(stone * 2024, num_times - 1);
    }

    // The recursion may have taken that free entry, so look it up again
    found = find_split(stone, num_times);
    *found = (Split){stone, num_times, res};
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_text(argv[1]);
    all_splits = calloc(TABLE_SIZE, sizeof(Split));

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (char *stone = strtok(file_content, " "); stone != NULL; stone = strtok(NULL, " ")) {
        part_1_res += recursive_solve(atoll(stone), 25);
        part_2_res += recursive_solve(atoll(stone), 75);
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
