#include <ctype.h>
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

static const char *pos;

// Reads a string and tells if it is "red"
static bool read_string(void) {
    pos++; // opening quote
    const char *start = pos;
    while (*pos != '"') pos++;
    bool is_red = pos - start == 3 && strncmp(start, "red", 3) == 0;
    pos++; // closing quote
    return is_red;
}

// Walks the JSON recursively and adds up every number found.
// is_red tells the caller if this value was the string "red"
static long sum_numbers(bool ignore_red, bool *is_red) {
    *is_red = false;
    long total = 0;
    bool elem_red;

    if (*pos == '"') {
        *is_red = read_string();
    } else if (*pos == '[') {
        pos++;
        while (*pos != ']') {
            total += sum_numbers(ignore_red, &elem_red);
            if (*pos == ',') pos++;
        }
        pos++;
    } else if (*pos == '{') {
        pos++;
        bool has_red = false;
        while (*pos != '}') {
            read_string(); // key
            pos++;         // colon
            total += sum_numbers(ignore_red, &elem_red);
            has_red = has_red || elem_red;
            if (*pos == ',') pos++;
        }
        pos++;
        // Part 2: skip any object (not array) that has "red" as a value
        if (ignore_red && has_red) return 0;
    } else if (*pos == '-' || isdigit((unsigned char)*pos)) {
        char *end;
        total = strtol(pos, &end, 10);
        pos = end;
    } else {
        fprintf(stderr, "Invalid JSON\n");
        exit(1);
    }
    return total;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    bool is_red;

    pos = file_content;
    long part_1_res = sum_numbers(false, &is_red);
    pos = file_content;
    long part_2_res = sum_numbers(true, &is_red);

    printf("Part 1 res: %ld\n", part_1_res);
    printf("Part 2 res: %ld\n", part_2_res);
    return 0;
}
