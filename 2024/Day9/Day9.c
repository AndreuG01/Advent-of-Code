#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef long long ll;

static char *read_text(const char *path) {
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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

// Splits the file in place, keeping the empty lines
static char **read_lines(const char *path, int *num_lines) {
    char *text = read_text(path);
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(sizeof(char *) * (capacity + 1));
    *num_lines = 0;
    lines[(*num_lines)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*num_lines)++] = c + 1;
        }
    }
    return lines;
}

typedef struct {
    int start, length;
} Span;

// Free cells are -1, the rest hold the id of their file
static ll checksum(const int *disk, int size) {
    ll res = 0;
    for (int i = 0; i < size; i++) {
        if (disk[i] != -1) res += (ll)i * disk[i];
    }
    return res;
}

static ll part_1(const int *original, int size) {
    int *disk = malloc(sizeof(int) * size);
    memcpy(disk, original, sizeof(int) * size);
    int left = 0, right = size - 1;
    while (true) {
        while (left < size && disk[left] != -1) left++;
        while (right > 0 && disk[right] == -1) right--;
        if (left >= right) break;
        disk[left] = disk[right];
        disk[right] = -1;
    }
    ll res = checksum(disk, size);
    free(disk);
    return res;
}

static ll part_2(const int *original, int size, Span *slots_available, int num_slots, const Span *nums_available, int num_nums) {
    int *disk = malloc(sizeof(int) * size);
    memcpy(disk, original, sizeof(int) * size);
    for (int i = num_nums - 1; i >= 0; i--) {
        Span curr_num = nums_available[i];
        for (int j = 0; j < num_slots; j++) {
            Span curr_slot = slots_available[j];
            if (curr_slot.start == 0 && curr_slot.length == 0) continue;
            if (curr_num.start <= curr_slot.start) break;
            if (curr_num.length <= curr_slot.length) {
                int add_num = disk[curr_num.start];
                for (int tmp = 0; tmp < curr_num.length; tmp++) {
                    disk[curr_slot.start + tmp] = add_num;
                    disk[curr_num.start + tmp] = -1;
                }
                if (curr_num.length == curr_slot.length) {
                    slots_available[j] = (Span){0, 0};
                } else {
                    slots_available[j].start += curr_num.length;
                    slots_available[j].length -= curr_num.length;
                    slots_available[num_slots++] = curr_num;
                }
                break;
            }
        }
    }
    ll res = checksum(disk, size);
    free(disk);
    return res;
}

int main(int argc, char **argv) {
    char *file_content = read_text(argv[1]);
    int length = strlen(file_content);

    int *disk = malloc(sizeof(int) * length * 9);
    int size = 0;
    // Every file can leave a new free slot behind, so make room for them too
    Span *slots_available = malloc(sizeof(Span) * length * 2);
    Span *nums_available = malloc(sizeof(Span) * length);
    int num_slots = 0, num_nums = 0;
    for (int i = 0; i < length; i++) {
        int block = file_content[i] - '0';
        if (block == 0) continue;
        if (i % 2 == 0) nums_available[num_nums++] = (Span){size, block};
        else slots_available[num_slots++] = (Span){size, block};
        for (int tmp = 0; tmp < block; tmp++) disk[size++] = i % 2 == 0 ? i / 2 : -1;
    }

    printf("Part 1 res: %lld\n", part_1(disk, size));
    printf("Part 2 res: %lld\n", part_2(disk, size, slots_available, num_slots, nums_available, num_nums));
    return 0;
}
