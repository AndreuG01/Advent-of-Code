#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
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
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    fclose(file);
    return text;
}

// A queue over an array that only moves forward: every elf enters it a few times at most
typedef struct {
    int *elves;
    int head, tail;
} Queue;

static Queue new_queue(int capacity) {
    return (Queue){malloc(capacity * sizeof(int)), 0, 0};
}

static void push(Queue *queue, int elf) {
    queue->elves[queue->tail++] = elf;
}

static int pop(Queue *queue) {
    return queue->elves[queue->head++];
}

static int size(const Queue *queue) {
    return queue->tail - queue->head;
}

static int steal_from_next(int num_elves) {
    Queue elves = new_queue(2 * num_elves + 2);
    for (int elf = 1; elf <= num_elves; elf++) push(&elves, elf);
    while (size(&elves) > 1) {
        push(&elves, pop(&elves));  // the current elf goes to the back
        pop(&elves);                // and the next one leaves
    }
    return elves.elves[elves.head];
}

static int steal_from_across(int num_elves) {
    // Two halves: the current elf is the front of left, the one across is the
    // front of right. Removing from the middle of an array would be far too slow
    Queue left = new_queue(2 * num_elves + 2), right = new_queue(2 * num_elves + 2);
    for (int elf = 1; elf <= num_elves; elf++) push(elf <= num_elves / 2 ? &left : &right, elf);
    while (size(&left) > 0) {
        pop(&right);
        push(&right, pop(&left));
        // The current elf moved to the other side: balance the halves again
        if (size(&right) - size(&left) > 1) push(&left, pop(&right));
    }
    return right.elves[right.head];
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);
    int num_elves = atoi(file_content);

    int part_1_res = steal_from_next(num_elves);
    int part_2_res = steal_from_across(num_elves);

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
