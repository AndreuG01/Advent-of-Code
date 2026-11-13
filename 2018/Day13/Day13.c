#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cuts the text in place and returns where each line starts
static char **split_lines(char *text, int *count) {
    int capacity = 1;
    for (char *p = text; *p; p++) capacity += *p == '\n';
    char **lines = malloc(capacity * sizeof(char *));
    *count = 0;
    lines[(*count)++] = text;
    for (char *p = text; *p; p++) {
        if (*p == '\n') {
            *p = '\0';
            lines[(*count)++] = p + 1;
        }
    }
    return lines;
}

typedef struct {
    int x, y, dx, dy;
    int turns;
    bool crashed;
} Cart;

static char **grid;

static void move(Cart *cart) {
    cart->x += cart->dx;
    cart->y += cart->dy;
    char track = grid[cart->y][cart->x];
    int dx = cart->dx;
    int dy = cart->dy;
    if (track == '/') {
        cart->dx = -dy;
        cart->dy = -dx;
    } else if (track == '\\') {
        cart->dx = dy;
        cart->dy = dx;
    } else if (track == '+') {
        // Left, straight, right, and again
        if (cart->turns % 3 == 0) {
            cart->dx = dy;
            cart->dy = -dx;
        } else if (cart->turns % 3 == 2) {
            cart->dx = -dy;
            cart->dy = dx;
        }
        cart->turns++;
    }
}

static int reading_order(const void *a, const void *b) {
    const Cart *first = a;
    const Cart *second = b;
    if (first->y != second->y) return first->y - second->y;
    return first->x - second->x;
}

int main(int argc, char **argv) {
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("The file could not be found\n");
        return 1;
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);
    char *file_content = malloc(size + 1);
    size = fread(file_content, 1, size, file);
    fclose(file);
    // Not stripped: the spaces at the start of the lines are part of the map
    while (size > 0 && file_content[size - 1] == '\n') size--;
    file_content[size] = '\0';

    int num_rows;
    grid = split_lines(file_content, &num_rows);

    Cart *carts = malloc(size * sizeof(Cart));
    int num_carts = 0;
    for (int y = 0; y < num_rows; y++) {
        for (int x = 0; grid[y][x]; x++) {
            int dx = 0;
            int dy = 0;
            switch (grid[y][x]) {
                case '^': dy = -1; break;
                case '>': dx = 1; break;
                case 'v': dy = 1; break;
                case '<': dx = -1; break;
                default: continue;
            }
            carts[num_carts++] = (Cart){x, y, dx, dy, 0, false};
        }
    }

    char first_crash[32] = "";
    while (num_carts > 1) {
        // Carts move in reading order
        qsort(carts, num_carts, sizeof(Cart), reading_order);
        for (int i = 0; i < num_carts; i++) {
            Cart *cart = &carts[i];
            if (cart->crashed) continue;
            move(cart);
            for (int j = 0; j < num_carts; j++) {
                Cart *other = &carts[j];
                if (j != i && !other->crashed && other->x == cart->x && other->y == cart->y) {
                    cart->crashed = true;
                    other->crashed = true;
                    if (first_crash[0] == '\0') {
                        snprintf(first_crash, sizeof(first_crash), "%d,%d", cart->x, cart->y);
                    }
                }
            }
        }

        int remaining = 0;
        for (int i = 0; i < num_carts; i++) {
            if (!carts[i].crashed) carts[remaining++] = carts[i];
        }
        num_carts = remaining;
    }

    printf("Part 1 res: %s\n", first_crash);
    printf("Part 2 res: %d,%d\n", carts[0].x, carts[0].y);
    return 0;
}
