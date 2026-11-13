#include <ctype.h>
#include <stdbool.h>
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

static char **split_lines(char *content, int *count) {
    char **lines = NULL;
    *count = 0;
    for (char *line = strtok(content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        lines = realloc(lines, (*count + 1) * sizeof(char *));
        lines[(*count)++] = line;
    }
    return lines;
}

static bool all_different(char **words, int count) {
    for (int a = 0; a < count; a++) {
        for (int b = a + 1; b < count; b++) {
            if (strcmp(words[a], words[b]) == 0) return false;
        }
    }
    return true;
}

static int compare_letters(const void *a, const void *b) {
    return *(const char *)a - *(const char *)b;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int line_count;
    char **lines = split_lines(file_content, &line_count);
    for (int line = 0; line < line_count; line++) {
        char *words[64];
        int count = 0;
        for (char *word = strtok(lines[line], " "); word != NULL; word = strtok(NULL, " ")) {
            words[count++] = word;
        }
        if (all_different(words, count)) part_1_res++;

        // Anagrams have the same letters once sorted
        for (int i = 0; i < count; i++) qsort(words[i], strlen(words[i]), 1, compare_letters);
        if (all_different(words, count)) part_2_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
