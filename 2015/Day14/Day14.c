#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REINDEERS 16
#define N 2503

typedef struct {
    int speed, fly_time, rest_time;
    int distance, seconds_left;
    bool flying;
    int points;
} Reindeer;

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

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    Reindeer reindeers[MAX_REINDEERS];
    int count = 0;
    for (char *line = strtok(file_content, "\n"); line != NULL; line = strtok(NULL, "\n")) {
        Reindeer *reindeer = &reindeers[count++];
        sscanf(line, "%*s can fly %d km/s for %d seconds, but then must rest for %d seconds.",
               &reindeer->speed, &reindeer->fly_time, &reindeer->rest_time);
        reindeer->distance = 0;
        reindeer->seconds_left = reindeer->fly_time;
        reindeer->flying = true;
        reindeer->points = 0;
    }

    int max_val = 0;
    for (int i = 0; i < N; i++) {
        max_val = 0;
        for (int j = 0; j < count; j++) {
            Reindeer *reindeer = &reindeers[j];
            if (reindeer->flying) reindeer->distance += reindeer->speed;
            reindeer->seconds_left--;

            if (reindeer->seconds_left == 0) {
                // Switch between flying and resting
                reindeer->flying = !reindeer->flying;
                reindeer->seconds_left = reindeer->flying ? reindeer->fly_time : reindeer->rest_time;
            }
            if (reindeer->distance > max_val) max_val = reindeer->distance;
        }
        for (int j = 0; j < count; j++) {
            if (reindeers[j].distance == max_val) reindeers[j].points++;
        }
    }

    int part_1_res = max_val;
    int part_2_res = 0;
    for (int j = 0; j < count; j++) {
        if (reindeers[j].points > part_2_res) part_2_res = reindeers[j].points;
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
