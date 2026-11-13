#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

// Cuts the text in place, one string per line
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (line != NULL) {
        lines[(*count)++] = line;
        line = strchr(line, '\n');
        if (line != NULL) *line++ = '\0';
    }
    return lines;
}

static void checksum(const char *name, char *res) {
    int counts[26] = {0};
    for (const char *c = name; *c; c++) {
        if (*c != '-') counts[*c - 'a']++;
    }

    // Most common letters first, ties in alphabetical order
    int found = 0;
    while (found < 5) {
        int best = 0;
        for (int letter = 1; letter < 26; letter++) {
            if (counts[letter] > counts[best]) best = letter;
        }
        if (counts[best] == 0) break;
        res[found++] = 'a' + best;
        counts[best] = 0;
    }
    res[found] = '\0';
}

static void decrypt(const char *name, int sector, char *res) {
    int i = 0;
    for (; name[i]; i++) {
        res[i] = name[i] == '-' ? ' ' : (name[i] - 'a' + sector) % 26 + 'a';
    }
    res[i] = '\0';
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_lines;
    char **lines = split_lines(file_content, &num_lines);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int i = 0; i < num_lines; i++) {
        // e.g. "aaaaa-bbb-z-y-x-123[abxyz]"
        char *name = lines[i];
        char *rest = strrchr(name, '-');
        *rest++ = '\0';
        int sector = atoi(rest);
        char *expected = strchr(rest, '[') + 1;
        expected[strcspn(expected, "]")] = '\0';

        char letters[6];
        checksum(name, letters);
        if (strcmp(letters, expected) == 0) {
            part_1_res += sector;
            char *decrypted = malloc(strlen(name) + 1);
            decrypt(name, sector, decrypted);
            if (strstr(decrypted, "northpole") != NULL) part_2_res = sector;
            free(decrypted);
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
