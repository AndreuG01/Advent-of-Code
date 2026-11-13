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

#define PRUNE 16777216
#define SEQUENCES (19 * 19 * 19 * 19)

static ll next_secret(ll secret) {
    secret = (secret ^ (secret * 64)) % PRUNE;
    secret = (secret ^ (secret / 32)) % PRUNE;
    secret = (secret ^ (secret * 2048)) % PRUNE;
    return secret;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    // The price is the last digit of each secret. For every buyer note the
    // price the first time each sequence of four changes appears (that is when
    // the monkey would sell), and add it to that sequence's total. Each change
    // is between -9 and 9, so a sequence fits in a number in base 19.
    static int bananas[SEQUENCES];
    static int seen[SEQUENCES];
    for (int i = 0; i < SEQUENCES; i++) seen[i] = -1;

    ll part_1_res = 0;
    for (int buyer = 0; buyer < num_lines; buyer++) {
        ll secret = atoll(file_content[buyer]);
        int sequence = 0;
        for (int i = 1; i <= 2000; i++) {
            ll next = next_secret(secret);
            int change = next % 10 - secret % 10;
            sequence = (sequence * 19 + change + 9) % SEQUENCES;
            secret = next;
            if (i >= 4 && seen[sequence] != buyer) {
                seen[sequence] = buyer;
                bananas[sequence] += secret % 10;
            }
        }
        part_1_res += secret;
    }

    int part_2_res = 0;
    for (int i = 0; i < SEQUENCES; i++) {
        if (bananas[i] > part_2_res) part_2_res = bananas[i];
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
