#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

#include <limits.h>

#define MAX_MOVES 8
#define MAX_CACHE 8192

// Every button in reading order, three per row; ' ' marks the gap the arms must never point at
static const char *numeric_keypad = "789456123 0A";
static const char *directional_keypad = " ^A<v>";

typedef struct {
    char sequence[MAX_MOVES];
    int robots;
    ll presses;
} Entry;

static Entry cache[MAX_CACHE];
static int cache_size;

static int button(const char *keypad, char key) {
    return strchr(keypad, key) - keypad;
}

// Writes `count` copies of the character at the end of moves
static void append_moves(char *moves, char character, int count) {
    int length = strlen(moves);
    for (int i = 0; i < count; i++) moves[length + i] = character;
    moves[length + count] = '\0';
}

// Fills moves with the candidates and returns how many there are
static int candidate_moves(const char *keypad, char start, char end, char moves[2][MAX_MOVES]) {
    // Changing direction as few times as possible is always best, so only try
    // all horizontal moves then all vertical ones, or the other way round,
    // skipping whichever order would sweep the arm over the gap
    int r1 = button(keypad, start) / 3, c1 = button(keypad, start) % 3;
    int r2 = button(keypad, end) / 3, c2 = button(keypad, end) % 3;
    char horizontal = c2 > c1 ? '>' : '<';
    char vertical = r2 > r1 ? 'v' : '^';
    int gap = button(keypad, ' ');

    int count = 0;
    if (r1 * 3 + c2 != gap) {
        moves[count][0] = '\0';
        append_moves(moves[count], horizontal, abs(c2 - c1));
        append_moves(moves[count], vertical, abs(r2 - r1));
        append_moves(moves[count], 'A', 1);
        count++;
    }
    if (r2 * 3 + c1 != gap) {
        moves[count][0] = '\0';
        append_moves(moves[count], vertical, abs(r2 - r1));
        append_moves(moves[count], horizontal, abs(c2 - c1));
        append_moves(moves[count], 'A', 1);
        count++;
    }
    return count;
}

// Fewest presses on my own keypad needed for the robot `robots` levels away to
// type `sequence`. Every arm starts on A and goes back to A after each press it
// makes, so each move can be solved independently.
static ll presses(const char *sequence, int robots, bool numeric) {
    if (robots == 0) return strlen(sequence);
    if (!numeric) {
        for (int i = 0; i < cache_size; i++) {
            if (cache[i].robots == robots && strcmp(cache[i].sequence, sequence) == 0) return cache[i].presses;
        }
    }

    const char *keypad = numeric ? numeric_keypad : directional_keypad;
    ll total = 0;
    char start = 'A';
    for (const char *end = sequence; *end; end++) {
        char moves[2][MAX_MOVES];
        int count = candidate_moves(keypad, start, *end, moves);
        ll best = LLONG_MAX;
        for (int i = 0; i < count; i++) {
            ll res = presses(moves[i], robots - 1, false);
            if (res < best) best = res;
        }
        total += best;
        start = *end;
    }
    if (!numeric) {
        strcpy(cache[cache_size].sequence, sequence);
        cache[cache_size].robots = robots;
        cache[cache_size].presses = total;
        cache_size++;
    }
    return total;
}

static ll total_complexity(char **codes, int num_codes, int robots) {
    ll total = 0;
    for (int i = 0; i < num_codes; i++) total += presses(codes[i], robots, true) * atoll(codes[i]);
    return total;
}

int main(int argc, char **argv) {
    int num_codes;
    char **codes = read_lines(argv[1], &num_codes);

    // The robot at the door plus the two robots on directional keypads
    printf("Part 1 res: %lld\n", total_complexity(codes, num_codes, 3));
    // Part 2: the robot at the door plus 25 robots on directional keypads
    printf("Part 2 res: %lld\n", total_complexity(codes, num_codes, 26));
    return 0;
}
