#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TILES 144
#define MAX_SIDE 12        // tiles in a row of the image
#define MAX_SIZE 100       // cells in a row of the image
#define BORDER_SIZE 16
#define MONSTER_ROWS 3
#define MONSTER_COLS 20

// The whole file, without the whitespace at the end
static char *read_file(const char *path) {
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
    while (size > 0 && isspace((unsigned char) content[size - 1])) size--;
    content[size] = '\0';
    return content;
}

// Cuts the text at every empty line and returns the blocks
static char **split_blocks(char *text, int *count) {
    int capacity = 1;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) capacity++;
    char **blocks = malloc(capacity * sizeof(char *));
    *count = 0;
    blocks[(*count)++] = text;
    for (char *c = strstr(text, "\n\n"); c != NULL; c = strstr(c + 2, "\n\n")) {
        c[0] = '\0';
        blocks[(*count)++] = c + 2;
    }
    return blocks;
}

// Cuts the text at every newline and returns the lines
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *c = text; *c; c++) {
        if (*c == '\n') capacity++;
    }
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *c = text; *c; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[(*count)++] = c + 1;
        }
    }
    return lines;
}

// A square of cells: a tile or the whole image
typedef struct {
    int size;
    char cells[MAX_SIZE][MAX_SIZE];
} Grid;

typedef struct {
    char border[BORDER_SIZE];
    int ids[4];
    int count;
} BorderTiles;

static Grid tiles[MAX_TILES];
static int tile_ids[MAX_TILES];
static int num_tiles = 0;

// tiles_with[i] = the IDs of the tiles that have that border
static BorderTiles tiles_with[MAX_TILES * 4];
static int num_borders = 0;

static const Grid *tile_of(int tile_id) {
    for (int i = 0; i < num_tiles; i++) {
        if (tile_ids[i] == tile_id) return &tiles[i];
    }
    return NULL;
}

// Top, right, bottom and left
static void borders(const Grid *tile, char res[4][BORDER_SIZE]) {
    int size = tile->size;
    for (int i = 0; i < size; i++) {
        res[0][i] = tile->cells[0][i];
        res[1][i] = tile->cells[i][size - 1];
        res[2][i] = tile->cells[size - 1][i];
        res[3][i] = tile->cells[i][0];
    }
    for (int side = 0; side < 4; side++) res[side][size] = '\0';
}

// A flipped tile has its border reversed, so both ways count as the same border
static void canonical(const char *border, char *res) {
    int size = strlen(border);
    for (int i = 0; i < size; i++) res[i] = border[size - 1 - i];
    res[size] = '\0';
    if (strcmp(border, res) < 0) strcpy(res, border);
}

// The tiles with that border, adding them to the table if it is new
static BorderTiles *find_border(const char *border) {
    char key[BORDER_SIZE];
    canonical(border, key);
    for (int i = 0; i < num_borders; i++) {
        if (strcmp(tiles_with[i].border, key) == 0) return &tiles_with[i];
    }
    strcpy(tiles_with[num_borders].border, key);
    return &tiles_with[num_borders++];
}

static bool is_outer(const char *border) {
    return find_border(border)->count == 1;
}

static void rotate(Grid *tile) {
    static Grid res;
    res.size = tile->size;
    for (int col = 0; col < tile->size; col++) {
        for (int i = 0; i < tile->size; i++) {
            res.cells[col][i] = tile->cells[tile->size - 1 - i][col];
        }
    }
    *tile = res;
}

// The four rotations of the tile, and the same flipped
static void orientations(const Grid *tile, Grid *res) {
    Grid current = *tile;
    for (int i = 0; i < 4; i++) {
        rotate(&current);
        res[2 * i] = current;
        res[2 * i + 1].size = current.size;
        for (int row = 0; row < current.size; row++) {
            for (int col = 0; col < current.size; col++) {
                res[2 * i + 1].cells[row][col] = current.cells[row][current.size - 1 - col];
            }
        }
    }
}

// The other tile with that border, turned so its side (0 top, 3 left) is that border
static int neighbour(int tile_id, const char *border, int side, Grid *res) {
    const BorderTiles *found = find_border(border);
    int other_id = found->ids[0] != tile_id ? found->ids[0] : found->ids[1];

    Grid options[8];
    orientations(tile_of(other_id), options);
    for (int i = 0; i < 8; i++) {
        char sides[4][BORDER_SIZE];
        borders(&options[i], sides);
        if (strcmp(sides[side], border) == 0) {
            *res = options[i];
            break;
        }
    }
    return other_id;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    long long part_1_res = 1;
    int part_2_res = 0;

    int num_blocks;
    char **blocks = split_blocks(file_content, &num_blocks);
    for (int i = 0; i < num_blocks; i++) {
        int count;
        char **lines = split_lines(blocks[i], &count);
        tile_ids[num_tiles] = atoi(lines[0] + 5);  // e.g. "Tile 2311:"
        tiles[num_tiles].size = count - 1;
        for (int row = 1; row < count; row++) {
            memcpy(tiles[num_tiles].cells[row - 1], lines[row], count - 1);
        }
        num_tiles++;
    }

    for (int i = 0; i < num_tiles; i++) {
        char sides[4][BORDER_SIZE];
        borders(&tiles[i], sides);
        for (int side = 0; side < 4; side++) {
            BorderTiles *found = find_border(sides[side]);
            found->ids[found->count++] = tile_ids[i];
        }
    }

    // The corners are the tiles with two borders that match nothing
    int first_corner = 0;
    for (int i = 0; i < num_tiles; i++) {
        char sides[4][BORDER_SIZE];
        borders(&tiles[i], sides);
        int outer = 0;
        for (int side = 0; side < 4; side++) {
            if (is_outer(sides[side])) outer++;
        }
        if (outer == 2) {
            if (first_corner == 0) first_corner = tile_ids[i];
            part_1_res *= tile_ids[i];
        }
    }

    // Part 2: start at a corner turned to be the top left one, and go on from there
    int size = (int) sqrt(num_tiles);
    int first_id = first_corner;
    static Grid first_tile;
    static Grid options[8];
    orientations(tile_of(first_id), options);
    for (int i = 0; i < 8; i++) {
        char sides[4][BORDER_SIZE];
        borders(&options[i], sides);
        if (is_outer(sides[0]) && is_outer(sides[3])) {
            first_tile = options[i];
            break;
        }
    }

    static Grid image;
    static Grid row_tiles[MAX_SIDE];
    int tile_size = first_tile.size;
    image.size = size * (tile_size - 2);
    for (int tile_row = 0; tile_row < size; tile_row++) {
        row_tiles[0] = first_tile;
        int tile_id = first_id;
        for (int i = 1; i < size; i++) {
            char sides[4][BORDER_SIZE];
            borders(&row_tiles[i - 1], sides);
            tile_id = neighbour(tile_id, sides[1], 3, &row_tiles[i]);
        }
        if (tile_row < size - 1) {
            char sides[4][BORDER_SIZE];
            borders(&first_tile, sides);
            first_id = neighbour(first_id, sides[2], 0, &first_tile);
        }

        // Without the borders of the tiles
        for (int line = 1; line < tile_size - 1; line++) {
            for (int i = 0; i < size; i++) {
                memcpy(&image.cells[tile_row * (tile_size - 2) + line - 1][i * (tile_size - 2)],
                       &row_tiles[i].cells[line][1], tile_size - 2);
            }
        }
    }

    const char *monster[MONSTER_ROWS] = {
        "                  # ",
        "#    ##    ##    ###",
        " #  #  #  #  #  #   ",
    };

    // Only one orientation of the image has monsters
    static Grid pictures[8];
    orientations(&image, pictures);
    for (int i = 0; i < 8; i++) {
        const Grid *picture = &pictures[i];
        static bool found[MAX_SIZE][MAX_SIZE];
        memset(found, 0, sizeof(found));
        int num_found = 0;

        for (int row = 0; row < picture->size - MONSTER_ROWS + 1; row++) {
            for (int col = 0; col < picture->size - MONSTER_COLS + 1; col++) {
                bool is_monster = true;
                for (int r = 0; r < MONSTER_ROWS; r++) {
                    for (int c = 0; c < MONSTER_COLS; c++) {
                        if (monster[r][c] == '#' && picture->cells[row + r][col + c] != '#') is_monster = false;
                    }
                }
                if (!is_monster) continue;
                for (int r = 0; r < MONSTER_ROWS; r++) {
                    for (int c = 0; c < MONSTER_COLS; c++) {
                        if (monster[r][c] == '#' && !found[row + r][col + c]) {
                            found[row + r][col + c] = true;
                            num_found++;
                        }
                    }
                }
            }
        }

        if (num_found > 0) {
            part_2_res = -num_found;
            for (int row = 0; row < picture->size; row++) {
                for (int col = 0; col < picture->size; col++) {
                    if (picture->cells[row][col] == '#') part_2_res++;
                }
            }
        }
    }

    printf("Part 1 res: %lld\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
