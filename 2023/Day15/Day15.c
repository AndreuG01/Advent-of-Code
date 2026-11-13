#include <ctype.h>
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
    fclose(file);
    while (size > 0 && isspace((unsigned char)text[size - 1])) size--;
    text[size] = '\0';
    return text;
}

#define MAX_LENSES 256

typedef struct {
    char label[16];
    int focal_length;
} Lens;

typedef struct {
    Lens lenses[MAX_LENSES];
    int length;
} Box;

static int get_hash(const char *input) {
    int res = 0;
    for (int i = 0; input[i]; i++) {
        res += (unsigned char)input[i];
        res *= 17;
        res %= 256;
    }
    return res;
}

static int find_lens(const Box *curr_box, const char *label) {
    for (int i = 0; i < curr_box->length; i++) {
        if (strcmp(curr_box->lenses[i].label, label) == 0) return i;
    }
    return -1;
}

int main(int argc, char **argv) {
    char *file_content = read_file(argv[1]);

    static Box boxes[256];
    int part_1_res = 0;

    char *text = strtok(file_content, ",");
    while (text != NULL) {
        part_1_res += get_hash(text);

        char *symbol = text + strcspn(text, "=-");
        char operation = *symbol;
        *symbol = '\0'; // Only the label remains in text
        Box *curr_box = &boxes[get_hash(text)];
        int pos = find_lens(curr_box, text);

        if (operation == '=') {
            int focal_length = atoi(symbol + 1);
            if (pos >= 0) {
                curr_box->lenses[pos].focal_length = focal_length;
            } else {
                Lens *lens = &curr_box->lenses[curr_box->length++];
                strcpy(lens->label, text);
                lens->focal_length = focal_length;
            }
        } else if (pos >= 0) {
            memmove(&curr_box->lenses[pos], &curr_box->lenses[pos + 1], (curr_box->length - pos - 1) * sizeof(Lens));
            curr_box->length--;
        }
        text = strtok(NULL, ",");
    }

    int part_2_res = 0;
    for (int key = 0; key < 256; key++) {
        for (int pos = 0; pos < boxes[key].length; pos++) {
            part_2_res += (key + 1) * (pos + 1) * boxes[key].lenses[pos].focal_length;
        }
    }

    printf("Part 1 res: %d\n", part_1_res);
    printf("Part 2 res: %d\n", part_2_res);
    return 0;
}
