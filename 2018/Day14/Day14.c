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

static unsigned char *scores;
static long num_scores = 0;
static long capacity = 1024;

static void add_score(int score) {
    if (num_scores == capacity) {
        capacity *= 2;
        scores = realloc(scores, capacity);
    }
    scores[num_scores++] = score;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    char part_1_res[11];
    long part_2_res = 0;

    long num_recipes = atol(file_content);
    long target_length = strlen(file_content);
    unsigned char *target = malloc(target_length);
    for (long i = 0; i < target_length; i++) target[i] = file_content[i] - '0';

    scores = malloc(capacity);
    add_score(3);
    add_score(7);
    long elf_1 = 0;
    long elf_2 = 1;
    long matched = 0;  // scores checked so far against the target

    while (part_2_res == 0 || num_scores < num_recipes + 10) {
        int total = scores[elf_1] + scores[elf_2];
        if (total >= 10) add_score(total / 10);
        add_score(total % 10);
        elf_1 = (elf_1 + 1 + scores[elf_1]) % num_scores;
        elf_2 = (elf_2 + 1 + scores[elf_2]) % num_scores;

        // A round can add two scores, so look at every new position
        while (part_2_res == 0 && matched + target_length <= num_scores) {
            if (memcmp(scores + matched, target, target_length) == 0) part_2_res = matched;
            matched++;
        }
    }

    for (int i = 0; i < 10; i++) part_1_res[i] = '0' + scores[num_recipes + i];
    part_1_res[10] = '\0';

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %ld\n", part_2_res);
    return 0;
}
