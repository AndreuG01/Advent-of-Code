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
    fclose(file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

typedef struct {
    bool immune_system;  // which army it belongs to
    long long units, hp, damage, initiative;
    int damage_type;
    uint32_t weak, immune;  // damage types as a bit mask
} Group;

// Damage types get a number the first time they are seen
static char type_names[32][32];
static int num_types = 0;

static int type_id(const char *name, size_t length) {
    for (int i = 0; i < num_types; i++) {
        if (strlen(type_names[i]) == length && strncmp(type_names[i], name, length) == 0) return i;
    }
    memcpy(type_names[num_types], name, length);
    return num_types++;
}

static uint32_t read_types(const char *text, const char *end) {
    // e.g. "cold, slashing"
    uint32_t types = 0;
    while (text < end) {
        const char *comma = strstr(text, ", ");
        if (comma == NULL || comma > end) comma = end;
        types |= (uint32_t)1 << type_id(text, comma - text);
        text = comma + 2;
    }
    return types;
}

static Group read_group(bool immune_system, const char *line) {
    Group group = {.immune_system = immune_system};

    long long values[4];
    int count = 0;
    for (const char *p = line; *p && count < 4;) {
        if (isdigit((unsigned char)*p)) {
            char *end;
            values[count++] = strtoll(p, &end, 10);
            p = end;
        } else {
            p++;
        }
    }
    group.units = values[0];
    group.hp = values[1];
    group.damage = values[2];
    group.initiative = values[3];

    const char *damage_end = strstr(line, " damage");
    const char *damage_start = damage_end;
    while (damage_start > line && damage_start[-1] != ' ') damage_start--;
    group.damage_type = type_id(damage_start, damage_end - damage_start);

    const char *traits = strchr(line, '(');
    if (traits != NULL) {
        const char *traits_end = strrchr(line, ')');
        traits++;
        while (traits < traits_end) {
            const char *trait_end = strstr(traits, "; ");
            if (trait_end == NULL || trait_end > traits_end) trait_end = traits_end;
            const char *types = strstr(traits, " to ") + 4;
            uint32_t mask = read_types(types, trait_end);
            if (strncmp(traits, "weak", 4) == 0) group.weak = mask;
            else group.immune = mask;
            traits = trait_end + 2;
        }
    }
    return group;
}

static long long effective_power(const Group *group) {
    return group->units * group->damage;
}

static long long damage_to(const Group *group, const Group *other) {
    uint32_t type = (uint32_t)1 << group->damage_type;
    if (other->immune & type) return 0;
    if (other->weak & type) return 2 * effective_power(group);
    return effective_power(group);
}

static Group *initial_groups;
static int num_initial;
static Group *groups;
static int num_groups;

static int selection_order(const void *a, const void *b) {
    const Group *first = &groups[*(const int *)a];
    const Group *second = &groups[*(const int *)b];
    long long difference = effective_power(second) - effective_power(first);
    if (difference == 0) difference = second->initiative - first->initiative;
    return difference < 0 ? -1 : difference > 0;
}

static int attack_order(const void *a, const void *b) {
    long long difference = groups[*(const int *)b].initiative - groups[*(const int *)a].initiative;
    return difference < 0 ? -1 : difference > 0;
}

static bool both_armies(void) {
    for (int i = 0; i < num_groups; i++) {
        if (groups[i].immune_system != groups[0].immune_system) return true;
    }
    return false;
}

// Is option a better target than current for this group?
static bool better_target(const Group *group, const Group *option, const Group *current) {
    if (damage_to(group, option) != damage_to(group, current)) {
        return damage_to(group, option) > damage_to(group, current);
    }
    if (effective_power(option) != effective_power(current)) {
        return effective_power(option) > effective_power(current);
    }
    return option->initiative > current->initiative;
}

// Returns 1 if the immune system wins, 0 if the infection does, -1 if nobody
// can win. Fills the units left
static int fight(long long boost, long long *units) {
    num_groups = num_initial;
    for (int i = 0; i < num_groups; i++) {
        groups[i] = initial_groups[i];
        if (groups[i].immune_system) groups[i].damage += boost;
    }

    int *order = malloc(num_initial * sizeof(int));
    int *targets = malloc(num_initial * sizeof(int));
    bool *chosen = malloc(num_initial * sizeof(bool));

    while (both_armies()) {
        // Target selection
        for (int i = 0; i < num_groups; i++) {
            order[i] = i;
            targets[i] = -1;
            chosen[i] = false;
        }
        qsort(order, num_groups, sizeof(int), selection_order);
        for (int i = 0; i < num_groups; i++) {
            Group *group = &groups[order[i]];
            int target = -1;
            for (int j = 0; j < num_groups; j++) {
                Group *other = &groups[j];
                if (other->immune_system == group->immune_system || chosen[j] || damage_to(group, other) == 0) continue;
                if (target < 0 || better_target(group, other, &groups[target])) target = j;
            }
            if (target >= 0) {
                targets[order[i]] = target;
                chosen[target] = true;
            }
        }

        // Attacking
        long long killed = 0;
        for (int i = 0; i < num_groups; i++) order[i] = i;
        qsort(order, num_groups, sizeof(int), attack_order);
        for (int i = 0; i < num_groups; i++) {
            Group *group = &groups[order[i]];
            if (group->units > 0 && targets[order[i]] >= 0) {
                Group *target = &groups[targets[order[i]]];
                long long losses = damage_to(group, target) / target->hp;
                if (losses > target->units) losses = target->units;
                target->units -= losses;
                killed += losses;
            }
        }

        // Neither side can hurt the other any more
        if (killed == 0) {
            free(order);
            free(targets);
            free(chosen);
            *units = 0;
            return -1;
        }

        int alive = 0;
        for (int i = 0; i < num_groups; i++) {
            if (groups[i].units > 0) groups[alive++] = groups[i];
        }
        num_groups = alive;
    }

    free(order);
    free(targets);
    free(chosen);
    *units = 0;
    for (int i = 0; i < num_groups; i++) *units += groups[i].units;
    return groups[0].immune_system;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long long part_1_res = 0;
    long long part_2_res = 0;

    int num_lines;
    char **lines = split_lines(file_content, &num_lines);
    initial_groups = malloc(num_lines * sizeof(Group));
    groups = malloc(num_lines * sizeof(Group));
    bool immune_system = false;
    for (int i = 0; i < num_lines; i++) {
        if (lines[i][0] == '\0') continue;
        if (strchr(lines[i], ':') != NULL) {
            immune_system = strncmp(lines[i], "Immune System", 13) == 0;
        } else {
            initial_groups[num_initial++] = read_group(immune_system, lines[i]);
        }
    }

    fight(0, &part_1_res);

    long long boost = 1;
    while (true) {
        long long units;
        if (fight(boost, &units) == 1) {
            part_2_res = units;
            break;
        }
        boost++;
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
