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

#define MAX_LENGTH 256

// A number is stored as its regular numbers in order, each with its depth
typedef struct {
    int value, depth;
} Regular;

typedef struct {
    Regular items[MAX_LENGTH];
    int length;
} Number;

static Number parse_number(const char *line) {
    Number number = {.length = 0};
    int depth = 0;
    for (; *line != '\0'; line++) {
        if (*line == '[') depth++;
        else if (*line == ']') depth--;
        else if (*line != ',') number.items[number.length++] = (Regular){*line - '0', depth};
    }
    return number;
}

static int explode(Number *number) {
    Regular *items = number->items;
    for (int i = 0; i < number->length - 1; i++) {
        if (items[i].depth > 4) {
            int left = items[i].value;
            int right = items[i + 1].value;
            if (i > 0) items[i - 1].value += left;
            if (i + 2 < number->length) items[i + 2].value += right;
            items[i] = (Regular){0, 4};
            memmove(&items[i + 1], &items[i + 2], (number->length - i - 2) * sizeof(Regular));
            number->length--;
            return 1;
        }
    }
    return 0;
}

static int split(Number *number) {
    Regular *items = number->items;
    for (int i = 0; i < number->length; i++) {
        if (items[i].value >= 10) {
            int value = items[i].value;
            int depth = items[i].depth;
            memmove(&items[i + 2], &items[i + 1], (number->length - i - 1) * sizeof(Regular));
            items[i] = (Regular){value / 2, depth + 1};
            items[i + 1] = (Regular){value - value / 2, depth + 1};
            number->length++;
            return 1;
        }
    }
    return 0;
}

static Number add(const Number *first, const Number *second) {
    Number number = {.length = 0};
    for (int i = 0; i < first->length; i++) {
        number.items[number.length++] = (Regular){first->items[i].value, first->items[i].depth + 1};
    }
    for (int i = 0; i < second->length; i++) {
        number.items[number.length++] = (Regular){second->items[i].value, second->items[i].depth + 1};
    }
    // Explodes always go first, splits only when there is nothing to explode
    while (explode(&number) || split(&number)) {
    }
    return number;
}

static int magnitude(Number number) {
    Regular *items = number.items;
    while (number.length > 1) {
        // The deepest numbers always come in pairs
        int deepest = 0;
        for (int i = 0; i < number.length; i++) {
            if (items[i].depth > deepest) deepest = items[i].depth;
        }
        for (int i = 0; i < number.length - 1; i++) {
            if (items[i].depth == deepest && items[i + 1].depth == deepest) {
                items[i] = (Regular){3 * items[i].value + 2 * items[i + 1].value, deepest - 1};
                memmove(&items[i + 1], &items[i + 2], (number.length - i - 2) * sizeof(Regular));
                number.length--;
                break;
            }
        }
    }
    return items[0].value;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    Number *numbers = malloc(num_lines * sizeof(Number));
    for (int i = 0; i < num_lines; i++) numbers[i] = parse_number(file_content[i]);

    Number total = numbers[0];
    for (int i = 1; i < num_lines; i++) total = add(&total, &numbers[i]);

    int part_1_res = magnitude(total);
    int part_2_res = 0;
    for (int i = 0; i < num_lines; i++) {
        for (int j = 0; j < num_lines; j++) {
            if (i == j) continue;
            int value = magnitude(add(&numbers[i], &numbers[j]));
            if (value > part_2_res) part_2_res = value;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
