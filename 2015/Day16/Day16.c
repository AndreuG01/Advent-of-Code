#include <stdbool.h>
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

static const char *elems[] = {"children", "cats", "samoyeds", "pomeranians", "akitas",
                              "vizslas", "goldfish", "trees", "cars", "perfumes"};
static const int target[] = {3, 7, 2, 3, 0, 0, 5, 3, 2, 1};

static int expected_of(const char *detect) {
    for (int i = 0; i < 10; i++) {
        if (strcmp(elems[i], detect) == 0) return target[i];
    }
    return -1;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    int i = 0;
    char *next_line;
    for (char *line = strtok_r(file_content, "\n", &next_line); line != NULL; line = strtok_r(NULL, "\n", &next_line)) {
        i++;
        bool matches = true;
        bool matches_2 = true;

        char *next_word;
        strtok_r(line, " :,", &next_word); // Sue
        strtok_r(NULL, " :,", &next_word); // her number
        char *detect;
        while ((detect = strtok_r(NULL, " :,", &next_word)) != NULL) {
            int val = atoi(strtok_r(NULL, " :,", &next_word));
            int expected = expected_of(detect);
            if (expected != val) matches = false;

            // Part 2: cats and trees are lower bounds, pomeranians and goldfish upper bounds
            if (strcmp(detect, "cats") == 0 || strcmp(detect, "trees") == 0) {
                if (val <= expected) matches_2 = false;
            } else if (strcmp(detect, "pomeranians") == 0 || strcmp(detect, "goldfish") == 0) {
                if (val >= expected) matches_2 = false;
            } else if (expected != val) {
                matches_2 = false;
            }
        }
        if (matches) part_1_res = i;
        if (matches_2) part_2_res = i;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
