#include <ctype.h>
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
    char kind;
    int pos;
    int attack;
    int hp;
} Unit;

static char **lines;
static int num_rows;
static int width;
static int num_cells;

static bool *walls;
static bool *occupied;
static int *queue;

// A position is row * width + column, so comparing them is comparing in reading order
static void neighbours(int pos, int around[4]) {
    around[0] = pos - width;  // also in reading order
    around[1] = pos - 1;
    around[2] = pos + 1;
    around[3] = pos + width;
}

static bool is_adjacent(int a, int b) {
    int around[4];
    neighbours(a, around);
    for (int i = 0; i < 4; i++) {
        if (around[i] == b) return true;
    }
    return false;
}

// -1 marks the positions that can't be reached
static void distances_from(int start, int *distances) {
    for (int i = 0; i < num_cells; i++) distances[i] = -1;
    distances[start] = 0;
    int head = 0;
    int tail = 0;
    queue[tail++] = start;
    while (head < tail) {
        int curr = queue[head++];
        int around[4];
        neighbours(curr, around);
        for (int i = 0; i < 4; i++) {
            int pos = around[i];
            if (!walls[pos] && !occupied[pos] && distances[pos] < 0) {
                distances[pos] = distances[curr] + 1;
                queue[tail++] = pos;
            }
        }
    }
}

static void move(Unit *unit, Unit **enemies, int num_enemies) {
    for (int i = 0; i < num_enemies; i++) {
        if (is_adjacent(unit->pos, enemies[i]->pos)) return;
    }

    int *distances = malloc(num_cells * sizeof(int));
    distances_from(unit->pos, distances);

    // Nearest square, the first in reading order if tied
    int chosen = -1;
    for (int i = 0; i < num_enemies; i++) {
        int around[4];
        neighbours(enemies[i]->pos, around);
        for (int j = 0; j < 4; j++) {
            int pos = around[j];
            if (walls[pos] || occupied[pos] || distances[pos] < 0) continue;
            if (chosen < 0 || distances[pos] < distances[chosen]
                || (distances[pos] == distances[chosen] && pos < chosen)) {
                chosen = pos;
            }
        }
    }
    if (chosen >= 0) {
        // The first step in reading order among those on a shortest path
        int *back = distances;
        distances_from(chosen, back);
        int around[4];
        neighbours(unit->pos, around);
        int step = -1;
        for (int i = 0; i < 4; i++) {
            int pos = around[i];
            if (back[pos] < 0) continue;
            if (step < 0 || back[pos] < back[step] || (back[pos] == back[step] && pos < step)) step = pos;
        }

        occupied[unit->pos] = false;
        occupied[step] = true;
        unit->pos = step;
    }
    free(distances);
}

static int by_position(const void *a, const void *b) {
    return ((const Unit *)a)->pos - ((const Unit *)b)->pos;
}

// Returns the outcome, and fills whether any elf died
static int battle(int elf_attack, bool *elf_died) {
    memset(walls, 0, num_cells * sizeof(bool));
    Unit *units = malloc(num_cells * sizeof(Unit));
    Unit **enemies = malloc(num_cells * sizeof(Unit *));
    int num_units = 0;
    int num_elves = 0;
    for (int r = 0; r < num_rows; r++) {
        for (int c = 0; lines[r][c]; c++) {
            int pos = r * width + c;
            char cell = lines[r][c];
            if (cell == '#') {
                walls[pos] = true;
            } else if (cell == 'E') {
                units[num_units++] = (Unit){'E', pos, elf_attack, 200};
                num_elves++;
            } else if (cell == 'G') {
                units[num_units++] = (Unit){'G', pos, 3, 200};
            }
        }
    }

    int rounds = 0;
    while (true) {
        qsort(units, num_units, sizeof(Unit), by_position);
        memset(occupied, 0, num_cells * sizeof(bool));
        for (int i = 0; i < num_units; i++) occupied[units[i].pos] = true;

        for (int i = 0; i < num_units; i++) {
            Unit *unit = &units[i];
            if (unit->hp <= 0) continue;

            int num_enemies = 0;
            for (int j = 0; j < num_units; j++) {
                if (units[j].kind != unit->kind && units[j].hp > 0) enemies[num_enemies++] = &units[j];
            }
            if (num_enemies == 0) {
                int total_hp = 0;
                int elves_alive = 0;
                for (int j = 0; j < num_units; j++) {
                    if (units[j].hp > 0) {
                        total_hp += units[j].hp;
                        elves_alive += units[j].kind == 'E';
                    }
                }
                *elf_died = elves_alive < num_elves;
                free(units);
                free(enemies);
                return rounds * total_hp;
            }

            move(unit, enemies, num_enemies);

            Unit *target = NULL;
            for (int j = 0; j < num_enemies; j++) {
                Unit *enemy = enemies[j];
                if (!is_adjacent(unit->pos, enemy->pos)) continue;
                if (target == NULL || enemy->hp < target->hp
                    || (enemy->hp == target->hp && enemy->pos < target->pos)) {
                    target = enemy;
                }
            }
            if (target != NULL) {
                target->hp -= unit->attack;
                if (target->hp <= 0) occupied[target->pos] = false;
            }
        }

        int alive = 0;
        for (int i = 0; i < num_units; i++) {
            if (units[i].hp > 0) units[alive++] = units[i];
        }
        num_units = alive;
        rounds++;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    lines = split_lines(file_content, &num_rows);
    width = strlen(lines[0]);
    num_cells = num_rows * width;
    walls = malloc(num_cells * sizeof(bool));
    occupied = malloc(num_cells * sizeof(bool));
    queue = malloc(num_cells * sizeof(int));

    bool elf_died;
    part_1_res = battle(3, &elf_died);

    // The lowest attack power that lets the elves win without losses
    int elf_attack = 4;
    while (true) {
        int outcome = battle(elf_attack, &elf_died);
        if (!elf_died) {
            part_2_res = outcome;
            break;
        }
        elf_attack++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
