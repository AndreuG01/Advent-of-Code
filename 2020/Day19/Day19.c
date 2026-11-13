#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 256
#define MAX_OPTIONS 2
#define MAX_OPTION_SIZE 3
#define MAX_MESSAGE 128

// The whole file, without the whitespace at the end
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
    fclose(file);
    while (size > 0 && isspace((unsigned char) content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

// Cuts the text at every newline and returns the lines
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*count)++] = c + 1;
        }
    }
    return lines;
}

// A rule is a letter, or a list of options, each a list of rule numbers
typedef struct {
    char letter;
    int num_options;
    int option_sizes[MAX_OPTIONS];
    int options[MAX_OPTIONS][MAX_OPTION_SIZE];
} Rule;

static Rule rules[MAX_RULES];

// Marks in ends every position where the rule can end when it starts at pos
static void match(int number, const char *message, int length, int pos, bool *ends) {
    if (pos >= length) return;
    const Rule *rule = &rules[number];
    if (rule->letter) {
        if (message[pos] == rule->letter) ends[pos + 1] = true;
        return;
    }

    for (int i = 0; i < rule->num_options; i++) {
        bool positions[MAX_MESSAGE + 2] = {false};
        positions[pos] = true;
        for (int j = 0; j < rule->option_sizes[i]; j++) {
            bool next[MAX_MESSAGE + 2] = {false};
            for (int start = pos; start <= length; start++) {
                if (positions[start]) match(rule->options[i][j], message, length, start, next);
            }
            memcpy(positions, next, sizeof(next));
        }
        for (int end = pos; end <= length; end++) {
            if (positions[end]) ends[end] = true;
        }
    }
}

static int count_valid(char **messages, int count) {
    int res = 0;
    for (int i = 0; i < count; i++) {
        bool ends[MAX_MESSAGE + 2] = {false};
        int length = strlen(messages[i]);
        match(0, messages[i], length, 0, ends);
        if (ends[length]) res++;
    }
    return res;
}

static void set_rule(int number, int num_options, const int sizes[], int options[][MAX_OPTION_SIZE]) {
    rules[number].num_options = num_options;
    for (int i = 0; i < num_options; i++) {
        rules[number].option_sizes[i] = sizes[i];
        memcpy(rules[number].options[i], options[i], sizeof(options[i]));
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    char *messages_block = strstr(file_content, "\n\n");
    *messages_block = '\0';
    messages_block += 2;

    int num_messages;
    char **messages = split_lines(messages_block, &num_messages);

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    for (int i = 0; i < num_lines; i++) {
        char *body = strstr(lines[i], ": ");
        *body = '\0';
        body += 2;
        Rule *rule = &rules[atoi(lines[i])];
        if (body[0] == '"') {
            rule->letter = body[1];
            continue;
        }
        rule->num_options = 1;
        for (char *text = strtok(body, " "); text != NULL; text = strtok(NULL, " ")) {
            if (text[0] == '|') {
                rule->num_options++;
            } else {
                int option = rule->num_options - 1;
                rule->options[option][rule->option_sizes[option]++] = atoi(text);
            }
        }
    }

    int part_1_res = count_valid(messages, num_messages);

    // Part 2: the loops are fine, because every rule uses at least one letter
    // before going back to itself, so the matching always ends
    set_rule(8, 2, (int[]) {1, 2}, (int[][MAX_OPTION_SIZE]) {{42}, {42, 8}});
    set_rule(11, 2, (int[]) {2, 3}, (int[][MAX_OPTION_SIZE]) {{42, 31}, {42, 11, 31}});
    int part_2_res = count_valid(messages, num_messages);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
