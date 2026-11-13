#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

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

static long long high_score(int num_players, int last_marble) {
    // The circle is a linked list kept in two arrays, indexed by marble
    int *next = calloc(last_marble + 1, sizeof(int));
    int *prev = calloc(last_marble + 1, sizeof(int));
    long long *scores = calloc(num_players, sizeof(long long));
    int current = 0;
    for (int marble = 1; marble <= last_marble; marble++) {
        if (marble % 23 == 0) {
            int removed = current;
            for (int i = 0; i < 7; i++) removed = prev[removed];
            scores[marble % num_players] += marble + removed;
            next[prev[removed]] = next[removed];
            prev[next[removed]] = prev[removed];
            current = next[removed];
        } else {
            int left = next[current];
            int right = next[left];
            next[left] = marble;
            prev[marble] = left;
            next[marble] = right;
            prev[right] = marble;
            current = marble;
        }
    }

    long long best = 0;
    for (int i = 0; i < num_players; i++) {
        if (scores[i] > best) best = scores[i];
    }
    free(next);
    free(prev);
    free(scores);
    return best;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    // e.g. "10 players; last marble is worth 1618 points"
    int num_players;
    int last_marble;
    sscanf(file_content, "%d players; last marble is worth %d", &num_players, &last_marble);

    long long part_1_res = high_score(num_players, last_marble);
    long long part_2_res = high_score(num_players, last_marble * 100);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
