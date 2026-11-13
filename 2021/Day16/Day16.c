#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char **read_lines(const char *path, int *num_lines) {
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
    while (size > 0 && content[size - 1] == '\n') size--;
    content[size] = '\0';

    int capacity = 1;
    for (long i = 0; i < size; i++) {
        if (content[i] == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *num_lines = 0;
    char *line = content;
    while (1) {
        lines[(*num_lines)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

#define GROUP_LENGTH 5

static char *bits;
static int position = 0;
static int version_sum = 0;

static long long read_bits(int amount) {
    long long value = 0;
    for (int i = 0; i < amount; i++) value = value * 2 + (bits[position++] - '0');
    return value;
}

static long long read_literal(void) {
    long long value = 0;
    int last_group = 0;
    while (!last_group) {
        last_group = read_bits(1) == 0;
        value = value * 16 + read_bits(GROUP_LENGTH - 1);
    }
    return value;
}

static long long apply_operation(int packet_id, const long long *values, int amount) {
    long long result = values[0];
    switch (packet_id) {
        case 0:
            for (int i = 1; i < amount; i++) result += values[i];
            return result;
        case 1:
            for (int i = 1; i < amount; i++) result *= values[i];
            return result;
        case 2:
            for (int i = 1; i < amount; i++) if (values[i] < result) result = values[i];
            return result;
        case 3:
            for (int i = 1; i < amount; i++) if (values[i] > result) result = values[i];
            return result;
        case 5: return values[0] > values[1];
        case 6: return values[0] < values[1];
        default: return values[0] == values[1];
    }
}

static long long read_packet(void) {
    // Reads the packet at position, adding its version to version_sum, and returns its value
    version_sum += read_bits(3);
    int packet_id = read_bits(3);
    if (packet_id == 4) return read_literal();

    int capacity = 8;
    int amount = 0;
    long long *values = malloc(capacity * sizeof(long long));
    int by_length = read_bits(1) == 0;
    int limit = by_length ? read_bits(15) : read_bits(11);
    if (by_length) limit += position;

    while (by_length ? position < limit : amount < limit) {
        if (amount == capacity) {
            capacity *= 2;
            values = realloc(values, capacity * sizeof(long long));
        }
        long long value = read_packet();
        values[amount++] = value;
    }

    long long result = apply_operation(packet_id, values, amount);
    free(values);
    return result;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int length = strlen(file_content[0]);
    bits = malloc(length * 4 + 1);
    for (int i = 0; i < length; i++) {
        char character = file_content[0][i];
        int value = character <= '9' ? character - '0' : character - 'A' + 10;
        for (int bit = 0; bit < 4; bit++) bits[i * 4 + bit] = (value >> (3 - bit) & 1) + '0';
    }
    bits[length * 4] = '\0';

    long long part_2_res = read_packet();
    long long part_1_res = version_sum;

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
