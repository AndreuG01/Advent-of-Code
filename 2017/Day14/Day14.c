#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_input(const char *path) {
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
    while (size > 0 && isspace((unsigned char)content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

static bool rows[128][128];
static bool seen[128][128];

// Writes the 16 dense numbers of the hash
static void knot_hash(const char *text, int *dense) {
    int lengths[256];
    int count = 0;
    for (int i = 0; text[i] != '\0'; i++) lengths[count++] = (unsigned char)text[i];
    int suffix[] = {17, 31, 73, 47, 23};
    for (int i = 0; i < 5; i++) lengths[count++] = suffix[i];

    int marks[256];
    for (int i = 0; i < 256; i++) marks[i] = i;
    int position = 0;
    int skip = 0;
    for (int round = 0; round < 64; round++) {
        for (int l = 0; l < count; l++) {
            int length = lengths[l];
            for (int i = 0; i < length / 2; i++) {
                int a = (position + i) % 256;
                int b = (position + length - 1 - i) % 256;
                int swap = marks[a];
                marks[a] = marks[b];
                marks[b] = swap;
            }
            position = (position + length + skip) % 256;
            skip++;
        }
    }

    memset(dense, 0, 16 * sizeof(int));
    for (int i = 0; i < 256; i++) dense[i / 16] ^= marks[i];
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int row = 0; row < 128; row++) {
        char text[128];
        snprintf(text, sizeof(text), "%s-%d", file_content, row);
        int dense[16];
        knot_hash(text, dense);
        for (int col = 0; col < 128; col++) {
            rows[row][col] = dense[col / 8] >> (7 - col % 8) & 1;
            if (rows[row][col]) part_1_res++;
        }
    }

    // Every used square that is still unseen starts a new region
    static int pending[128 * 128][2];
    int moves[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (int row = 0; row < 128; row++) {
        for (int col = 0; col < 128; col++) {
            if (!rows[row][col] || seen[row][col]) continue;
            part_2_res++;
            seen[row][col] = true;
            int count = 1;
            pending[0][0] = row;
            pending[0][1] = col;
            while (count > 0) {
                count--;
                int r = pending[count][0];
                int c = pending[count][1];
                for (int i = 0; i < 4; i++) {
                    int next_r = r + moves[i][0];
                    int next_c = c + moves[i][1];
                    if (next_r >= 0 && next_r < 128 && next_c >= 0 && next_c < 128) {
                        if (rows[next_r][next_c] && !seen[next_r][next_c]) {
                            seen[next_r][next_c] = true;
                            pending[count][0] = next_r;
                            pending[count][1] = next_c;
                            count++;
                        }
                    }
                }
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
