#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RULES 64
#define MAX_LENGTH 2048

typedef struct {
    char source[8];
    char target[64];
} Rule;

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

static Rule replacements[MAX_RULES];
static int num_rules = 0;

static int compare_strings(const void *a, const void *b) {
    return strcmp(*(char *const *)a, *(char *const *)b);
}

// Replaces the part of text at position, of the given size, by the new string
static void splice(char *result, const char *text, int position, int size, const char *new_text) {
    memcpy(result, text, position);
    strcpy(result + position, new_text);
    strcat(result, text + position + size);
}

static int fewest_steps(const char *molecule) {
    // Work backwards from the molecule to "e". Every way down takes the same number
    // of steps, but a greedy path can get stuck, so restart with a new order if it does
    Rule rules[MAX_RULES];
    memcpy(rules, replacements, sizeof(rules));
    srand(time(NULL));
    while (true) {
        for (int i = num_rules - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            Rule temp = rules[i];
            rules[i] = rules[j];
            rules[j] = temp;
        }
        char curr[MAX_LENGTH], next[MAX_LENGTH];
        strcpy(curr, molecule);
        int steps = 0;
        bool changed = true;
        while (strcmp(curr, "e") != 0 && changed) {
            changed = false;
            for (int i = 0; i < num_rules; i++) {
                char *found = strstr(curr, rules[i].target);
                if (found != NULL) {
                    splice(next, curr, found - curr, strlen(rules[i].target), rules[i].source);
                    strcpy(curr, next);
                    steps++;
                    changed = true;
                    break;
                }
            }
        }
        if (strcmp(curr, "e") == 0) return steps;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    char *molecule = NULL;
    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        Rule *rule = &replacements[num_rules];
        if (sscanf(line, "%7s => %63s", rule->source, rule->target) == 2) num_rules++;
        else molecule = line;
    }

    // C has no sets: keep every result, and sorting puts repeats side by side
    int size = strlen(molecule);
    char **molecules = malloc(sizeof(char *) * num_rules * size);
    int count = 0;
    for (int r = 0; r < num_rules; r++) {
        int source_size = strlen(replacements[r].source);
        for (char *found = strstr(molecule, replacements[r].source); found != NULL; found = strstr(found + 1, replacements[r].source)) {
            molecules[count] = malloc(MAX_LENGTH);
            splice(molecules[count++], molecule, found - molecule, source_size, replacements[r].target);
        }
    }
    qsort(molecules, count, sizeof(char *), compare_strings);
    int part_1_res = count > 0;
    for (int i = 1; i < count; i++) {
        if (strcmp(molecules[i], molecules[i - 1]) != 0) part_1_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", fewest_steps(molecule));
    return 0;
}
