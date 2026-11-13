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

static char closing_character(char opening) {
    switch (opening) {
        case '[': return ']';
        case '(': return ')';
        case '<': return '>';
        default: return '}';
    }
}

static int corrupted_score(char closing) {
    switch (closing) {
        case ')': return 3;
        case ']': return 57;
        case '}': return 1197;
        default: return 25137;
    }
}

static int closing_score(char closing) {
    switch (closing) {
        case ')': return 1;
        case ']': return 2;
        case '}': return 3;
        default: return 4;
    }
}

static int compare_scores(const void *first, const void *second) {
    long long a = *(const long long *)first;
    long long b = *(const long long *)second;
    return (a > b) - (a < b);
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    long long part_1_res = 0;
    long long *score_list = malloc(num_lines * sizeof(long long));
    int amount = 0;

    for (int i = 0; i < num_lines; i++) {
        char *line = file_content[i];
        char *stack = malloc(strlen(line) + 1);
        int top = 0;
        int corrupted = 0;
        for (char *character = line; *character != '\0'; character++) {
            if (strchr("[(<{", *character) != NULL) {
                // If the character is not a closing character, push it to the stack
                stack[top++] = *character;
            } else if (closing_character(stack[--top]) != *character) {
                // The top character does not close the chunk
                part_1_res += corrupted_score(*character);
                corrupted = 1;
                break;
            }
        }

        if (!corrupted) {
            long long total_score = 0;
            while (top > 0) total_score = total_score * 5 + closing_score(closing_character(stack[--top]));
            score_list[amount++] = total_score;
        }
        free(stack);
    }

    qsort(score_list, amount, sizeof(long long), compare_scores);
    long long part_2_res = score_list[amount / 2];

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
