#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEEN_SIZE (1 << 22)

typedef struct {
    int spent, hp, mana, boss, shield, poison, recharge;
} State;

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

// C has no heap: a binary heap ordered by the mana spent
static State *heap;
static int heap_size, heap_capacity;

static void heap_push(State state) {
    if (heap_size == heap_capacity) {
        heap_capacity *= 2;
        heap = realloc(heap, heap_capacity * sizeof(State));
    }
    int i = heap_size++;
    while (i > 0 && heap[(i - 1) / 2].spent > state.spent) {
        heap[i] = heap[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap[i] = state;
}

static State heap_pop(void) {
    State top = heap[0];
    State last = heap[--heap_size];
    int i = 0;
    while (2 * i + 1 < heap_size) {
        int child = 2 * i + 1;
        if (child + 1 < heap_size && heap[child + 1].spent < heap[child].spent) child++;
        if (heap[child].spent >= last.spent) break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return top;
}

// C has no sets either: a state fits in one number, kept in an open hash table.
// Never zero, because states in the table have hp above 0
static uint64_t *seen;
static int seen_count;

static bool mark_seen(const State *state) {
    uint64_t key = (uint64_t)state->spent << 44 | (uint64_t)state->hp << 36 | (uint64_t)state->mana << 20 |
                   (uint64_t)state->boss << 12 | state->shield << 8 | state->poison << 4 | state->recharge;
    uint64_t slot = key * 0x9E3779B97F4A7C15ull >> 42;
    while (seen[slot] != 0) {
        if (seen[slot] == key) return true;
        slot = (slot + 1) % SEEN_SIZE;
    }
    if (++seen_count > SEEN_SIZE / 2) {
        fprintf(stderr, "The table of seen states is full\n");
        exit(1);
    }
    seen[slot] = key;
    return false;
}

static int apply_effects(State *state) {
    int armor = state->shield > 0 ? 7 : 0;
    if (state->poison > 0) state->boss -= 3;
    if (state->recharge > 0) state->mana += 101;
    if (state->shield > 0) state->shield--;
    if (state->poison > 0) state->poison--;
    if (state->recharge > 0) state->recharge--;
    return armor;
}

// Every spell that can be cast now, as the state right after casting it
static int cast_spells(State state, State *options) {
    int count = 0;
    State option;
    option = state; // Magic Missile
    option.spent += 53, option.mana -= 53, option.boss -= 4;
    if (option.mana >= 0) options[count++] = option;
    option = state; // Drain
    option.spent += 73, option.mana -= 73, option.hp += 2, option.boss -= 2;
    if (option.mana >= 0) options[count++] = option;
    if (state.shield == 0) {
        option = state;
        option.spent += 113, option.mana -= 113, option.shield = 6;
        if (option.mana >= 0) options[count++] = option;
    }
    if (state.poison == 0) {
        option = state;
        option.spent += 173, option.mana -= 173, option.poison = 6;
        if (option.mana >= 0) options[count++] = option;
    }
    if (state.recharge == 0) {
        option = state;
        option.spent += 229, option.mana -= 229, option.recharge = 5;
        if (option.mana >= 0) options[count++] = option;
    }
    return count;
}

// Dijkstra: always continue from the fight that has spent the least mana so far,
// so the first won fight taken from the queue is the cheapest one. -1 if it can't be won
static int least_mana(int player_hp, int player_mana, int boss_hp, int boss_damage, bool hard) {
    heap_size = 0;
    seen_count = 0;
    memset(seen, 0, SEEN_SIZE * sizeof(uint64_t));
    heap_push((State){0, player_hp, player_mana, boss_hp, 0, 0, 0});

    while (heap_size > 0) {
        State state = heap_pop();
        if (state.boss <= 0) return state.spent;
        if (mark_seen(&state)) continue;

        // Player turn
        if (hard) {
            // Part 2: lose 1 HP at the start of each player turn, before effects
            state.hp--;
            if (state.hp <= 0) continue;
        }

        apply_effects(&state);
        if (state.boss <= 0) {
            heap_push(state);
            continue;
        }

        State options[5];
        int count = cast_spells(state, options);
        for (int i = 0; i < count; i++) {
            // Boss turn
            State next = options[i];
            int armor = apply_effects(&next);
            if (next.boss > 0) {
                int damage = boss_damage - armor;
                next.hp -= damage > 1 ? damage : 1;
                if (next.hp <= 0) continue;
            }
            heap_push(next);
        }
    }
    return -1;
}

static void show(int part, int mana) {
    if (mana == -1) printf("Part %d res: None\n", part);
    else printf("Part %d res: %d\n", part, mana);
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int boss_hp, boss_damage;
    sscanf(file_content, "Hit Points: %d Damage: %d", &boss_hp, &boss_damage);

    // The puzzle's examples use a weaker player
    bool is_example = strstr(argv[1], "example") != NULL;
    int player_hp = is_example ? 10 : 50;
    int player_mana = is_example ? 250 : 500;

    heap_capacity = 1024;
    heap = malloc(heap_capacity * sizeof(State));
    seen = malloc(SEEN_SIZE * sizeof(uint64_t));

    show(1, least_mana(player_hp, player_mana, boss_hp, boss_damage, false));
    show(2, least_mana(player_hp, player_mana, boss_hp, boss_damage, true));
    return 0;
}
