#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUSES 128

// The whole file, without the whitespace at the end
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
    fclose(file);
    while (size > 0 && isspace((unsigned char) content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

// Cuts the text at every newline and returns the lines
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*count)++] = c + 1;
        }
    }
    return lines;
}

typedef struct {
    int position;
    long long id;
} Bus;

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long long part_1_res = 0;
    long long part_2_res = 0;

    int count;
    char **lines = split_lines(file_content, &count);
    long long earliest = atoll(lines[0]);

    // Ignoring the buses out of service
    Bus buses[MAX_BUSES];
    int num_buses = 0;
    int position = 0;
    for (char *text = strtok(lines[1], ","); text != NULL; text = strtok(NULL, ",")) {
        if (strcmp(text, "x") != 0) buses[num_buses++] = (Bus) {position, atoll(text)};
        position++;
    }

    long long best_wait = -1;
    for (int i = 0; i < num_buses; i++) {
        long long wait = (buses[i].id - earliest % buses[i].id) % buses[i].id;
        if (best_wait == -1 || wait < best_wait) {
            best_wait = wait;
            part_1_res = buses[i].id * wait;
        }
    }

    // Part 2: once a timestamp works for some buses, it works again every lcm of them
    // (the IDs are prime, so their product), so each new bus is found jumping by that step
    long long step = 1;
    for (int i = 0; i < num_buses; i++) {
        while ((part_2_res + buses[i].position) % buses[i].id != 0) {
            part_2_res += step;
        }
        step *= buses[i].id;
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
