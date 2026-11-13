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

static int group_sizes(const char *password, int *sizes) {
    // The digits never decrease, so equal digits are always next to each other
    int count = 1;
    sizes[0] = 1;
    for (int i = 1; password[i] != '\0'; i++) {
        if (password[i] == password[i - 1]) sizes[count - 1]++;
        else sizes[count++] = 1;
    }
    return count;
}

static bool never_decreases(const char *password) {
    for (int i = 1; password[i] != '\0'; i++) {
        if (password[i] < password[i - 1]) return false;
    }
    return true;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int low = atoi(file_content);
    int high = atoi(strchr(file_content, '-') + 1);

    for (int number = low; number <= high; number++) {
        char password[16];
        snprintf(password, sizeof(password), "%d", number);
        if (!never_decreases(password)) continue;
        int sizes[16];
        int count = group_sizes(password, sizes);
        bool has_group = false;
        bool has_pair = false;
        for (int i = 0; i < count; i++) {
            if (sizes[i] >= 2) has_group = true;
            if (sizes[i] == 2) has_pair = true;
        }
        if (has_group) part_1_res++;
        if (has_pair) part_2_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
