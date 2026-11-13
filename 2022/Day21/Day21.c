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

#define NAMES (26 * 26 * 26 * 26)

typedef struct {
    bool is_number;
    long long value;
    int left, right;
    char op;
} Monkey;

// Names have 4 letters, so each one is a number that works as a position
static Monkey *monkeys;

static int name_index(const char *name) {
    int index = 0;
    for (int i = 0; i < 4; i++) index = index * 26 + (name[i] - 'a');
    return index;
}

static int humn;

static long long evaluate(int name) {
    const Monkey *job = &monkeys[name];
    if (job->is_number) return job->value;
    long long left = evaluate(job->left);
    long long right = evaluate(job->right);
    if (job->op == '+') return left + right;
    if (job->op == '-') return left - right;
    if (job->op == '*') return left * right;
    return left / right;
}

static bool depends_on_human(int name) {
    if (name == humn) return true;
    const Monkey *job = &monkeys[name];
    if (job->is_number) return false;
    return depends_on_human(job->left) || depends_on_human(job->right);
}

// Goes down the side with humn, undoing each operation so that name gives target
static long long solve_human(int name, long long target) {
    if (name == humn) return target;
    const Monkey *job = &monkeys[name];
    if (depends_on_human(job->left)) {
        long long right = evaluate(job->right);
        if (job->op == '+') return solve_human(job->left, target - right);
        if (job->op == '-') return solve_human(job->left, target + right);
        if (job->op == '*') return solve_human(job->left, target / right);
        return solve_human(job->left, target * right);
    }
    long long left = evaluate(job->left);
    if (job->op == '+') return solve_human(job->right, target - left);
    if (job->op == '-') return solve_human(job->right, left - target);
    if (job->op == '*') return solve_human(job->right, target / left);
    return solve_human(job->right, left / target);
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    monkeys = calloc(NAMES, sizeof(Monkey));
    for (int i = 0; i < count; i++) {
        // e.g. "root: pppw + sjmn" or "dbpl: 5"
        Monkey *job = &monkeys[name_index(lines[i])];
        const char *rest = lines[i] + 6;
        if (rest[0] >= 'a' && rest[0] <= 'z') {
            job->left = name_index(rest);
            job->op = rest[5];
            job->right = name_index(rest + 7);
        } else {
            job->is_number = true;
            job->value = atoll(rest);
        }
    }

    humn = name_index("humn");
    int root = name_index("root");

    long long part_1_res = evaluate(root);

    long long part_2_res;
    if (depends_on_human(monkeys[root].left)) {
        part_2_res = solve_human(monkeys[root].left, evaluate(monkeys[root].right));
    } else {
        part_2_res = solve_human(monkeys[root].right, evaluate(monkeys[root].left));
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
