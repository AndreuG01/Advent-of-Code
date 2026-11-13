#include <ctype.h>
#include <stdbool.h>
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

// A set of frequencies: open addressing, doubling when half full
static long long *slots;
static bool *used;
static long capacity = 0;
static long num_values = 0;

static long find_slot(long long value) {
    long slot = (unsigned long long)value * 0x9E3779B97F4A7C15ULL % capacity;
    while (used[slot] && slots[slot] != value) slot = (slot + 1) % capacity;
    return slot;
}

static void set_add(long long value);

static void set_grow(void) {
    long long *old_slots = slots;
    bool *old_used = used;
    long old_capacity = capacity;
    capacity = capacity == 0 ? 1024 : capacity * 2;
    slots = malloc(capacity * sizeof(long long));
    used = calloc(capacity, sizeof(bool));
    num_values = 0;
    for (long i = 0; i < old_capacity; i++) {
        if (old_used[i]) set_add(old_slots[i]);
    }
    free(old_slots);
    free(old_used);
}

static bool set_contains(long long value) {
    return used[find_slot(value)];
}

static void set_add(long long value) {
    if (2 * (num_values + 1) > capacity) set_grow();
    long slot = find_slot(value);
    if (!used[slot]) {
        used[slot] = true;
        slots[slot] = value;
        num_values++;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long long part_1_res = 0;
    long long part_2_res = 0;

    int num_changes;
    char **lines = split_lines(file_content, &num_changes);
    long long *changes = malloc(num_changes * sizeof(long long));
    for (int i = 0; i < num_changes; i++) {
        changes[i] = atoll(lines[i]);
        part_1_res += changes[i];
    }

    // Keep going through the list until a frequency appears for the second time
    long long frequency = 0;
    set_add(0);
    bool found = false;
    while (!found) {
        for (int i = 0; i < num_changes; i++) {
            frequency += changes[i];
            if (set_contains(frequency)) {
                part_2_res = frequency;
                found = true;
                break;
            }
            set_add(frequency);
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
