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
    text[size] = 0;
    fclose(file);
    return text;
}

int main(int argc, char **argv) {
    int target = atoi(read_file(argv[1]));

    int part_1_res = 0;
    int part_2_res = 0;

    // House n gets 10 presents from each elf that divides n, and house target / 10 + 1
    // alone gets at least target presents from elf n, so the answer can't be further away
    int limit = target / 10 + 1;
    int *houses = calloc(limit + 1, sizeof(int));
    for (int elf = 1; elf <= limit; elf++) {
        for (int house = elf; house <= limit; house += elf) houses[house] += elf * 10;
    }

    for (int house = 1; house <= limit; house++) {
        if (houses[house] >= target) {
            part_1_res = house;
            break;
        }
    }
    free(houses);

    // Part 2: each elf only visits 50 houses, but leaves 11 presents per house
    limit = target / 11 + 1;
    houses = calloc(limit + 1, sizeof(int));
    for (int elf = 1; elf <= limit; elf++) {
        long last = (long)elf * 50 < limit ? (long)elf * 50 : limit;
        for (int house = elf; house <= last; house += elf) houses[house] += elf * 11;
    }

    for (int house = 1; house <= limit; house++) {
        if (houses[house] >= target) {
            part_2_res = house;
            break;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
