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

typedef struct {
    int number[5][5];
    int visited[5][5];
} Bingo;

static int *all_numbers;
static int num_bingos;

static Bingo *read_bingos(void) {
    Bingo *bingos = calloc(num_bingos, sizeof(Bingo));
    for (int i = 0; i < num_bingos * 25; i++) {
        bingos[i / 25].number[i % 25 / 5][i % 5] = all_numbers[i];
    }
    return bingos;
}

static int bingo_wins(const Bingo *bingo) {
    for (int i = 0; i < 5; i++) {
        int row_done = 1;
        int column_done = 1;
        for (int j = 0; j < 5; j++) {
            row_done = row_done && bingo->visited[i][j];
            column_done = column_done && bingo->visited[j][i];
        }
        if (row_done || column_done) return 1;
    }
    return 0;
}

// Returns the position of the first bingo that wins, or -1
static int get_winning_bingo(const Bingo *bingos, int amount) {
    for (int i = 0; i < amount; i++) {
        if (bingo_wins(&bingos[i])) return i;
    }
    return -1;
}

static void mark_number_visited(Bingo *bingos, int amount, int number) {
    for (int i = 0; i < amount; i++) {
        for (int j = 0; j < 25; j++) {
            if (bingos[i].number[j / 5][j % 5] == number) bingos[i].visited[j / 5][j % 5] = 1;
        }
    }
}

static int get_score_bingo(const Bingo *bingo, int last_num_called) {
    int total = 0;
    for (int j = 0; j < 25; j++) {
        if (!bingo->visited[j / 5][j % 5]) total += bingo->number[j / 5][j % 5];
    }
    return total * last_num_called;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int capacity = 25 * num_lines;
    all_numbers = malloc(capacity * sizeof(int));
    int amount_numbers = 0;
    for (int i = 1; i < num_lines; i++) {
        for (char *field = strtok(file_content[i], " "); field != NULL; field = strtok(NULL, " ")) {
            all_numbers[amount_numbers++] = atoi(field);
        }
    }
    num_bingos = amount_numbers / 25;

    int int_numbers[256];
    int amount_called = 0;
    for (char *field = strtok(file_content[0], ","); field != NULL; field = strtok(NULL, ",")) {
        int_numbers[amount_called++] = atoi(field);
    }

    int part_1_res = 0;
    int part_2_res = 0;

    // Part 1: the first bingo to win
    Bingo *all_bingos = read_bingos();
    int amount = num_bingos;
    for (int i = 0; i < amount_called; i++) {
        mark_number_visited(all_bingos, amount, int_numbers[i]);
        int winning_bingo = get_winning_bingo(all_bingos, amount);
        if (winning_bingo != -1) {
            part_1_res = get_score_bingo(&all_bingos[winning_bingo], int_numbers[i]);
            break;
        }
    }
    free(all_bingos);

    // Part 2: the last bingo to win
    all_bingos = read_bingos();
    for (int i = 0; i < amount_called; i++) {
        mark_number_visited(all_bingos, amount, int_numbers[i]);
        int winning_bingo = get_winning_bingo(all_bingos, amount);
        // More than one bingo can win at the same time, so all the winning ones have to go
        while (winning_bingo != -1 && amount != 1) {
            memmove(&all_bingos[winning_bingo], &all_bingos[winning_bingo + 1], (amount - winning_bingo - 1) * sizeof(Bingo));
            amount--;
            winning_bingo = get_winning_bingo(all_bingos, amount);
        }
        if (winning_bingo != -1 && amount == 1) {
            part_2_res = get_score_bingo(&all_bingos[winning_bingo], int_numbers[i]);
            break;
        }
    }
    free(all_bingos);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
