#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_REQUIRED 7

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

// Cuts the text at every empty line and returns the blocks
static char **split_blocks(char *text, int *count) {
    int capacity = 1;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) capacity++;
    char **blocks = malloc(capacity * sizeof(char *));
    *count = 0;
    blocks[(*count)++] = text;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) {
        c[0] = '\0';
        blocks[(*count)++] = c + 2;
    }
    return blocks;
}

static const char *REQUIRED[NUM_REQUIRED] = {"byr", "iyr", "eyr", "hgt", "hcl", "ecl", "pid"};
enum { BYR, IYR, EYR, HGT, HCL, ECL, PID };

static bool is_digits(const char *value, int length) {
    if (length == 0) return false;
    for (int i = 0; i < length; i++) {
        if (!isdigit((unsigned char) value[i])) return false;
    }
    return true;
}

static bool valid_year(const char *value, int low, int high) {
    if (strlen(value) != 4 || !is_digits(value, 4)) return false;
    int year = atoi(value);
    return low <= year && year <= high;
}

static bool valid_height(const char *value) {
    int length = strlen(value);
    if (length < 2 || !is_digits(value, length - 2)) return false;
    int number = atoi(value);
    const char *unit = value + length - 2;
    if (strcmp(unit, "cm") == 0) return 150 <= number && number <= 193;
    if (strcmp(unit, "in") == 0) return 59 <= number && number <= 76;
    return false;
}

static bool valid_hair(const char *hair) {
    if (strlen(hair) != 7 || hair[0] != '#') return false;
    for (int i = 1; i < 7; i++) {
        if (strchr("0123456789abcdef", hair[i]) == NULL) return false;
    }
    return true;
}

static bool valid_eyes(const char *eyes) {
    const char *colours[] = {"amb", "blu", "brn", "gry", "grn", "hzl", "oth"};
    for (int i = 0; i < 7; i++) {
        if (strcmp(eyes, colours[i]) == 0) return true;
    }
    return false;
}

static bool valid_values(const char **passport) {
    return valid_year(passport[BYR], 1920, 2002)
        && valid_year(passport[IYR], 2010, 2020)
        && valid_year(passport[EYR], 2020, 2030)
        && valid_height(passport[HGT])
        && valid_hair(passport[HCL])
        && valid_eyes(passport[ECL])
        && strlen(passport[PID]) == 9 && is_digits(passport[PID], 9);
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int num_blocks;
    char **blocks = split_blocks(file_content, &num_blocks);
    for (int i = 0; i < num_blocks; i++) {
        // passport[i] = the value of REQUIRED[i], the other fields don't matter
        const char *passport[NUM_REQUIRED] = {NULL};
        for (char *field = strtok(blocks[i], " \n"); field != NULL; field = strtok(NULL, " \n")) {
            for (int j = 0; j < NUM_REQUIRED; j++) {
                if (strncmp(field, REQUIRED[j], 3) == 0) passport[j] = field + 4;
            }
        }

        bool complete = true;
        for (int j = 0; j < NUM_REQUIRED; j++) {
            if (passport[j] == NULL) complete = false;
        }
        if (complete) {
            part_1_res++;
            if (valid_values(passport)) part_2_res++;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
