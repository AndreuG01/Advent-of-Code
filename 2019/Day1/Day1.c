#include <ctype.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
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
    char *content = malloc(size + 1);
    size = fread(content, 1, size, file);
    content[size] = '\0';
    fclose(file);
    return content;
}

static char *read_input(const char *path) {
    char *content = read_file(path);
    size_t size = strlen(content);
    while (size > 0 && isspace((unsigned char)content[size - 1])) content[--size] = '\0';
    return content;
}

static int64_t fuel_for(int64_t mass) {
    return mass / 3 - 2;
}

static int64_t total_fuel(int64_t mass) {
    // The fuel also has mass, so keep adding fuel until it needs none
    int64_t total = 0;
    int64_t fuel = fuel_for(mass);
    while (fuel > 0) {
        total += fuel;
        fuel = fuel_for(fuel);
    }
    return total;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int64_t part_1_res = 0;
    int64_t part_2_res = 0;

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        int64_t mass = strtoll(line, NULL, 10);
        part_1_res += fuel_for(mass);
        part_2_res += total_fuel(mass);
    }

    printf("Part 1 res: %" PRId64 "\n", part_1_res);
    printf("Part 2 res: %" PRId64 "\n", part_2_res);
    return 0;
}
