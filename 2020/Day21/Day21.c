#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAMES 1024
#define MAX_ALLERGENS 32
#define MAX_FOODS 128
#define MAX_FOOD_SIZE 256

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

static const char *ingredient_names[MAX_NAMES];
static int num_ingredients = 0;
static const char *allergen_names[MAX_ALLERGENS];
static int num_allergens = 0;

// The position of the name in the list, adding it the first time
static int name_id(const char **names, int *count, const char *name) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(names[i], name) == 0) return i;
    }
    names[*count] = name;
    return (*count)++;
}

static int compare_allergens(const void *a, const void *b) {
    return strcmp(allergen_names[*(const int *) a], allergen_names[*(const int *) b]);
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;

    static int foods[MAX_FOODS][MAX_FOOD_SIZE];
    int food_sizes[MAX_FOODS];
    // candidates[a][i]: an allergen can only be in the ingredients that all its foods share
    static bool candidates[MAX_ALLERGENS][MAX_NAMES];
    bool started[MAX_ALLERGENS] = {false};

    // Two passes: the ingredients of all the foods have to be known first
    int num_foods;
    char **lines = split_lines(file_content, &num_foods);
    char *allergen_texts[MAX_FOODS];
    for (int i = 0; i < num_foods; i++) {
        // e.g. "mxmxvkd kfcds sqjhc nhms (contains dairy, fish)"
        char *allergens = strstr(lines[i], " (contains ");
        *allergens = '\0';
        allergen_texts[i] = allergens + strlen(" (contains ");
        allergen_texts[i][strlen(allergen_texts[i]) - 1] = '\0';  // the ")"

        food_sizes[i] = 0;
        for (char *name = strtok(lines[i], " "); name != NULL; name = strtok(NULL, " ")) {
            foods[i][food_sizes[i]++] = name_id(ingredient_names, &num_ingredients, name);
        }
    }

    for (int i = 0; i < num_foods; i++) {
        bool in_food[MAX_NAMES] = {false};
        for (int j = 0; j < food_sizes[i]; j++) {
            in_food[foods[i][j]] = true;
        }
        for (char *name = strtok(allergen_texts[i], ", "); name != NULL; name = strtok(NULL, ", ")) {
            int allergen = name_id(allergen_names, &num_allergens, name);
            for (int ingredient = 0; ingredient < num_ingredients; ingredient++) {
                if (started[allergen]) candidates[allergen][ingredient] &= in_food[ingredient];
                else candidates[allergen][ingredient] = in_food[ingredient];
            }
            started[allergen] = true;
        }
    }

    bool dangerous[MAX_NAMES] = {false};
    for (int allergen = 0; allergen < num_allergens; allergen++) {
        for (int ingredient = 0; ingredient < num_ingredients; ingredient++) {
            if (candidates[allergen][ingredient]) dangerous[ingredient] = true;
        }
    }
    for (int i = 0; i < num_foods; i++) {
        for (int j = 0; j < food_sizes[i]; j++) {
            if (!dangerous[foods[i][j]]) part_1_res++;
        }
    }

    // Part 2: an allergen with only one ingredient left takes it from the others
    int found[MAX_ALLERGENS];
    int num_found = 0;
    while (num_found < num_allergens) {
        for (int allergen = 0; allergen < num_allergens; allergen++) {
            int options = 0;
            int ingredient = 0;
            for (int i = 0; i < num_ingredients; i++) {
                if (candidates[allergen][i]) {
                    options++;
                    ingredient = i;
                }
            }
            if (options == 1) {
                found[allergen] = ingredient;
                num_found++;
                for (int other = 0; other < num_allergens; other++) {
                    candidates[other][ingredient] = false;
                }
            }
        }
    }

    int order[MAX_ALLERGENS];
    for (int i = 0; i < num_allergens; i++) order[i] = i;
    qsort(order, num_allergens, sizeof(int), compare_allergens);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: ");
    for (int i = 0; i < num_allergens; i++) {
        printf("%s%s", i > 0 ? "," : "", ingredient_names[found[order[i]]]);
    }
    printf("\n");
    return 0;
}
