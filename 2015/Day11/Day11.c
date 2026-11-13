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

static bool increasing_straight(const char *string) {
    int size = strlen(string);
    for (int i = 2; i < size; i++) {
        if (string[i - 1] == string[i - 2] + 1 && string[i] == string[i - 1] + 1) return true;
    }
    return false;
}

static bool letters(const char *string) {
    return strpbrk(string, "iol") == NULL;
}

static bool two_grams(const char *string) {
    int size = strlen(string);
    int found = 0;
    int i = 1;
    while (i < size) {
        if (string[i] == string[i - 1]) {
            found++;
            i += 2; // skip so the pairs can't overlap
        } else {
            i++;
        }
    }
    return found >= 2;
}

static bool is_valid(const char *string) {
    return increasing_straight(string) && two_grams(string) && letters(string);
}

static void increment(char *string) {
    int i = strlen(string) - 1;
    while (i >= 0) {
        if (string[i] == 'z') {
            string[i] = 'a'; // wrap around and carry to the next letter on the left
            i--;
        } else {
            string[i]++;
            break;
        }
    }
}

static void next_valid(char *string) {
    increment(string);
    while (!is_valid(string)) increment(string);
}

int main(int argc, char **argv) {
    char *password = read_file(argv[1]);
    password[strcspn(password, "\r\n")] = 0;

    next_valid(password);
    printf("Part 1 res: %s\n", password);

    next_valid(password);
    printf("Part 2 res: %s\n", password);
    return 0;
}
