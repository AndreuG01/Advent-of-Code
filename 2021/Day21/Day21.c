#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **read_lines(const char *path, int *num_lines) {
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
    while (size > 0 && content[size - 1] == '\n') size--;
    content[size] = '\0';

    int capacity = 1;
    for (long i = 0; i < size; i++) {
        if (content[i] == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = content;
    while (1) {
        lines[(*num_lines)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

// How many of the 27 ways of rolling three times give each total, starting at total 3
static const int ROLL_WAYS[7] = {1, 3, 6, 7, 6, 3, 1};

typedef struct {
    long long wins, other_wins;
    int known;
} Universes;

static Universes cache[10][21][10][21];

// Not static on purpose: with static, clang -O1 and above passes the wrong score in the recursive call
Universes count_wins(int position, int score, int other_position, int other_score) {
    // Counts the universes won by the player about to move, and by the other player
    Universes *cached = &cache[position][score][other_position][other_score];
    if (cached->known) return *cached;

    long long wins = 0;
    long long other_wins = 0;
    for (int i = 0; i < 7; i++) {
        int new_position = (position + i + 3) % 10;
        int new_score = score + new_position + 1;
        if (new_score >= 21) {
            wins += ROLL_WAYS[i];
        } else {
            Universes next = count_wins(other_position, other_score, new_position, new_score);
            wins += ROLL_WAYS[i] * next.other_wins;
            other_wins += ROLL_WAYS[i] * next.wins;
        }
    }
    *cached = (Universes){wins, other_wins, 1};
    return *cached;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    // From 0 to 9, so it can wrap with %
    int start[2];
    for (int i = 0; i < 2; i++) start[i] = atoi(strstr(file_content[i], ": ") + 2) - 1;

    int positions[2] = {start[0], start[1]};
    int scores[2] = {0, 0};
    int rolls = 0;
    int player = 0;
    long long part_1_res = 0;
    while (1) {
        int total = 0;
        for (int i = 0; i < 3; i++) {
            total += rolls % 100 + 1;
            rolls++;
        }
        positions[player] = (positions[player] + total) % 10;
        scores[player] += positions[player] + 1;
        if (scores[player] >= 1000) {
            part_1_res = (long long)scores[1 - player] * rolls;
            break;
        }
        player = 1 - player;
    }

    Universes universes = count_wins(start[0], 0, start[1], 0);
    long long part_2_res = universes.wins > universes.other_wins ? universes.wins : universes.other_wins;

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
