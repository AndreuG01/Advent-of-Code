#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *read_input(const char *path) {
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
    while (size > 0 && isspace((unsigned char)content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

#define MAX_SIZE 16

typedef struct {
    char kind;
    int a, b; // the spin, two positions, or two names
} Move;

static Move *moves;
static int move_count = 0;
static int size;

static void dance(char *programs) {
    char rotated[MAX_SIZE + 1];
    for (int i = 0; i < move_count; i++) {
        Move move = moves[i];
        if (move.kind == 's') {
            if (move.a < size) {
                int cut = size - move.a;
                memcpy(rotated, programs + cut, move.a);
                memcpy(rotated + move.a, programs, cut);
                memcpy(programs, rotated, size);
            }
        } else {
            int a = move.a;
            int b = move.b;
            if (move.kind == 'p') {
                a = strchr(programs, move.a) - programs;
                b = strchr(programs, move.b) - programs;
            }
            char swap = programs[a];
            programs[a] = programs[b];
            programs[b] = swap;
        }
    }
}

int main(int argc, char **argv) {
    char *file_content = read_input(argv[1]);

    for (char *word = strtok(file_content, ","); word != NULL; word = strtok(NULL, ",")) {
        moves = realloc(moves, (move_count + 1) * sizeof(Move));
        Move *move = &moves[move_count++];
        move->kind = word[0];
        if (word[0] == 's') {
            move->a = atoi(word + 1);
        } else if (word[0] == 'x') {
            sscanf(word + 1, "%d/%d", &move->a, &move->b);
        } else {
            move->a = word[1];
            move->b = word[3];
        }
    }

    // The example dances with five programs instead of sixteen
    size = strstr(argv[1], "example") != NULL ? 5 : 16;

    char start[MAX_SIZE + 1] = {0};
    for (int i = 0; i < size; i++) start[i] = 'a' + i;

    char part_1_res[MAX_SIZE + 1];
    strcpy(part_1_res, start);
    dance(part_1_res);

    // The dance repeats after a few rounds, so a billion dances need only the remainder
    char (*orders)[MAX_SIZE + 1] = NULL;
    int order_count = 0;
    char programs[MAX_SIZE + 1];
    strcpy(programs, start);
    while (1) {
        int found = 0;
        for (int i = 0; i < order_count; i++) {
            if (strcmp(orders[i], programs) == 0) found = 1;
        }
        if (found) break;
        orders = realloc(orders, (order_count + 1) * sizeof(*orders));
        strcpy(orders[order_count++], programs);
        dance(programs);
    }

    printf("Part 1 res: %s\n", part_1_res);
    printf("Part 2 res: %s\n", orders[1000000000 % order_count]);
    return 0;
}
