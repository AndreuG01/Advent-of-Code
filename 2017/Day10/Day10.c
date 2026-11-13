#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_input(const char *path) {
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
    while (size > 0 && isspace((unsigned char)content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

static void knot_round(int *marks, int size, const int *lengths, int count, int *position, int *skip) {
    for (int l = 0; l < count; l++) {
        int length = lengths[l];
        for (int i = 0; i < length / 2; i++) {
            int a = (*position + i) % size;
            int b = (*position + length - 1 - i) % size;
            int swap = marks[a];
            marks[a] = marks[b];
            marks[b] = swap;
        }
        *position = (*position + length + *skip) % size;
        (*skip)++;
    }
}

static void knot_hash(const char *text, char *hash_text) {
    int lengths[1024];
    int count = 0;
    for (int i = 0; text[i] != '\0'; i++) lengths[count++] = (unsigned char)text[i];
    int suffix[] = {17, 31, 73, 47, 23};
    for (int i = 0; i < 5; i++) lengths[count++] = suffix[i];

    int marks[256];
    for (int i = 0; i < 256; i++) marks[i] = i;
    int position = 0;
    int skip = 0;
    for (int round = 0; round < 64; round++) knot_round(marks, 256, lengths, count, &position, &skip);

    for (int block = 0; block < 16; block++) {
        int dense = 0;
        for (int i = 0; i < 16; i++) dense ^= marks[block * 16 + i];
        sprintf(hash_text + block * 2, "%02x", dense);
    }
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    // The example uses a list of 5 marks instead of 256
    int size = strstr(argv[1], "example") != NULL ? 5 : 256;

    char hash_text[33];
    knot_hash(file_content, hash_text); // before strtok cuts the text

    int lengths[1024];
    int count = 0;
    for (char *word = strtok(file_content, ","); word != NULL; word = strtok(NULL, ",")) {
        lengths[count++] = atoi(word);
    }
    int marks[256];
    for (int i = 0; i < size; i++) marks[i] = i;
    int position = 0;
    int skip = 0;
    knot_round(marks, size, lengths, count, &position, &skip);

    printf("Part 1 res: %d\n", marks[0] * marks[1]);
    printf("Part 2 res: %s\n", hash_text);
    return 0;
}
