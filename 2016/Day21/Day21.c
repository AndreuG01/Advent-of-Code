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

// Cuts the text in place, one string per line
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*count)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

#define MAX_WORDS 8
#define MAX_LENGTH 16

static int length;

static int index_of(const char *chars, char letter) {
    return strchr(chars, letter) - chars;
}

static void rotate_left(char *chars, int steps) {
    steps = (steps % length + length) % length;
    char old[MAX_LENGTH];
    memcpy(old, chars, length);
    for (int i = 0; i < length; i++) chars[i] = old[(i + steps) % length];
}

static void rotate_on_letter(char *chars, char letter) {
    int index = index_of(chars, letter);
    int steps = 1 + index + (index >= 4 ? 1 : 0);
    rotate_left(chars, -steps);
}

static void swap(char *chars, int x, int y) {
    char letter = chars[x];
    chars[x] = chars[y];
    chars[y] = letter;
}

static void move(char *chars, int from, int to) {
    char letter = chars[from];
    memmove(chars + from, chars + from + 1, length - from - 1);
    memmove(chars + to + 1, chars + to, length - to - 1);
    chars[to] = letter;
}

static void apply(char *chars, char **words) {
    if (strcmp(words[0], "swap") == 0 && strcmp(words[1], "position") == 0) {
        swap(chars, atoi(words[2]), atoi(words[5]));
    } else if (strcmp(words[0], "swap") == 0) {
        swap(chars, index_of(chars, words[2][0]), index_of(chars, words[5][0]));
    } else if (strcmp(words[0], "rotate") == 0 && strcmp(words[1], "based") == 0) {
        rotate_on_letter(chars, words[6][0]);
    } else if (strcmp(words[0], "rotate") == 0) {
        int steps = atoi(words[2]);
        rotate_left(chars, strcmp(words[1], "left") == 0 ? steps : -steps);
    } else if (strcmp(words[0], "reverse") == 0) {
        for (int x = atoi(words[2]), y = atoi(words[4]); x < y; x++, y--) swap(chars, x, y);
    } else {  // move
        move(chars, atoi(words[2]), atoi(words[5]));
    }
}

static void undo(char *chars, char **words) {
    if (strcmp(words[0], "rotate") == 0 && strcmp(words[1], "based") == 0) {
        // No direct inverse: look for the rotation that would have given this
        for (int steps = 0; steps < length; steps++) {
            char candidate[MAX_LENGTH + 1] = "";
            char rotated[MAX_LENGTH + 1] = "";
            memcpy(candidate, chars, length);
            rotate_left(candidate, steps);
            memcpy(rotated, candidate, length);
            rotate_on_letter(rotated, words[6][0]);
            if (memcmp(rotated, chars, length) == 0) {
                memcpy(chars, candidate, length);
                return;
            }
        }
    } else if (strcmp(words[0], "rotate") == 0) {
        int steps = atoi(words[2]);
        rotate_left(chars, strcmp(words[1], "left") == 0 ? -steps : steps);
        return;
    } else if (strcmp(words[0], "move") == 0) {
        move(chars, atoi(words[5]), atoi(words[2]));
        return;
    }
    apply(chars, words);  // swaps and reversals undo themselves
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_operations;
    char **lines = split_lines(file_content, &num_operations);

    // The example scrambles a shorter password
    bool is_example = strstr(argv[1], "example") != NULL;
    const char *password = is_example ? "abcde" : "abcdefgh";
    const char *scrambled = is_example ? "decab" : "fbgdceah";
    length = strlen(password);

    char *(*operations)[MAX_WORDS] = malloc(num_operations * sizeof(char *[MAX_WORDS]));
    for (int i = 0; i < num_operations; i++) {
        int num_words = 0;
        for (char *word = strtok(lines[i], " "); word != NULL; word = strtok(NULL, " ")) {
            operations[i][num_words++] = word;
        }
    }

    char part_1_res[MAX_LENGTH + 1];
    strcpy(part_1_res, password);
    for (int i = 0; i < num_operations; i++) apply(part_1_res, operations[i]);

    char part_2_res[MAX_LENGTH + 1];
    strcpy(part_2_res, scrambled);
    for (int i = num_operations - 1; i >= 0; i--) undo(part_2_res, operations[i]);

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %s\n", part_2_res);
    return 0;
}
