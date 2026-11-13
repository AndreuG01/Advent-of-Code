#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **read_lines(const char *path, int *num_lines) {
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
    while (size > 0 && content[size - 1] == '\n') size--;
    content[size] = '\0';

    int capacity = 1;
    for (long i = 0; i < size; i++) {
        if (content[i] == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = content;
    while (1) {
        lines[(*num_lines)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

#define BLOCK_LENGTH 18
#define NUM_DIGITS 14

static int last_number(const char *line) {
    return atoi(strrchr(line, ' ') + 1);
}

static void find_model_number(char **file_content, int largest, char *number) {
    // The program is 14 almost equal blocks, one per digit, that use z as a stack of base 26 numbers.
    // Blocks with "div z 1" push digit + C. Blocks with "div z 26" pop it, and z only ends at 0 if
    // every one of them finds digit = previous digit + C + B, with B from "add x B" and C from "add y C".
    int digits[NUM_DIGITS] = {0};
    int stack[NUM_DIGITS][2];
    int top = 0;
    for (int i = 0; i < NUM_DIGITS; i++) {
        int divide = last_number(file_content[i * BLOCK_LENGTH + 4]);
        int b = last_number(file_content[i * BLOCK_LENGTH + 5]);
        int c = last_number(file_content[i * BLOCK_LENGTH + 15]);
        if (divide == 1) {
            stack[top][0] = i;
            stack[top][1] = c;
            top++;
        } else {
            top--;
            int previous = stack[top][0];
            int difference = stack[top][1] + b;  // digits[i] = digits[previous] + difference
            if (largest) digits[previous] = 9 - difference < 9 ? 9 - difference : 9;
            else digits[previous] = 1 - difference > 1 ? 1 - difference : 1;
            digits[i] = digits[previous] + difference;
        }
    }
    for (int i = 0; i < NUM_DIGITS; i++) number[i] = '0' + digits[i];
    number[NUM_DIGITS] = '\0';
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    char part_1_res[NUM_DIGITS + 1];
    char part_2_res[NUM_DIGITS + 1];
    find_model_number(file_content, 1, part_1_res);
    find_model_number(file_content, 0, part_2_res);

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
