#include <ctype.h>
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

// Cuts the text into lines, in place
static char **split_lines(char *text, int *num_lines) {
    int capacity = 2;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*num_lines)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

typedef struct {
    char letter;
    int amount;
} Occurrence;

typedef struct {
    char cards[6];
    int score;
    long long bid;
} Hand;

static const char *strength; // The order of the cards qsort compares with

static int occurences_hand(const char *hand_str, Occurrence *hand_map) {
    int length = 0;
    for (int i = 0; hand_str[i]; i++) {
        int pos = 0;
        while (pos < length && hand_map[pos].letter != hand_str[i]) pos++;
        if (pos == length) hand_map[length++] = (Occurrence){hand_str[i], 0};
        hand_map[pos].amount++;
    }

    // Sort letters based on their occurrences, keeping the order of the ties
    for (int i = 1; i < length; i++) {
        Occurrence curr = hand_map[i];
        int j = i;
        while (j > 0 && hand_map[j - 1].amount < curr.amount) {
            hand_map[j] = hand_map[j - 1];
            j--;
        }
        hand_map[j] = curr;
    }
    return length;
}

static void assign_j(Occurrence *hand_map, int length) {
    int num_j = 0;
    for (int i = 0; i < length; i++) {
        if (hand_map[i].letter == 'J') {
            num_j = hand_map[i].amount;
            hand_map[i].amount = 0;
        }
    }

    if (hand_map[0].letter == 'J' && length > 1) hand_map[1].amount += num_j;
    else hand_map[0].amount += num_j;
}

static int count_with(Occurrence *hand_map, int length, int amount) {
    int res = 0;
    for (int i = 0; i < length; i++) res += hand_map[i].amount == amount;
    return res;
}

static int assign_score(Occurrence *hand_map, int length) {
    if (count_with(hand_map, length, 5) > 0) return 6; // Five of a kind
    if (count_with(hand_map, length, 4) > 0) return 5; // Four of a kind
    if (count_with(hand_map, length, 3) > 0 && count_with(hand_map, length, 2) > 0) return 4; // Full house
    if (count_with(hand_map, length, 3) > 0) return 3; // Three of a kind
    if (count_with(hand_map, length, 2) == 2) return 2; // Two pair
    if (count_with(hand_map, length, 2) > 0) return 1; // One pair
    return 0; // High card
}

// The strongest hand goes first
static int compare_hands(const void *first, const void *second) {
    const Hand *hand1 = first;
    const Hand *hand2 = second;
    if (hand1->score != hand2->score) return hand2->score - hand1->score;
    for (int i = 0; i < 5; i++) {
        if (hand1->cards[i] != hand2->cards[i]) {
            return (strchr(strength, hand2->cards[i]) - strength) - (strchr(strength, hand1->cards[i]) - strength);
        }
    }
    return 0;
}

static long long total_winnings(Hand *hands, int total_cards, const char *order) {
    strength = order;
    qsort(hands, total_cards, sizeof(Hand), compare_hands);
    long long res = 0;
    for (int i = 0; i < total_cards; i++) res += hands[i].bid * (total_cards - i);
    return res;
}

int main(int argc, char **argv) {
    int total_cards;
    char **lines = split_lines(read_file(argv[1]), &total_cards);

    Hand *hand_scores_part1 = malloc(total_cards * sizeof(Hand));
    Hand *hand_scores_part2 = malloc(total_cards * sizeof(Hand));

    for (int i = 0; i < total_cards; i++) {
        Hand hand;
        sscanf(lines[i], "%5s %lld", hand.cards, &hand.bid);

        Occurrence hand_map[5];
        int length = occurences_hand(hand.cards, hand_map);
        hand.score = assign_score(hand_map, length);
        hand_scores_part1[i] = hand;

        assign_j(hand_map, length);
        hand.score = assign_score(hand_map, length);
        hand_scores_part2[i] = hand;
    }

    long long part1_res = total_winnings(hand_scores_part1, total_cards, "23456789TJQKA");
    long long part2_res = total_winnings(hand_scores_part2, total_cards, "J23456789TQKA");

    printf("Part 1 res: %lld\n", part1_res);
    printf("Part 2 res: %lld\n", part2_res);
    return 0;
}
