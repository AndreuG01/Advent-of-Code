#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTAINERS 32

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
    char *file_content = read_file(argv[1]);

    int nums[MAX_CONTAINERS];
    int count = 0;
    for (char *elem = strtok(file_content, " \n"); elem != NULL; elem = strtok(NULL, " \n")) {
        nums[count++] = atoi(elem);
    }

    int target = strstr(argv[1], "example") ? 25 : 150;

    // Each bit of the mask is one container, so two of the same size stay different
    int by_size[MAX_CONTAINERS + 1] = {0};
    for (unsigned mask = 1; mask < 1u << count; mask++) {
        int total = 0;
        for (int i = 0; i < count; i++) {
            if (mask >> i & 1) total += nums[i];
        }
        if (total == target) by_size[__builtin_popcount(mask)]++;
    }

    int part_1_res = 0;
    int part_2_res = 0;
    for (int size = 0; size <= count; size++) {
        part_1_res += by_size[size];

        // Part 2: sizes go up, so the first size with a match is the minimum
        if (part_2_res == 0) part_2_res = by_size[size];
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
