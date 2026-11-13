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

static long long decompressed_length(const char *text, long size, bool recursive) {
    // Only the length is needed: the decompressed text itself would be too big
    long long length = 0;
    long i = 0;
    while (i < size) {
        if (text[i] == '(') {
            int count, times;
            sscanf(text + i + 1, "%dx%d", &count, &times);
            long end = strchr(text + i, ')') - text;
            if (recursive) {
                long available = size - end - 1 < count ? size - end - 1 : count;
                length += times * decompressed_length(text + end + 1, available, true);
            } else {
                length += (long long)times * count;
            }
            i = end + 1 + count;
        } else {
            length++;
            i++;
        }
    }
    return length;
}

int main(int argc, char **argv) {
    char *text = read_file(argv[1]);

    // Whitespace is ignored
    long size = 0;
    for (char *c = text; *c; c++) {
        if (!isspace((unsigned char)*c)) text[size++] = *c;
    }
    text[size] = '\0';

    long long part_1_res = decompressed_length(text, size, false);
    long long part_2_res = decompressed_length(text, size, true);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
