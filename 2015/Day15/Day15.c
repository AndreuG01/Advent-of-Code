#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INGREDIENTS 8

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

static int multipliers[4][MAX_INGREDIENTS];
static int calories[MAX_INGREDIENTS];
static int num_elems = 0;
static long part_1_res = 0;
static long part_2_res = 0;

static void score(const int *amounts) {
    long curr_res = 1;
    for (int prop = 0; prop < 4; prop++) {
        long total = 0;
        for (int i = 0; i < num_elems; i++) total += multipliers[prop][i] * amounts[i];
        curr_res *= total < 0 ? 0 : total;
    }
    if (curr_res > part_1_res) part_1_res = curr_res;

    // Part 2: only cookies with exactly 500 calories
    int total_calories = 0;
    for (int i = 0; i < num_elems; i++) total_calories += calories[i] * amounts[i];
    if (total_calories == 500 && curr_res > part_2_res) part_2_res = curr_res;
}

static void combinations_sum(int *amounts, int index, int total) {
    if (index == num_elems - 1) {
        // The last value has to be whatever is left
        amounts[index] = total;
        score(amounts);
        return;
    }
    for (int first = 0; first <= total; first++) {
        amounts[index] = first;
        combinations_sum(amounts, index + 1, total - first);
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        sscanf(line, "%*[^:]: capacity %d, durability %d, flavor %d, texture %d, calories %d",
               &multipliers[0][num_elems], &multipliers[1][num_elems], &multipliers[2][num_elems],
               &multipliers[3][num_elems], &calories[num_elems]);
        num_elems++;
    }

    int amounts[MAX_INGREDIENTS];
    combinations_sum(amounts, 0, 100);

    printf("Part 1 res: %ld\n", part_1_res);
    printf("Part 2 res: %ld\n", part_2_res);
    return 0;
}
