#include <ctype.h>
#include <inttypes.h>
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
    char *content = malloc(size + 1);
    size = fread(content, 1, size, file);
    content[size] = '\0';
    fclose(file);
    return content;
}

static char *read_input(const char *path) {
    char *content = read_file(path);
    size_t size = strlen(content);
    while (size > 0 && isspace((unsigned char)content[size - 1])) content[--size] = '\0';
    return content;
}

#define MAX_CHEMICALS 128
#define MAX_INGREDIENTS 16

typedef struct {
    int64_t quantity;
    int chemical;
} Amount;

// reactions[chemical] = what one run of its reaction makes and needs
typedef struct {
    int64_t quantity;
    Amount needed[MAX_INGREDIENTS];
    int needed_count;
} Reaction;

static char names[MAX_CHEMICALS][16];
static int name_count = 0;
static Reaction reactions[MAX_CHEMICALS];

static int chemical_id(const char *name) {
    for (int i = 0; i < name_count; i++) {
        if (strcmp(names[i], name) == 0) return i;
    }
    strcpy(names[name_count], name);
    return name_count++;
}

static Amount parse_amount(const char *text) {
    Amount amount;
    char name[16];
    sscanf(text, "%" SCNd64 " %15s", &amount.quantity, name);
    amount.chemical = chemical_id(name);
    return amount;
}

static int64_t ore_for(int64_t fuel, int ore_id, int fuel_id) {
    int64_t ore = 0;
    int64_t leftovers[MAX_CHEMICALS] = {0};
    int capacity = 1024;
    Amount *pending = malloc(capacity * sizeof(Amount));
    int count = 0;
    pending[count++] = (Amount){fuel, fuel_id};
    while (count > 0) {
        Amount current = pending[--count];
        int64_t amount = current.quantity;
        int chemical = current.chemical;
        if (chemical == ore_id) {
            ore += amount;
            continue;
        }
        int64_t used = amount < leftovers[chemical] ? amount : leftovers[chemical];
        leftovers[chemical] -= used;
        amount -= used;
        if (amount == 0) continue;
        Reaction *reaction = &reactions[chemical];
        int64_t times = (amount + reaction->quantity - 1) / reaction->quantity;
        leftovers[chemical] += times * reaction->quantity - amount;
        for (int i = 0; i < reaction->needed_count; i++) {
            if (count == capacity) {
                capacity *= 2;
                pending = realloc(pending, capacity * sizeof(Amount));
            }
            pending[count++] = (Amount){reaction->needed[i].quantity * times, reaction->needed[i].chemical};
        }
    }
    free(pending);
    return ore;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int ore_id = chemical_id("ORE");
    int fuel_id = chemical_id("FUEL");

    char *line_end;
    for (char *line = strtok_r(file_content, "\n", &line_end); line != NULL; line = strtok_r(NULL, "\n", &line_end)) {
        char *result = strstr(line, " => ");
        *result = '\0';
        Amount made = parse_amount(result + 4);
        Reaction *reaction = &reactions[made.chemical];
        reaction->quantity = made.quantity;
        char *ingredient_end;
        for (char *ingredient = strtok_r(line, ",", &ingredient_end); ingredient != NULL; ingredient = strtok_r(NULL, ",", &ingredient_end)) {
            reaction->needed[reaction->needed_count++] = parse_amount(ingredient);
        }
    }

    int64_t part_1_res = ore_for(1, ore_id, fuel_id);

    // The ore grows with the fuel, so binary search the most fuel we can pay for
    int64_t available = 1000000000000;
    int64_t low = 1;
    int64_t high = available;
    while (low < high) {
        int64_t middle = (low + high + 1) / 2;
        if (ore_for(middle, ore_id, fuel_id) <= available) low = middle;
        else high = middle - 1;
    }
    int64_t part_2_res = low;

    printf("Part 1 res: %" PRId64 "\n", part_1_res);
    printf("Part 2 res: %" PRId64 "\n", part_2_res);
    return 0;
}
