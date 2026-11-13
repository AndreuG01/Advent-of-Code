#include <math.h>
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
    text[size] = 0;
    fclose(file);
    return text;
}

static uint32_t k[64];
static const int shifts[4][4] = {{7, 12, 17, 22}, {5, 9, 14, 20}, {4, 11, 16, 23}, {6, 10, 15, 21}};

static void md5_setup(void) {
    for (int i = 0; i < 64; i++) k[i] = (uint32_t)floor(fabs(sin(i + 1.0)) * 4294967296.0);
}

static uint32_t rotate_left(uint32_t value, int bits) {
    return (value << bits) | (value >> (32 - bits));
}

// MD5 of a message under 56 bytes, which fits in one block
static void md5(const char *message, uint8_t digest[16]) {
    size_t size = strlen(message);
    uint8_t block[64] = {0};
    memcpy(block, message, size);
    block[size] = 0x80;
    uint64_t bits = size * 8;
    memcpy(block + 56, &bits, 8);

    uint32_t m[16];
    memcpy(m, block, 64);

    uint32_t state[4] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476};
    uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
    for (int i = 0; i < 64; i++) {
        uint32_t f;
        int g;
        if (i < 16) {
            f = (b & c) | (~b & d);
            g = i;
        } else if (i < 32) {
            f = (d & b) | (~d & c);
            g = (5 * i + 1) % 16;
        } else if (i < 48) {
            f = b ^ c ^ d;
            g = (3 * i + 5) % 16;
        } else {
            f = c ^ (b | ~d);
            g = (7 * i) % 16;
        }
        uint32_t next = b + rotate_left(a + f + k[i] + m[g], shifts[i / 16][i % 4]);
        a = d;
        d = c;
        c = b;
        b = next;
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    memcpy(digest, state, 16);
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    file_content[strcspn(file_content, "\r\n")] = 0;
    md5_setup();

    int part_1_res = 0;
    int part_2_res = 0;
    bool part_1_done = false;
    char message[56];
    uint8_t res[16];
    for (int count = 1;; count++) {
        snprintf(message, sizeof(message), "%s%d", file_content, count);
        md5(message, res);
        // Five hex zeros are two zero bytes and a third byte below 16
        if (res[0] == 0 && res[1] == 0 && res[2] < 16) {
            if (!part_1_done) {
                part_1_res = count;
                part_1_done = true;
            }
            if (res[2] == 0) {
                part_2_res = count;
                break;
            }
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
