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

static char **split_lines(char *content, int *count) {
    char **lines = NULL;
    *count = 0;
    for (char *line = strtok(content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        lines = realloc(lines, (*count + 1) * sizeof(char *));
        lines[(*count)++] = line;
    }
    return lines;
}

typedef struct {
    int write, move, next_state;
} Rule;

static char *last_word(char *line) {
    int end = strlen(line);
    while (end > 0 && (line[end - 1] == '.' || line[end - 1] == ':')) line[--end] = '\0';
    return strrchr(line, ' ') + 1;
}

static Rule parse_rule(char **lines) {
    Rule rule;
    rule.write = atoi(last_word(lines[0]));
    rule.move = strcmp(last_word(lines[1]), "right") == 0 ? 1 : -1;
    rule.next_state = last_word(lines[2])[0] - 'A';
    return rule;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    // strtok skips the empty lines, so each state takes exactly 9 lines
    int count;
    char **lines = split_lines(file_content, &count);
    int state = last_word(lines[0])[0] - 'A';
    int steps;
    sscanf(lines[1], "Perform a diagnostic checksum after %d steps", &steps);

    // rules[state][value] = (value to write, cursor movement, next state)
    Rule rules[26][2];
    for (int i = 2; i + 9 <= count; i += 9) {
        int name = last_word(lines[i])[0] - 'A';
        rules[name][0] = parse_rule(&lines[i + 2]);
        rules[name][1] = parse_rule(&lines[i + 6]);
    }

    // The cursor moves one slot a step, so it can't leave this tape
    char *tape = calloc(2 * (size_t)steps + 1, 1);
    int cursor = steps;
    for (int i = 0; i < steps; i++) {
        Rule rule = rules[state][(int)tape[cursor]];
        tape[cursor] = rule.write;
        cursor += rule.move;
        state = rule.next_state;
    }

    int part_1_res = 0;
    for (size_t i = 0; i < 2 * (size_t)steps + 1; i++) part_1_res += tape[i];
    int part_2_res = 0;

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
