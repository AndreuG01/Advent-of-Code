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

// Characters the line stands for, once the quotes and escapes are read
static int memory_length(const char *line) {
    int size = strlen(line);
    int length = 0;
    for (int i = 1; i < size - 1; i++) {
        if (line[i] == '\\') i += line[i + 1] == 'x' ? 3 : 1;
        length++;
    }
    return length;
}

// Length of the line encoded again: new quotes, and " and \ get escaped
static int encoded_length(const char *line) {
    int length = strlen(line) + 2;
    for (; *line; line++) {
        if (*line == '"' || *line == '\\') length++;
    }
    return length;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    int part_1_res = 0;
    int part_2_res = 0;

    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        int size = strlen(line);
        part_1_res += size - memory_length(line);
        part_2_res += encoded_length(line) - size;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
