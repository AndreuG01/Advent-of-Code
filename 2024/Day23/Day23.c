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

// Names are two letters, so each computer is a number in base 26 and the
// numbers sort in alphabetical order
#define COMPUTERS (26 * 26)

typedef struct {
    bool has[COMPUTERS];
} Group;

static bool connections[COMPUTERS][COMPUTERS];
static Group lan_party;
static int lan_party_size;

static int computer_id(const char *name) {
    return (name[0] - 'a') * 26 + (name[1] - 'a');
}

static int group_size(const Group *group) {
    int size = 0;
    for (int i = 0; i < COMPUTERS; i++) size += group->has[i];
    return size;
}

static Group neighbours_in(const Group *group, int node) {
    Group res;
    for (int i = 0; i < COMPUTERS; i++) res.has[i] = group->has[i] && connections[node][i];
    return res;
}

// Bron-Kerbosch builds every maximal group by extending the current one with
// candidates connected to all its members. Picking a pivot avoids trying
// candidates that would only lead to groups already found through the pivot.
static void bron_kerbosch(Group group, Group candidates, Group excluded) {
    int pivot = -1, pivot_neighbours = -1;
    for (int node = 0; node < COMPUTERS; node++) {
        if (!candidates.has[node] && !excluded.has[node]) continue;
        Group shared = neighbours_in(&candidates, node);
        int neighbours = group_size(&shared);
        if (neighbours > pivot_neighbours) {
            pivot = node;
            pivot_neighbours = neighbours;
        }
    }
    if (pivot == -1) {
        // The maximal groups are checked as they appear, so there's no need to keep them
        int size = group_size(&group);
        if (size > lan_party_size) {
            lan_party = group;
            lan_party_size = size;
        }
        return;
    }

    for (int node = 0; node < COMPUTERS; node++) {
        if (!candidates.has[node] || connections[pivot][node]) continue;
        Group extended = group;
        extended.has[node] = true;
        bron_kerbosch(extended, neighbours_in(&candidates, node), neighbours_in(&excluded, node));
        candidates.has[node] = false;
        excluded.has[node] = true;
    }
}

int main(int argc, char **argv) {
    int num_lines;
    char **file_content = read_lines(argv[1], &num_lines);

    Group computers = {{false}};
    for (int i = 0; i < num_lines; i++) {
        int a = computer_id(file_content[i]), b = computer_id(file_content[i] + 3);
        connections[a][b] = true;
        connections[b][a] = true;
        computers.has[a] = true;
        computers.has[b] = true;
    }

    // For every computer, any two of its neighbours that are also connected to
    // each other form a triangle with it. Only looking at triangles in
    // alphabetical order removes the duplicates found from each of the three corners.
    int part_1_res = 0;
    for (int computer = 0; computer < COMPUTERS; computer++) {
        for (int a = computer + 1; a < COMPUTERS; a++) {
            if (!connections[computer][a]) continue;
            for (int b = a + 1; b < COMPUTERS; b++) {
                if (connections[computer][b] && connections[a][b]) {
                    if (computer / 26 == 't' - 'a' || a / 26 == 't' - 'a' || b / 26 == 't' - 'a') part_1_res++;
                }
            }
        }
    }
    printf("Part 1 res: %d\n", part_1_res);

    // Part 2: the LAN party is the largest group where everyone is connected to
    // everyone else (the maximum clique)
    Group empty = {{false}};
    bron_kerbosch(empty, computers, empty);

    printf("Part 2 res: ");
    bool first = true;
    for (int computer = 0; computer < COMPUTERS; computer++) {
        if (lan_party.has[computer]) {
            printf("%s%c%c", first ? "" : ",", 'a' + computer / 26, 'a' + computer % 26);
            first = false;
        }
    }
    printf("\n");
    return 0;
}
