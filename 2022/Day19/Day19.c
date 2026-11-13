#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads the whole file, without the last line breaks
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
    while (size > 0 && (text[size - 1] == '\n' || text[size - 1] == '\r')) size--;
    text[size] = '\0';
    return text;
}

static int ore_ore, clay_ore, obsidian_ore, obsidian_clay, geode_ore, geode_obsidian;
static int max_ore;
static int best;

static int ceil_div(int a, int b) {
    return a <= 0 ? 0 : (a + b - 1) / b;
}

static int max(int a, int b) {
    return a > b ? a : b;
}

// Instead of going minute by minute, decide which robot to build next and jump to when it is ready.
// A geode robot is counted as all the geodes it will open, so geodes need no other state.
static void search(int time, int ore, int clay, int obsidian, int ore_robots, int clay_robots, int obsidian_robots, int geodes) {
    best = max(best, geodes);
    // Even building a geode robot every minute from now on would not be enough
    if (geodes + time * (time - 1) / 2 <= best) return;

    if (obsidian_robots > 0) {
        int wait = max(ceil_div(geode_ore - ore, ore_robots), ceil_div(geode_obsidian - obsidian, obsidian_robots)) + 1;
        if (wait < time) {
            search(time - wait, ore + ore_robots * wait - geode_ore, clay + clay_robots * wait,
                   obsidian + obsidian_robots * wait - geode_obsidian, ore_robots, clay_robots, obsidian_robots, geodes + time - wait);
        }
    }
    if (clay_robots > 0 && obsidian_robots < geode_obsidian) {
        int wait = max(ceil_div(obsidian_ore - ore, ore_robots), ceil_div(obsidian_clay - clay, clay_robots)) + 1;
        if (wait < time) {
            search(time - wait, ore + ore_robots * wait - obsidian_ore, clay + clay_robots * wait - obsidian_clay,
                   obsidian + obsidian_robots * wait, ore_robots, clay_robots, obsidian_robots + 1, geodes);
        }
    }
    // No need for more robots of a type than what can be spent in a minute
    if (clay_robots < obsidian_clay) {
        int wait = ceil_div(clay_ore - ore, ore_robots) + 1;
        if (wait < time) {
            search(time - wait, ore + ore_robots * wait - clay_ore, clay + clay_robots * wait,
                   obsidian + obsidian_robots * wait, ore_robots, clay_robots + 1, obsidian_robots, geodes);
        }
    }
    if (ore_robots < max_ore) {
        int wait = ceil_div(ore_ore - ore, ore_robots) + 1;
        if (wait < time) {
            search(time - wait, ore + ore_robots * wait - ore_ore, clay + clay_robots * wait,
                   obsidian + obsidian_robots * wait, ore_robots + 1, clay_robots, obsidian_robots, geodes);
        }
    }
}

static int most_geodes(const int *blueprint, int total_time) {
    ore_ore = blueprint[1];
    clay_ore = blueprint[2];
    obsidian_ore = blueprint[3];
    obsidian_clay = blueprint[4];
    geode_ore = blueprint[5];
    geode_obsidian = blueprint[6];
    max_ore = max(max(ore_ore, clay_ore), max(obsidian_ore, geode_ore));
    best = 0;

    search(total_time, 0, 0, 0, 1, 0, 0, 0);
    return best;
}

int main(int argc, char **argv) {
    char *text = read_file(argv[1]);

    // Every blueprint has 7 numbers, whatever the line breaks are
    int *nums = malloc((strlen(text) + 1) * sizeof(int));
    int num_nums = 0;
    for (char *c = text; *c;) {
        if (*c >= '0' && *c <= '9') nums[num_nums++] = strtol(c, &c, 10);
        else c++;
    }
    int num_blueprints = num_nums / 7;

    int part_1_res = 0;
    for (int i = 0; i < num_blueprints; i++) {
        part_1_res += nums[i * 7] * most_geodes(nums + i * 7, 24);
    }

    long long part_2_res = 1;
    for (int i = 0; i < 3 && i < num_blueprints; i++) {
        part_2_res *= most_geodes(nums + i * 7, 32);
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
