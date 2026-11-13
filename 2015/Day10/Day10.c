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

// Runs in these sequences are never longer than 3, so a count takes one digit
static size_t look_and_say(const char *s, size_t size, char *new_str) {
    size_t length = 0;
    int count = 1;
    char val = s[0];
    for (size_t i = 1; i < size; i++) {
        if (s[i] == val) {
            count++;
        } else {
            length += sprintf(new_str + length, "%d%c", count, val);
            count = 1;
        }
        val = s[i];
    }
    length += sprintf(new_str + length, "%d%c", count, val);
    return length;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    file_content[strcspn(file_content, "\r\n")] = 0;

    size_t capacity = 64 * 1024 * 1024;
    char *seq = malloc(capacity);
    char *next = malloc(capacity);
    strcpy(seq, file_content);
    size_t size = strlen(seq);

    size_t part_1_res = 0;
    for (int i = 0; i < 50; i++) {
        size = look_and_say(seq, size, next);
        char *temp = seq;
        seq = next;
        next = temp;
        if (i == 39) part_1_res = size;
    }
    size_t part_2_res = size;

    printf("Part 1 res: %zu\n", part_1_res);
    printf("Part 2 res: %zu\n", part_2_res);
    return 0;
}
