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

#define LETTERS 26

static long long score(long long pair_occurrences[LETTERS][LETTERS], char last_letter) {
    // Every letter is the first of a pair, except the last letter of the polymer, which never changes
    long long letter_occurrences[LETTERS] = {0};
    letter_occurrences[last_letter - 'A'] = 1;
    for (int first = 0; first < LETTERS; first++) {
        for (int second = 0; second < LETTERS; second++) letter_occurrences[first] += pair_occurrences[first][second];
    }
    long long most = 0;
    long long least = -1;
    for (int i = 0; i < LETTERS; i++) {
        if (letter_occurrences[i] == 0) continue;
        if (letter_occurrences[i] > most) most = letter_occurrences[i];
        if (least == -1 || letter_occurrences[i] < least) least = letter_occurrences[i];
    }
    return most - least;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    char *polymer_template = file_content[0];
    int length = strlen(polymer_template);

    // Each rule "AB -> C" is kept at intersection_rules[A][B]
    int intersection_rules[LETTERS][LETTERS];
    for (int i = 2; i < num_lines; i++) {
        char *line = file_content[i];
        intersection_rules[line[0] - 'A'][line[1] - 'A'] = line[6] - 'A';
    }

    // The polymer doubles each step, so only count how many times each pair appears
    long long pair_occurrences[LETTERS][LETTERS] = {{0}};
    for (int j = 0; j < length - 1; j++) {
        pair_occurrences[polymer_template[j] - 'A'][polymer_template[j + 1] - 'A']++;
    }

    long long part_1_res = 0;
    for (int i = 0; i < 40; i++) {
        long long new_occurrences[LETTERS][LETTERS] = {{0}};
        for (int first = 0; first < LETTERS; first++) {
            for (int second = 0; second < LETTERS; second++) {
                long long count = pair_occurrences[first][second];
                if (count == 0) continue;
                int inserted = intersection_rules[first][second];
                new_occurrences[first][inserted] += count;
                new_occurrences[inserted][second] += count;
            }
        }
        memcpy(pair_occurrences, new_occurrences, sizeof(pair_occurrences));
        if (i == 9) part_1_res = score(pair_occurrences, polymer_template[length - 1]);
    }

    long long part_2_res = score(pair_occurrences, polymer_template[length - 1]);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
