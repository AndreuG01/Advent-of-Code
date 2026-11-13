#include <ctype.h>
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
    char *text = malloc(size + 1);
    size = fread(text, 1, size, file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

static char *dragon(const char *start, long length) {
    long size = strlen(start);
    char *data = malloc(2 * (length + size) + 2);
    memcpy(data, start, size);
    while (size < length) {
        data[size] = '0';
        for (long i = 0; i < size; i++) data[size + 1 + i] = data[size - 1 - i] == '0' ? '1' : '0';
        size = 2 * size + 1;
    }
    return data;
}

static char *checksum(const char *data, long length) {
    // Each round halves the length until it's odd, so a checksum character comes
    // from a chunk of size 2^rounds: it's 1 when the chunk has an even number of 1s
    long chunk = 1;
    while ((length / chunk) % 2 == 0) chunk *= 2;

    char *res = malloc(length / chunk + 1);
    long size = 0;
    for (long start = 0; start < length; start += chunk) {
        int ones = 0;
        for (long i = start; i < start + chunk; i++) ones += data[i] == '1';
        res[size++] = ones % 2 == 0 ? '1' : '0';
    }
    res[size] = '\0';
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    // The example fills a smaller disk
    long length = strstr(argv[1], "example") != NULL ? 20 : 272;
    long big_length = 35651584;
    char *part_1_res = checksum(dragon(file_content, length), length);
    char *part_2_res = checksum(dragon(file_content, big_length), big_length);

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
