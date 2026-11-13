#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE (1 << 20)
#define MASK_SIZE 36

// The whole file, without the whitespace at the end
static char *read_file(const char *path) {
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
    while (size > 0 && isspace((unsigned char) content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

// Cuts the text at every newline and returns the lines
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*count)++] = c + 1;
        }
    }
    return lines;
}

// The memory is a small hash table with open addressing
static uint64_t keys[TABLE_SIZE];
static uint64_t values[TABLE_SIZE];
static bool used[TABLE_SIZE];

static void write_memory(uint64_t address, uint64_t value) {
    size_t slot = (address * 0x9E3779B97F4A7C15ull) >> 44;
    while (used[slot] && keys[slot] != address) {
        slot = (slot + 1) % TABLE_SIZE;
    }
    used[slot] = true;
    keys[slot] = address;
    values[slot] = value;
}

static uint64_t total(void) {
    uint64_t res = 0;
    for (size_t slot = 0; slot < TABLE_SIZE; slot++) {
        if (used[slot]) res += values[slot];
    }
    return res;
}

// Reads the mask as a binary number, with its X replaced
static uint64_t mask_value(const char *mask, char replacement) {
    uint64_t res = 0;
    for (int i = 0; i < MASK_SIZE; i++) {
        res = res * 2 + ((mask[i] == 'X' ? replacement : mask[i]) - '0');
    }
    return res;
}

static uint64_t *floating_addresses(uint64_t address, const char *mask, int *count) {
    int num_floating = 0;
    for (int i = 0; i < MASK_SIZE; i++) {
        if (mask[i] == 'X') num_floating++;
    }
    uint64_t *addresses = malloc(sizeof(uint64_t) << num_floating);

    // The 1s of the mask set bits and each X doubles the addresses
    addresses[0] = address | mask_value(mask, '0');
    *count = 1;
    for (int i = 0; i < MASK_SIZE; i++) {
        if (mask[i] == 'X') {
            uint64_t bit = 1ull << (MASK_SIZE - 1 - i);
            for (int j = 0; j < *count; j++) {
                addresses[j] &= ~bit;
                addresses[*count + j] = addresses[j] | bit;
            }
            *count *= 2;
        }
    }
    return addresses;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);

    const char *mask = "";
    for (int i = 0; i < num_lines; i++) {
        unsigned long long address, value;
        if (strncmp(lines[i], "mask", 4) == 0) {
            mask = lines[i] + strlen("mask = ");
        } else {
            sscanf(lines[i], "mem[%llu] = %llu", &address, &value);
            // The 1s of the mask set bits, the 0s clear them
            write_memory(address, (value | mask_value(mask, '0')) & mask_value(mask, '1'));
        }
    }
    uint64_t part_1_res = total();

    // Part 2: the mask now changes where the values go
    memset(used, 0, sizeof(used));
    for (int i = 0; i < num_lines; i++) {
        unsigned long long address, value;
        if (strncmp(lines[i], "mask", 4) == 0) {
            mask = lines[i] + strlen("mask = ");
        } else {
            sscanf(lines[i], "mem[%llu] = %llu", &address, &value);
            int count;
            uint64_t *addresses = floating_addresses(address, mask, &count);
            for (int j = 0; j < count; j++) {
                write_memory(addresses[j], value);
            }
            free(addresses);
        }
    }
    uint64_t part_2_res = total();

    printf("Part 1 res: %llu\n", (unsigned long long) part_1_res);
    printf("Part 2 res: %llu\n", (unsigned long long) part_2_res);
    return 0;
}
