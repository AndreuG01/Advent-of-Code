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

static void phase(int *signal, int size, int64_t *sums) {
    // The pattern of output i is blocks of i + 1 values: 0, 1, 0, -1.
    // With running sums, each block is a single subtraction
    sums[0] = 0;
    for (int i = 0; i < size; i++) sums[i + 1] = sums[i] + signal[i];
    for (int i = 0; i < size; i++) {
        int block = i + 1;
        int64_t total = 0;
        int sign = 1;
        for (int start = i; start < size; start += 2 * block) {
            int end = start + block < size ? start + block : size;
            total += sign * (sums[end] - sums[start]);
            sign = -sign;
        }
        signal[i] = (total < 0 ? -total : total) % 10;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    char part_1_res[9];
    char part_2_res[9] = "0";

    int size = strlen(file_content);
    int *signal = malloc(size * sizeof(int));
    int64_t *sums = malloc((size + 1) * sizeof(int64_t));
    for (int i = 0; i < size; i++) signal[i] = file_content[i] - '0';

    for (int i = 0; i < 100; i++) phase(signal, size, sums);
    for (int i = 0; i < 8; i++) part_1_res[i] = '0' + signal[i];
    part_1_res[8] = '\0';

    // The message is in the second half of the signal. There the pattern is only
    // zeros and then ones, so each digit is the sum of itself and all the next ones
    char offset_text[8] = {0};
    strncpy(offset_text, file_content, 7);
    int offset = atoi(offset_text);
    int total_size = size * 10000;
    if (total_size / 2 <= offset && offset < total_size) {
        int tail_size = total_size - offset;
        int *tail = malloc(tail_size * sizeof(int));
        for (int i = 0; i < tail_size; i++) tail[i] = file_content[(offset + i) % size] - '0';
        for (int i = 0; i < 100; i++) {
            for (int j = tail_size - 2; j >= 0; j--) tail[j] = (tail[j] + tail[j + 1]) % 10;
        }
        int length = tail_size < 8 ? tail_size : 8;
        for (int i = 0; i < length; i++) part_2_res[i] = '0' + tail[i];
        part_2_res[length] = '\0';
    }

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
