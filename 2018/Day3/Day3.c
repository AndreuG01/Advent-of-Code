#include <ctype.h>
#include <stdbool.h>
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

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

typedef struct {
    int id, left, top, width, height;
} Claim;

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    // e.g. "#123 @ 3,2: 5x4"
    int num_claims;
    char **lines = split_lines(file_content, &num_claims);
    Claim *claims = malloc(num_claims * sizeof(Claim));
    int fabric_width = 0;
    int fabric_height = 0;
    for (int i = 0; i < num_claims; i++) {
        Claim *claim = &claims[i];
        sscanf(lines[i], "#%d @ %d,%d: %dx%d", &claim->id, &claim->left, &claim->top, &claim->width, &claim->height);
        if (claim->left + claim->width > fabric_width) fabric_width = claim->left + claim->width;
        if (claim->top + claim->height > fabric_height) fabric_height = claim->top + claim->height;
    }

    int *fabric = calloc((size_t)fabric_width * fabric_height, sizeof(int));
    for (int i = 0; i < num_claims; i++) {
        Claim claim = claims[i];
        for (int x = claim.left; x < claim.left + claim.width; x++) {
            for (int y = claim.top; y < claim.top + claim.height; y++) {
                fabric[y * fabric_width + x]++;
            }
        }
    }

    for (int i = 0; i < fabric_width * fabric_height; i++) {
        if (fabric[i] >= 2) part_1_res++;
    }

    for (int i = 0; i < num_claims; i++) {
        Claim claim = claims[i];
        bool alone = true;
        for (int x = claim.left; x < claim.left + claim.width; x++) {
            for (int y = claim.top; y < claim.top + claim.height; y++) {
                if (fabric[y * fabric_width + x] != 1) alone = false;
            }
        }
        if (alone) part_2_res = claim.id;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
