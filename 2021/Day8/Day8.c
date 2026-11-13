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

static int matches(const char *signal, const char *other) {
    int count = 0;
    for (; *other != '\0'; other++) {
        if (strchr(signal, *other) != NULL) count++;
    }
    return count;
}

static int compare_chars(const void *first, const void *second) {
    return *(const char *)first - *(const char *)second;
}

// Takes out of signals the first one with (or without, if wanted is 0) this many matches
static char *take_matching(char **signals, int *amount, const char *other, int count, int wanted) {
    for (int i = 0; i < *amount; i++) {
        if ((matches(signals[i], other) == count) == wanted) {
            char *signal = signals[i];
            signals[i] = signals[--(*amount)];
            return signal;
        }
    }
    return NULL;
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    int part_1_res = 0;
    int part_2_res = 0;

    for (int line = 0; line < num_lines; line++) {
        char *signals[10];
        char *output[4];
        int position = 0;
        for (char *field = strtok(file_content[line], " "); field != NULL; field = strtok(NULL, " ")) {
            if (field[0] == '|') continue;
            // Sorting the letters now makes the same digit always look the same
            qsort(field, strlen(field), 1, compare_chars);
            if (position < 10) signals[position] = field;
            else output[position - 10] = field;
            position++;
        }

        for (int i = 0; i < 4; i++) {
            int length = strlen(output[i]);
            if (length == 2 || length == 3 || length == 4 || length == 7) part_1_res++;
        }

        char *numbers[10];
        char *five_length_list[3];
        char *six_length_list[3];
        int five_amount = 0;
        int six_amount = 0;
        for (int i = 0; i < 10; i++) {
            int length = strlen(signals[i]);
            if (length == 2) numbers[1] = signals[i];
            else if (length == 4) numbers[4] = signals[i];
            else if (length == 3) numbers[7] = signals[i];
            else if (length == 7) numbers[8] = signals[i];
            else if (length == 5) five_length_list[five_amount++] = signals[i];
            else six_length_list[six_amount++] = signals[i];
        }

        // Given a 1 and 2, 3, 5, only the 3 has both segments of the 1
        numbers[3] = take_matching(five_length_list, &five_amount, numbers[1], 2, 1);

        // Given a 4 and 2, 5, the 5 has 3 of its segments
        numbers[5] = take_matching(five_length_list, &five_amount, numbers[4], 3, 1);

        // The remaining number is the 2
        numbers[2] = five_length_list[0];

        // Given a 7 and 0, 6, 9, only the 6 doesn't have its 3 segments
        numbers[6] = take_matching(six_length_list, &six_amount, numbers[7], 3, 0);

        // Given a 4 and 0, 9, the 9 has its 4 segments
        numbers[9] = take_matching(six_length_list, &six_amount, numbers[4], 4, 1);

        // The remaining number is the 0
        numbers[0] = six_length_list[0];

        int value = 0;
        for (int i = 0; i < 4; i++) {
            for (int number = 0; number < 10; number++) {
                if (strcmp(numbers[number], output[i]) == 0) value = value * 10 + number;
            }
        }
        part_2_res += value;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
