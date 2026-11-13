#include <ctype.h>
#include <inttypes.h>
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
    char *content = malloc(size + 1);
    size = fread(content, 1, size, file);
    content[size] = '\0';
    fclose(file);
    return content;
}

static char *read_input(const char *path) {
    char *content = read_file(path);
    size_t size = strlen(content);
    while (size > 0 && isspace((unsigned char)content[size - 1])) content[--size] = '\0';
    return content;
}

// The product of two numbers below the deck size doesn't fit in 64 bits
typedef __int128 Big;

typedef struct {
    Big a;
    Big b;
} Shuffle;

static char *lines[256];
static int line_count = 0;

static Big modulo(Big value, Big size) {
    return (value % size + size) % size;
}

static Shuffle shuffle(Big size) {
    // A shuffle moves the card at position p to (a * p + b) % size
    Big a = 1, b = 0;
    for (int i = 0; i < line_count; i++) {
        if (strcmp(lines[i], "deal into new stack") == 0) {
            a = modulo(-a, size);
            b = modulo(-b - 1, size);
        } else {
            Big value = strtoll(strrchr(lines[i], ' ') + 1, NULL, 10);
            if (strncmp(lines[i], "cut", 3) == 0) {
                b = modulo(b - value, size);
            } else {
                a = modulo(a * value, size);
                b = modulo(b * value, size);
            }
        }
    }
    return (Shuffle){a, b};
}

static Shuffle repeat(Shuffle shuffle, int64_t times, Big size) {
    // Same as modular exponentiation: applying the shuffle to itself doubles it
    Big a = shuffle.a, b = shuffle.b;
    Big result_a = 1, result_b = 0;
    while (times > 0) {
        if (times % 2 == 1) {
            result_b = (result_b * a + b) % size;
            result_a = result_a * a % size;
        }
        b = (a * b + b) % size;
        a = a * a % size;
        times /= 2;
    }
    return (Shuffle){result_a, result_b};
}

static Big power(Big base, Big exponent, Big size) {
    Big result = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1) result = result * base % size;
        base = base * base % size;
        exponent /= 2;
    }
    return result;
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        lines[line_count++] = line;
    }

    Big size = 10007;
    Shuffle small = shuffle(size);
    int64_t part_1_res = (small.a * 2019 + small.b) % size;

    // Which card ends at position 2020: undo a * p + b.
    // The size is prime, so a^(size - 2) is the inverse of a
    size = 119315717514047;
    Shuffle big = repeat(shuffle(size), 101741582076661, size);
    int64_t part_2_res = modulo(2020 - big.b, size) * power(big.a, size - 2, size) % size;

    printf("Part 1 res: %" PRId64 "\n", part_1_res);
    printf("Part 2 res: %" PRId64 "\n", part_2_res);
    return 0;
}
