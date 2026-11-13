#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Reads the whole file, without the last line breaks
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
    fclose(file);
    while (size > 0 && (text[size - 1] == '\n' || text[size - 1] == '\r')) size--;
    text[size] = '\0';
    return text;
}

// Splits the text into its lines, in place
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) capacity += *c == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    char *line = text;
    while (true) {
        lines[(*count)++] = line;
        char *end = strchr(line, '\n');
        if (end == NULL) break;
        *end = '\0';
        line = end + 1;
    }
    return lines;
}

#define MAX_MONKEYS 16
#define MAX_ITEMS 128

typedef struct {
    long long items[MAX_ITEMS];
    int num_items;
    char one[16], two[16];
    char op;
    int divisible_test;
    int true_dest;
    int false_dest;
    long long inspect_items;
} Monkey;

static char **lines;
static int num_lines;

static int last_number(const char *line) {
    return atoi(strrchr(line, ' ') + 1);
}

static void parse_monkey(Monkey *monkey, char **text) {
    memset(monkey, 0, sizeof(Monkey));
    for (char *c = text[1]; *c;) {
        if (*c >= '0' && *c <= '9') monkey->items[monkey->num_items++] = strtoll(c, &c, 10);
        else c++;
    }
    sscanf(strstr(text[2], "= ") + 2, "%15s %c %15s", monkey->one, &monkey->op, monkey->two);
    monkey->divisible_test = last_number(text[3]);
    monkey->true_dest = last_number(text[4]);
    monkey->false_dest = last_number(text[5]);
}

static long long compute_level(const Monkey *monkey, long long worry_level) {
    long long one = strcmp(monkey->one, "old") == 0 ? worry_level : atoll(monkey->one);
    long long two = strcmp(monkey->two, "old") == 0 ? worry_level : atoll(monkey->two);
    return monkey->op == '+' ? one + two : one * two;
}

static long long compute_monkeys(bool part_a) {
    static Monkey monkeys[MAX_MONKEYS];
    int num_monkeys = 0;
    long long mod = 1;
    for (int i = 0; i + 5 < num_lines; i += 7) {
        parse_monkey(&monkeys[num_monkeys], lines + i);
        mod *= monkeys[num_monkeys].divisible_test;
        num_monkeys++;
    }

    int rounds = part_a ? 20 : 10000;
    for (int round = 0; round < rounds; round++) {
        for (int i = 0; i < num_monkeys; i++) {
            Monkey *monkey = &monkeys[i];
            for (int j = 0; j < monkey->num_items; j++) {
                long long worry_level = compute_level(monkey, monkey->items[j]);
                if (part_a) worry_level /= 3;
                else worry_level %= mod;

                int dest = worry_level % monkey->divisible_test == 0 ? monkey->true_dest : monkey->false_dest;
                monkeys[dest].items[monkeys[dest].num_items++] = worry_level;
                monkey->inspect_items++;
            }
            monkey->num_items = 0;
        }
    }

    long long first = 0, second = 0;
    for (int i = 0; i < num_monkeys; i++) {
        long long inspected = monkeys[i].inspect_items;
        if (inspected > first) {
            second = first;
            first = inspected;
        } else if (inspected > second) {
            second = inspected;
        }
    }
    return first * second;
}

int main(int argc, char **argv) {
    lines = split_lines(read_file(argv[1]), &num_lines);

    long long part_1_res = compute_monkeys(true);
    long long part_2_res = compute_monkeys(false);

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
