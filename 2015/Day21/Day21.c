#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int cost, damage, armor;
} Item;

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

static int hit(int damage, int armor) {
    return damage - armor > 1 ? damage - armor : 1;
}

static bool player_wins(int player_hp, int player_damage, int player_armor, int boss_hp, int boss_damage, int boss_armor) {
    while (true) {
        boss_hp -= hit(player_damage, boss_armor);
        if (boss_hp <= 0) return true;
        player_hp -= hit(boss_damage, player_armor);
        if (player_hp <= 0) return false;
    }
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int boss_hp, boss_damage, boss_armor;
    sscanf(file_content, "Hit Points: %d Damage: %d Armor: %d", &boss_hp, &boss_damage, &boss_armor);

    Item weapons[] = {{8, 4, 0}, {10, 5, 0}, {25, 6, 0}, {40, 7, 0}, {74, 8, 0}};
    Item armors[] = {{0, 0, 0}, {13, 0, 1}, {31, 0, 2}, {53, 0, 3}, {75, 0, 4}, {102, 0, 5}};
    Item rings[] = {{25, 1, 0}, {50, 2, 0}, {100, 3, 0}, {20, 0, 1}, {40, 0, 2}, {80, 0, 3}};

    // Exactly 1 weapon, 0 or 1 armor, 0 to 2 rings
    Item ring_options[22] = {{0, 0, 0}};
    int num_ring_options = 1;
    for (int i = 0; i < 6; i++) {
        ring_options[num_ring_options++] = rings[i];
        for (int j = i + 1; j < 6; j++) {
            ring_options[num_ring_options++] = (Item){rings[i].cost + rings[j].cost,
                                                      rings[i].damage + rings[j].damage,
                                                      rings[i].armor + rings[j].armor};
        }
    }

    int part_1_res = INT_MAX;
    int part_2_res = 0;
    for (int w = 0; w < 5; w++) {
        for (int a = 0; a < 6; a++) {
            for (int r = 0; r < num_ring_options; r++) {
                int cost = weapons[w].cost + armors[a].cost + ring_options[r].cost;
                int damage = weapons[w].damage + armors[a].damage + ring_options[r].damage;
                int armor = weapons[w].armor + armors[a].armor + ring_options[r].armor;
                if (player_wins(100, damage, armor, boss_hp, boss_damage, boss_armor)) {
                    if (cost < part_1_res) part_1_res = cost;
                } else if (cost > part_2_res) {
                    part_2_res = cost;
                }
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
