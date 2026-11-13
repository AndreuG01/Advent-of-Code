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

typedef struct Directory {
    struct Directory *parent;
    struct Directory *first_child;  // Names repeat in different places of the tree, so only look among the children
    struct Directory *next_sibling;
    const char *name;
    long long files;
} Directory;

static long long *all_sizes;
static int num_sizes = 0;

static Directory *new_directory(Directory *parent, const char *name) {
    Directory *dir = calloc(1, sizeof(Directory));
    dir->parent = parent;
    dir->name = name;
    return dir;
}

static long long size_files_dir(Directory *dir) {
    long long res = dir->files;
    for (Directory *child = dir->first_child; child; child = child->next_sibling) {
        res += size_files_dir(child);
    }
    all_sizes[num_sizes++] = res;
    return res;
}

int main(int argc, char **argv) {
    int count;
    char **lines = split_lines(read_file(argv[1]), &count);

    Directory *root = new_directory(NULL, "/");
    Directory *curr_dir = root;

    for (int i = 0; i < count; i++) {
        char *line = lines[i];
        if (strncmp(line, "$ cd ", 5) == 0) {
            char *target = line + 5;
            if (strcmp(target, "/") == 0) curr_dir = root;
            else if (strcmp(target, "..") == 0) curr_dir = curr_dir->parent;
            else {
                Directory *child = curr_dir->first_child;
                while (strcmp(child->name, target) != 0) child = child->next_sibling;
                curr_dir = child;
            }
        } else if (strncmp(line, "dir ", 4) == 0) {
            Directory *child = new_directory(curr_dir, line + 4);
            child->next_sibling = curr_dir->first_child;
            curr_dir->first_child = child;
        } else if (line[0] != '$') {
            curr_dir->files += atoll(line);
        }
    }

    all_sizes = malloc((count + 1) * sizeof(long long));
    long long used = size_files_dir(root);

    // The disk has 70000000, and the update needs 30000000 free
    long long to_free = 30000000 - (70000000 - used);

    long long part_1_res = 0;
    long long part_2_res = used;
    for (int i = 0; i < num_sizes; i++) {
        if (all_sizes[i] <= 100000) part_1_res += all_sizes[i];
        if (all_sizes[i] >= to_free && all_sizes[i] < part_2_res) part_2_res = all_sizes[i];
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %lld\n", part_2_res);
    return 0;
}
