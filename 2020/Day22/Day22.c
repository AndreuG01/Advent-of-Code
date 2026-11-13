#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARDS 64
#define KEY_SIZE (MAX_CARDS + 1)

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

// Cuts the text at every empty line and returns the blocks
static char **split_blocks(char *text, int *count) {
    int capacity = 1;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) capacity++;
    char **blocks = malloc(capacity * sizeof(char *));
    *count = 0;
    blocks[(*count)++] = text;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) {
        c[0] = '\0';
        blocks[(*count)++] = c + 2;
    }
    return blocks;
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

// A queue of cards in a ring
typedef struct {
    int cards[MAX_CARDS];
    int head;
    int size;
} Deck;

// The rounds already played: a hash table of keys that grows when it fills up
typedef struct {
    unsigned char (*keys)[KEY_SIZE];
    bool *used;
    size_t capacity;
    size_t count;
} Seen;

static int pop(Deck *deck) {
    int card = deck->cards[deck->head];
    deck->head = (deck->head + 1) % MAX_CARDS;
    deck->size--;
    return card;
}

static void push(Deck *deck, int card) {
    deck->cards[(deck->head + deck->size) % MAX_CARDS] = card;
    deck->size++;
}

static int card_at(const Deck *deck, int i) {
    return deck->cards[(deck->head + i) % MAX_CARDS];
}

// The first cards of the deck, as a new deck
static Deck first_cards(const Deck *deck, int count) {
    Deck res = {.head = 0, .size = 0};
    for (int i = 0; i < count; i++) push(&res, card_at(deck, i));
    return res;
}

static long long score(const Deck *deck) {
    long long res = 0;
    for (int i = 0; i < deck->size; i++) {
        res += (long long) (deck->size - i) * card_at(deck, i);
    }
    return res;
}

static size_t hash(const unsigned char *key) {
    uint64_t res = 14695981039346656037ull;  // FNV-1a
    for (int i = 0; i < KEY_SIZE; i++) {
        res = (res ^ key[i]) * 1099511628211ull;
    }
    return res;
}

static void seen_init(Seen *seen, size_t capacity) {
    seen->keys = malloc(capacity * KEY_SIZE);
    seen->used = calloc(capacity, sizeof(bool));
    seen->capacity = capacity;
    seen->count = 0;
}

static void seen_free(Seen *seen) {
    free(seen->keys);
    free(seen->used);
}

// Adds the key, and returns false if it was already there
static bool seen_add(Seen *seen, const unsigned char *key) {
    if (seen->count * 2 >= seen->capacity) {
        Seen bigger;
        seen_init(&bigger, seen->capacity * 2);
        for (size_t i = 0; i < seen->capacity; i++) {
            if (seen->used[i]) seen_add(&bigger, seen->keys[i]);
        }
        seen_free(seen);
        *seen = bigger;
    }

    size_t slot = hash(key) % seen->capacity;
    while (seen->used[slot]) {
        if (memcmp(seen->keys[slot], key, KEY_SIZE) == 0) return false;
        slot = (slot + 1) % seen->capacity;
    }
    seen->used[slot] = true;
    memcpy(seen->keys[slot], key, KEY_SIZE);
    seen->count++;
    return true;
}

// Both decks as a key. A card is never 0, so 0 separates the decks
static void state(const Deck *deck_1, const Deck *deck_2, unsigned char *key) {
    memset(key, 0, KEY_SIZE);
    int size = 0;
    for (int i = 0; i < deck_1->size; i++) key[size++] = card_at(deck_1, i);
    size++;
    for (int i = 0; i < deck_2->size; i++) key[size++] = card_at(deck_2, i);
}

// Plays with its own decks. Returns the winner and leaves their deck in winner_deck
static int recursive_combat(Deck deck_1, Deck deck_2, Deck *winner_deck) {
    Seen seen;
    seen_init(&seen, 64);
    int game_winner = 0;

    while (deck_1.size > 0 && deck_2.size > 0) {
        unsigned char key[KEY_SIZE];
        state(&deck_1, &deck_2, key);
        if (!seen_add(&seen, key)) {
            game_winner = 1;
            break;
        }

        int card_1 = pop(&deck_1);
        int card_2 = pop(&deck_2);
        int winner;
        if (deck_1.size >= card_1 && deck_2.size >= card_2) {
            Deck unused;
            winner = recursive_combat(first_cards(&deck_1, card_1), first_cards(&deck_2, card_2), &unused);
        } else {
            winner = card_1 > card_2 ? 1 : 2;
        }

        if (winner == 1) {
            push(&deck_1, card_1);
            push(&deck_1, card_2);
        } else {
            push(&deck_2, card_2);
            push(&deck_2, card_1);
        }
    }

    seen_free(&seen);
    if (game_winner == 0) game_winner = deck_1.size > 0 ? 1 : 2;
    *winner_deck = game_winner == 1 ? deck_1 : deck_2;
    return game_winner;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    Deck players[2] = {{.head = 0, .size = 0}, {.head = 0, .size = 0}};
    int num_blocks;
    char **blocks = split_blocks(file_content, &num_blocks);
    for (int i = 0; i < 2; i++) {
        int count;
        char **lines = split_lines(blocks[i], &count);
        for (int j = 1; j < count; j++) push(&players[i], atoi(lines[j]));
    }

    Deck deck_1 = players[0];
    Deck deck_2 = players[1];
    while (deck_1.size > 0 && deck_2.size > 0) {
        int card_1 = pop(&deck_1);
        int card_2 = pop(&deck_2);
        if (card_1 > card_2) {
            push(&deck_1, card_1);
            push(&deck_1, card_2);
        } else {
            push(&deck_2, card_2);
            push(&deck_2, card_1);
        }
    }
    long long part_1_res = score(deck_1.size > 0 ? &deck_1 : &deck_2);

    Deck winner_deck;
    recursive_combat(players[0], players[1], &winner_deck);
    long long part_2_res = score(&winner_deck);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
