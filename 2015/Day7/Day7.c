#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MASK 0xFFFF // signals are 16-bit
#define MAX_WIRES 1024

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

// Instructions are not in order, so first store how each wire is computed,
// then resolve wires recursively (memoized) when asked for.
typedef struct {
    char name[8];
    char tokens[3][8];
    int num_tokens;
    bool cached;
    int value;
} Wire;

static Wire circuit[MAX_WIRES];
static int num_wires = 0;

static Wire *find_wire(const char *name) {
    for (int i = 0; i < num_wires; i++) {
        if (strcmp(circuit[i].name, name) == 0) return &circuit[i];
    }
    return NULL;
}

static int signal_of(const char *operand) {
    if (isdigit((unsigned char)operand[0])) return atoi(operand);

    Wire *wire = find_wire(operand);
    if (wire->cached) return wire->value;

    int res;
    if (wire->num_tokens == 1) {
        // e.g. "123 -> x" or "lx -> a"
        res = signal_of(wire->tokens[0]);
    } else if (wire->num_tokens == 2) {
        // NOT x
        res = ~signal_of(wire->tokens[1]) & MASK;
    } else {
        int one = signal_of(wire->tokens[0]);
        int two = signal_of(wire->tokens[2]);
        const char *action = wire->tokens[1];
        if (strcmp(action, "AND") == 0) res = one & two;
        else if (strcmp(action, "OR") == 0) res = one | two;
        else if (strcmp(action, "LSHIFT") == 0) res = (one << two) & MASK;
        else res = one >> two;
    }
    wire->value = res;
    wire->cached = true;
    return res;
}

static int compare_wires(const void *a, const void *b) {
    return strcmp(((const Wire *)a)->name, ((const Wire *)b)->name);
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        Wire *wire = &circuit[num_wires++];
        char *arrow = strstr(line, " -> ");
        strcpy(wire->name, arrow + 4);
        *arrow = 0;
        wire->num_tokens = sscanf(line, "%7s %7s %7s", wire->tokens[0], wire->tokens[1], wire->tokens[2]);
    }

    Wire *a = find_wire("a");
    if (a != NULL) {
        part_1_res = signal_of("a");

        // Part 2: override wire b with part 1's signal, reset all wires and rerun
        Wire *b = find_wire("b");
        snprintf(b->tokens[0], sizeof(b->tokens[0]), "%d", part_1_res);
        b->num_tokens = 1;
        for (int i = 0; i < num_wires; i++) circuit[i].cached = false;
        part_2_res = signal_of("a");
    } else {
        // The example has no wire "a": show every wire instead
        qsort(circuit, num_wires, sizeof(Wire), compare_wires);
        for (int i = 0; i < num_wires; i++) printf("%s: %d\n", circuit[i].name, signal_of(circuit[i].name));
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
