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

// MD5, as the C standard library has no hashes
static const uint32_t md5_constants[64] = {
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
    0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
    0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
    0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
    0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
    0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
    0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
    0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
    0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
    0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
    0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
    0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
    0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
    0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391,
};
static const int md5_shifts[16] = {7, 12, 17, 22, 5, 9, 14, 20, 4, 11, 16, 23, 6, 10, 15, 21};

static void md5_block(uint32_t state[4], const uint8_t *block) {
    uint32_t words[16];
    for (int i = 0; i < 16; i++) {
        words[i] = block[i * 4] | block[i * 4 + 1] << 8 | block[i * 4 + 2] << 16 | (uint32_t)block[i * 4 + 3] << 24;
    }

    uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
    for (int i = 0; i < 64; i++) {
        uint32_t mix;
        int word;
        if (i < 16) {
            mix = (b & c) | (~b & d);
            word = i;
        } else if (i < 32) {
            mix = (d & b) | (~d & c);
            word = (5 * i + 1) % 16;
        } else if (i < 48) {
            mix = b ^ c ^ d;
            word = (3 * i + 5) % 16;
        } else {
            mix = c ^ (b | ~d);
            word = (7 * i) % 16;
        }
        uint32_t sum = a + mix + md5_constants[i] + words[word];
        int shift = md5_shifts[i / 16 * 4 + i % 4];
        a = d;
        d = c;
        c = b;
        b += sum << shift | sum >> (32 - shift);
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

static void md5(const uint8_t *message, size_t length, uint8_t digest[16]) {
    uint32_t state[4] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476};
    size_t done = 0;
    for (; length - done >= 64; done += 64) md5_block(state, message + done);

    // The last blocks: the rest of the message, a 1 bit, zeros and the bit length
    uint8_t tail[128] = {0};
    size_t rest = length - done;
    memcpy(tail, message + done, rest);
    tail[rest] = 0x80;
    size_t tail_length = rest < 56 ? 64 : 128;
    uint64_t bits = (uint64_t)length * 8;
    for (int i = 0; i < 8; i++) tail[tail_length - 8 + i] = bits >> (i * 8);
    md5_block(state, tail);
    if (tail_length == 128) md5_block(state, tail + 64);

    for (int i = 0; i < 16; i++) digest[i] = state[i / 4] >> (i % 4 * 8);
}

static void to_hex(const uint8_t digest[16], char *text) {
    static const char digits[] = "0123456789abcdef";
    for (int i = 0; i < 16; i++) {
        text[i * 2] = digits[digest[i] >> 4];
        text[i * 2 + 1] = digits[digest[i] & 15];
    }
    text[32] = '\0';
}

typedef struct {
    int x, y;
    char *path;
} Position;

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    size_t prefix = strlen(file_content);

    char *part_1_res = "";
    size_t part_2_res = 0;

    const char names[] = "UDLR";
    int moves[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

    // Breadth first: the first path to arrive is the shortest one, and every path
    // has to be followed to its end to find the longest
    size_t capacity = 1024, head = 0, tail = 0;
    Position *queue = malloc(capacity * sizeof(Position));
    queue[tail++] = (Position){0, 0, calloc(1, 1)};

    while (head < tail) {
        Position current = queue[head++];
        size_t length = strlen(current.path);
        if (current.x == 3 && current.y == 3) {
            if (part_1_res[0] == '\0') part_1_res = current.path;
            part_2_res = length;  // paths come out from shorter to longer
            continue;             // the path ends as soon as it reaches the vault
        }

        char *message = malloc(prefix + length + 1);
        memcpy(message, file_content, prefix);
        memcpy(message + prefix, current.path, length);
        uint8_t hash[16];
        md5((uint8_t *)message, prefix + length, hash);
        free(message);
        char digest[33];
        to_hex(hash, digest);

        for (int i = 0; i < 4; i++) {
            int new_x = current.x + moves[i][0], new_y = current.y + moves[i][1];
            if (new_x >= 0 && new_x < 4 && new_y >= 0 && new_y < 4 && strchr("bcdef", digest[i]) != NULL) {
                char *path = malloc(length + 2);
                memcpy(path, current.path, length);
                path[length] = names[i];
                path[length + 1] = '\0';
                if (tail == capacity) queue = realloc(queue, (capacity *= 2) * sizeof(Position));
                queue[tail++] = (Position){new_x, new_y, path};
            }
        }
    }

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %zu\n", part_2_res);
    return 0;
}
