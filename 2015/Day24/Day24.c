#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WEIGHTS 32

typedef struct {
    uint32_t mask; // each bit is one package
    long entanglement;
} Group;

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

static int weights[MAX_WEIGHTS];
static int count = 0;

static Group *groups;
static int num_groups_found, groups_capacity;

// Finds every group of this size that adds up to target
static void collect(int start, int size, int target, uint32_t mask, long entanglement) {
    if (size == 0) {
        if (target != 0) return;
        if (num_groups_found == groups_capacity) {
            groups_capacity *= 2;
            groups = realloc(groups, groups_capacity * sizeof(Group));
        }
        groups[num_groups_found++] = (Group){mask, entanglement};
        return;
    }
    for (int i = start; i + size <= count; i++) {
        if (weights[i] <= target) {
            collect(i + 1, size - 1, target - weights[i], mask | 1u << i, entanglement * weights[i]);
        }
    }
}

// Can the packages in rest be split in num_groups groups of this weight?
static bool can_split(uint32_t rest, int num_groups, int target);

static bool pick_group(uint32_t rest, int start, int left, uint32_t group, int num_groups, int target) {
    if (left == 0) return can_split(rest & ~group, num_groups - 1, target);
    for (int i = start; i < count; i++) {
        if (rest >> i & 1 && weights[i] <= left) {
            if (pick_group(rest, i + 1, left - weights[i], group | 1u << i, num_groups, target)) return true;
        }
    }
    return false;
}

static bool can_split(uint32_t rest, int num_groups, int target) {
    if (num_groups == 1) {
        int total = 0;
        for (int i = 0; i < count; i++) {
            if (rest >> i & 1) total += weights[i];
        }
        return total == target;
    }
    return pick_group(rest, 0, target, 0, num_groups, target);
}

static int compare_groups(const void *a, const void *b) {
    long x = ((const Group *)a)->entanglement, y = ((const Group *)b)->entanglement;
    return (x > y) - (x < y);
}

static long best_entanglement(int num_groups) {
    int total = 0;
    for (int i = 0; i < count; i++) total += weights[i];
    int target = total / num_groups;
    uint32_t all = count == 32 ? ~0u : (1u << count) - 1;

    // Sizes go up, so the first size with a valid group has the fewest packages
    for (int size = 1; size <= count; size++) {
        num_groups_found = 0;
        collect(0, size, target, 0, 1);
        qsort(groups, num_groups_found, sizeof(Group), compare_groups);
        for (int i = 0; i < num_groups_found; i++) {
            // The rest of the packages also have to split into equal groups
            if (can_split(all & ~groups[i].mask, num_groups - 1, target)) return groups[i].entanglement;
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        weights[count++] = atoi(line);
    }

    groups_capacity = 1024;
    groups = malloc(groups_capacity * sizeof(Group));

    printf("Part 1 res: %ld\n", best_entanglement(3));
    printf("Part 2 res: %ld\n", best_entanglement(4));
    return 0;
}
