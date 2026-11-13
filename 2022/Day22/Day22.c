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

typedef struct {
    int number;
    char turn;
} Step;

typedef struct {
    int x, y, z;
} Vec;

// A face of the cube, with its place in the map and how it sits in 3D:
// right and down are the map directions, and normal points out of the cube
typedef struct {
    int row, column;
    Vec right, down, normal;
} Face;

static const int DI[] = {0, 1, 0, -1};
static const int DJ[] = {1, 0, -1, 0};

static char **board;
static int height, width;
static Step *steps;
static int num_steps = 0;

static char tile(int i, int j) {
    if (i < 0 || i >= height || j < 0 || j >= width) return ' ';
    return board[i][j];
}

static int turned(int facing, char turn) {
    if (turn == 'R') return (facing + 1) % 4;
    if (turn == 'L') return (facing + 3) % 4;
    return facing;
}

static int password(int i, int j, int facing) {
    return 1000 * (i + 1) + 4 * (j + 1) + facing;
}

static int first_tile(void) {
    return strchr(board[0], '.') - board[0];
}

static int walk_flat(void) {
    int i = 0, j = first_tile(), facing = 0;
    for (int s = 0; s < num_steps; s++) {
        for (int k = 0; k < steps[s].number; k++) {
            int next_i = i, next_j = j;
            // Keep going around the map until coming back to a tile
            do {
                next_i = (next_i + DI[facing] + height) % height;
                next_j = (next_j + DJ[facing] + width) % width;
            } while (tile(next_i, next_j) == ' ');
            if (tile(next_i, next_j) == '#') break;
            i = next_i;
            j = next_j;
        }
        facing = turned(facing, steps[s].turn);
    }
    return password(i, j, facing);
}

static Vec negate(Vec a) {
    return (Vec){-a.x, -a.y, -a.z};
}

static Vec add(Vec a, Vec b) {
    return (Vec){a.x + b.x, a.y + b.y, a.z + b.z};
}

static Vec scale(Vec a, int k) {
    return (Vec){a.x * k, a.y * k, a.z * k};
}

static int dot(Vec a, Vec b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static bool same(Vec a, Vec b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

static Vec heading_of(const Face *face, int facing) {
    if (facing == 0) return face->right;
    if (facing == 1) return face->down;
    if (facing == 2) return negate(face->right);
    return negate(face->down);
}

// Folds the map: walking over an edge of a face turns right, down and normal around that edge
static void fold_cube(int size, Face *faces) {
    int first_column = 0;
    while (board[0][first_column] == ' ') first_column++;
    first_column /= size;

    faces[0] = (Face){0, first_column, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    int num_faces = 1;
    for (int k = 0; k < num_faces; k++) {
        Face face = faces[k];
        for (int direction = 0; direction < 4; direction++) {
            int row = face.row + DI[direction];
            int column = face.column + DJ[direction];
            bool seen = false;
            for (int f = 0; f < num_faces; f++) {
                if (faces[f].row == row && faces[f].column == column) seen = true;
            }
            if (tile(row * size, column * size) == ' ' || seen) continue;

            Face next = face;
            next.row = row;
            next.column = column;
            if (direction == 0) {
                next.normal = face.right;
                next.right = negate(face.normal);
            } else if (direction == 1) {
                next.normal = face.down;
                next.down = negate(face.normal);
            } else if (direction == 2) {
                next.normal = negate(face.right);
                next.right = face.normal;
            } else {
                next.normal = negate(face.down);
                next.down = face.normal;
            }
            faces[num_faces++] = next;
        }
    }
}

static int walk_cube(void) {
    int tiles = 0;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) tiles += board[i][j] != ' ';
    }
    int size = 1;
    while ((size + 1) * (size + 1) <= tiles / 6) size++;

    Face faces[6];
    fold_cube(size, faces);

    int i = 0, j = first_tile(), facing = 0;
    for (int s = 0; s < num_steps; s++) {
        for (int k = 0; k < steps[s].number; k++) {
            int next_i = i + DI[facing], next_j = j + DJ[facing], next_facing = facing;
            bool same_face = next_i >= 0 && next_j >= 0 && next_i / size == i / size && next_j / size == j / size;
            if (!same_face) {
                const Face *face = NULL;
                const Face *other = NULL;
                for (int f = 0; f < 6; f++) {
                    if (faces[f].row == i / size && faces[f].column == j / size) face = &faces[f];
                }
                Vec heading = heading_of(face, facing);
                // Over the edge, the new face looks where we were heading and we now go against the old normal
                for (int f = 0; f < 6; f++) {
                    if (same(faces[f].normal, heading)) other = &faces[f];
                }
                Vec new_heading = negate(face->normal);

                // Tiles use doubled coordinates from the centre of the face, so that they are always integers
                Vec position = add(scale(face->right, 2 * (j % size) + 1 - size), scale(face->down, 2 * (i % size) + 1 - size));
                Vec along_edge = add(position, scale(heading, -dot(position, heading)));
                Vec arrival = add(along_edge, scale(new_heading, 1 - size));
                next_i = other->row * size + (dot(arrival, other->down) + size - 1) / 2;
                next_j = other->column * size + (dot(arrival, other->right) + size - 1) / 2;
                for (int f = 0; f < 4; f++) {
                    if (same(heading_of(other, f), new_heading)) next_facing = f;
                }
            }

            if (tile(next_i, next_j) == '#') break;
            i = next_i;
            j = next_j;
            facing = next_facing;
        }
        facing = turned(facing, steps[s].turn);
    }
    return password(i, j, facing);
}

int main(int argc, char **argv) {
    char *text = read_file(argv[1]);
    char *separator = strstr(text, "\n\n");
    *separator = '\0';
    char *path = separator + 2;

    char **rows = split_lines(text, &height);
    for (int i = 0; i < height; i++) {
        int length = strlen(rows[i]);
        if (length > width) width = length;
    }
    board = malloc(height * sizeof(char *));
    for (int i = 0; i < height; i++) {
        board[i] = malloc(width + 1);
        memset(board[i], ' ', width);
        memcpy(board[i], rows[i], strlen(rows[i]));
        board[i][width] = '\0';
    }

    // How much to walk, and where to turn afterwards
    steps = malloc((strlen(path) + 1) * sizeof(Step));
    for (char *c = path; *c;) {
        Step *step = &steps[num_steps++];
        step->number = strtol(c, &c, 10);
        step->turn = '\0';
        if (*c == 'R' || *c == 'L') step->turn = *c++;
    }

    int part_1_res = walk_flat();
    int part_2_res = walk_cube();

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
