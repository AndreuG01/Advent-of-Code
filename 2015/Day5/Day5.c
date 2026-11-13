#include <stdbool.h>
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
    text[size] = 0;
    fclose(file);
    return text;
}

static bool three_vowels(const char *string) {
    int count = 0;
    for (; *string; string++) {
        if (strchr("aeiou", *string)) count++;
    }
    return count >= 3;
}

static bool repeated_chars(const char *string) {
    for (int i = 1; string[i]; i++) {
        if (string[i] == string[i - 1]) return true;
    }
    return false;
}

static bool substrings(const char *string) {
    const char *forbidden[] = {"ab", "cd", "pq", "xy"};
    for (int i = 0; i < 4; i++) {
        if (strstr(string, forbidden[i])) return false;
    }
    return true;
}

static bool two_grams(const char *string) {
    int size = strlen(string);
    for (int i = 0; i + 1 < size; i++) {
        for (int j = 0; j + 2 <= i; j++) {
            if (string[i] == string[j] && string[i + 1] == string[j + 1]) return true;
        }
    }
    return false;
}

static bool three_grams(const char *string) {
    int size = strlen(string);
    for (int i = 0; i + 2 < size; i++) {
        if (string[i] == string[i + 2]) return true;
    }
    return false;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (char *string = strtok(file_content, "\n"); string != NULL; string = strtok(NULL, "\n")) {
        if (three_vowels(string) && repeated_chars(string) && substrings(string)) part_1_res++;
        if (two_grams(string) && three_grams(string)) part_2_res++;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
