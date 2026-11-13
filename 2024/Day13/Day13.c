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

// Tokens to reach the prize, or 0 if it can't be reached with whole presses
static ll tokens(ll a1, ll b1, ll a2, ll b2, ll A, ll B) {
    ll top = b1 * B - b2 * A;
    ll bottom = b1 * a2 - b2 * a1;
    if (top % bottom != 0) return 0;
    ll x = top / bottom;
    if ((A - a1 * x) % b1 != 0) return 0;
    return x * 3 + (A - a1 * x) / b1;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    ll part_1_res = 0;
    ll part_2_res = 0;
    for (int i = 0; i + 2 < num_lines; i += 4) {
        ll a1, a2, b1, b2, A, B;
        sscanf(file_content[i], "Button A: X+%lld, Y+%lld", &a1, &a2);
        sscanf(file_content[i + 1], "Button B: X+%lld, Y+%lld", &b1, &b2);
        sscanf(file_content[i + 2], "Prize: X=%lld, Y=%lld", &A, &B);

        part_1_res += tokens(a1, b1, a2, b2, A, B);
        part_2_res += tokens(a1, b1, a2, b2, A + 10000000000000, B + 10000000000000);
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
